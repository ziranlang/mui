#include "native.h"

enum {
  PROGRESS_VISIBLE,
  PROGRESS_MIN,
  PROGRESS_MAX,
  PROGRESS_VALUE,
  PROGRESS_TEXT,
  PROGRESS_SIZE,
  PROGRESS_THICKNESS,
  PROGRESS_RADIUS,
  PROGRESS_PATH,
  LINEAR_BEFORE,
  LINEAR_BAR,
  LINEAR_BUFFER,
  LINEAR_AFTER
};

static ZxValue progress_data(UiScope *s, ZxValue props, int circular) {
  if (!zx_truth(u_get(s, props, "value"))) {
    return zx_void();
  }
  double current = u_num(s, props, "value");
  double min = m_default(u_get(s, props, "min"), zx_number(0)).number;
  double max = m_default(u_get(s, props, "max"), zx_number(100)).number;
  if (circular) {
    return mui_progress(s, current, min, max);
  }
  double buffer =
      zx_truth(u_get(s, props, "buffer")) ? u_num(s, props, "buffer") : current;
  return mui_buffered(s, current, buffer, min, max);
}

static double metric(UiScope *s, ZxValue props, const char *key, double otherwise) {
  return u_eval(s, m_optional(s, props, key, zx_number(otherwise))).number;
}

static ZxValue progress_path(UiScope *s, ZxValue model) {
  ZxValue props = u_get(s, model, "props"), data = progress_data(s, props, 1);
  double thickness = metric(s, props, "thickness", 3.6);
  if (zx_truth(u_get(s, props, "value"))) {
    return data.type == ZX_VOID ? zx_void()
                                : mui_arc(s, u_num(s, data, "percent"), thickness, 0);
  }
  ZxValue clock = u_get(s, model, "clock");
  ZxValue frame = mui_circular_frame(s, u_num(s, clock, "elapsed"));
  return mui_arc(s, u_num(s, frame, "percent"), thickness, u_num(s, frame, "rotation"));
}

static UI_NATIVE(progress_binding) {
  UI_SCOPE;
  UI_CONTEXT;
  ZxValue props = u_get(s, context, "props");
  int circular = zx_truth(u_get(s, context, "circular"));
  int determinate = zx_truth(u_get(s, props, "value"));
  if (op == PROGRESS_SIZE) {
    UI_RETURN(zx_number(metric(s, props, "size", 40)));
  }
  if (op == PROGRESS_THICKNESS || op == PROGRESS_RADIUS) {
    double thickness = metric(s, props, "thickness", 3.6);
    UI_RETURN(zx_number(op == PROGRESS_RADIUS ? (40 - thickness) / 2 : thickness));
  }
  if (op == PROGRESS_PATH) {
    UI_RETURN(progress_path(s, context));
  }
  ZxValue data = progress_data(s, props, circular);
  if (op == PROGRESS_VISIBLE) {
    if (circular) {
      double size = metric(s, props, "size", 40);
      UI_RETURN(zx_boolean(size == floor(size) && size > 0 && size <= 32767 &&
                           progress_path(s, context).type != ZX_VOID));
    }
    UI_RETURN(zx_boolean(determinate ? data.type != ZX_VOID
                                     : !zx_truth(u_get(s, props, "buffer"))));
  }
  ZxValue progress =
      circular || data.type == ZX_VOID ? data : u_get(s, data, "progress");
  if (op == PROGRESS_TEXT) {
    ZxValue text = u_get(s, props, "valueText");
    UI_RETURN(zx_truth(text) ? u_eval(s, text)
              : determinate && progress.type != ZX_VOID
                  ? m_text(s, u_get(s, progress, "value"))
                  : zx_void());
  }
  if (op >= PROGRESS_MIN && op <= PROGRESS_VALUE) {
    const char *keys[] = {"min", "max", "value"};
    UI_RETURN(determinate && progress.type != ZX_VOID
                  ? u_get(s, progress, keys[op - PROGRESS_MIN])
                  : zx_void());
  }
  double grow = 0;
  if (determinate && data.type != ZX_VOID) {
    double percent = u_num(s, progress, "percent"),
           buffer = u_num(s, u_get(s, data, "buffer"), "percent");
    grow = op == LINEAR_BAR      ? percent
           : op == LINEAR_BUFFER ? buffer - percent
                                 : 100 - buffer;
  } else if (!determinate) {
    ZxValue frame = mui_linear_frame(s, u_num(s, u_get(s, context, "clock"), "elapsed"),
                                     zx_truth(u_get(s, props, "reverse")));
    grow = u_num(s, frame,
                 op == LINEAR_BEFORE ? "before"
                 : op == LINEAR_BAR  ? "bar"
                                     : "after");
  }
  UI_RETURN(m_add(s, m_join(s, u_text(s, "flex-grow:"), zx_number(grow)), ";"));
}

static ZxValue progress_model(UiScope *s, ZxValue props, int circular) {
  ZxValue model = u_object(s);
  u_set(s, model, "props", props);
  u_set(s, model, "circular", zx_boolean(circular));
  if (!zx_truth(u_get(s, props, "value"))) {
    u_set(s, model, "clock", m_native(s, "ui.animationClock", NULL, 0));
  }
  return model;
}

static void progress_attributes(UiScope *s, ZxValue node, ZxValue model) {
  ZxValue props = u_get(s, model, "props");
  m_copy(s, node, props, "id");
  u_attr(s, node, "role", u_text(s, "progressbar"));
  u_attr(s, node, "aria-label", u_get(s, props, "label"));
  ZxValue clock = u_get(s, model, "clock");
  u_attr(s, node, "onFrame",
         clock.type == ZX_VOID ? zx_void() : u_get(s, clock, "frame"));
  const char *keys[] = {"when", "aria-valuemin", "aria-valuemax", "aria-valuenow",
                        "aria-valuetext"};
  for (int i = 0; i < 5; i++) {
    u_attr(s, node, keys[i],
           u_bind(s, progress_binding, model, PROGRESS_VISIBLE + i, 0));
  }
}

static UI_NATIVE(linear_progress) {
  UI_SCOPE;
  ZxValue props = m_argument(args, count, 0), model = progress_model(s, props, 0),
          children = u_array(s);
  for (int i = 0; i < 4; i++) {
    const char *class_name = i == 1   ? "mui-linear-progress-bar"
                             : i == 2 ? "mui-linear-progress-buffer"
                                      : "mui-linear-progress-remaining";
    ZxValue child = u_node(s, "div", class_name, zx_void());
    u_attr(s, child, "aria-hidden", zx_boolean(1));
    u_attr(s, child, "style", u_bind(s, progress_binding, model, LINEAR_BEFORE + i, 0));
    if (i == 0 || i == 2) {
      u_attr(s, child, "when",
             zx_boolean(i == 0 ? !zx_truth(u_get(s, props, "value"))
                               : zx_truth(u_get(s, props, "buffer"))));
    }
    u_push(s, children, child);
  }
  ZxValue node = u_node(s, "div", "", children);
  ZxValue prefix = u_text(s, zx_truth(u_get(s, props, "buffer"))
                                 ? "mui-linear-progress mui-linear-progress-buffered "
                                 : "mui-linear-progress  ");
  u_attr(s, node, "className",
         m_join(s, prefix, m_optional(s, props, "className", u_text(s, ""))));
  progress_attributes(s, node, model);
  UI_RETURN(node);
}

static UI_NATIVE(circular_progress) {
  UI_SCOPE;
  ZxValue props = m_argument(args, count, 0), model = progress_model(s, props, 1),
          children = u_array(s);
  ZxValue circle = u_node(s, "circle", "", zx_void());
  u_attr(s, circle, "when", zx_boolean(zx_truth(u_get(s, props, "track"))));
  u_attr(s, circle, "cx", zx_number(20));
  u_attr(s, circle, "cy", zx_number(20));
  u_attr(s, circle, "r", u_bind(s, progress_binding, model, PROGRESS_RADIUS, 0));
  u_attr(s, circle, "stroke-opacity", zx_number(0.2));
  ZxValue path = u_node(s, "path", "", zx_void());
  u_attr(s, path, "d", u_bind(s, progress_binding, model, PROGRESS_PATH, 0));
  ZxValue nodes[] = {circle, path};
  for (size_t i = 0; i < 2; i++) {
    u_attr(s, nodes[i], "fill", u_text(s, "none"));
    u_attr(s, nodes[i], "stroke", u_text(s, "currentColor"));
    u_attr(s, nodes[i], "stroke-width",
           u_bind(s, progress_binding, model, PROGRESS_THICKNESS, 0));
    u_attr(s, nodes[i], "aria-hidden", u_text(s, "true"));
    u_push(s, children, nodes[i]);
  }
  ZxValue node = u_node(s, "svg", "", children);
  u_attr(s, node, "className",
         m_join(s, u_text(s, "mui-circular-progress "),
                m_optional(s, props, "className", u_text(s, ""))));
  progress_attributes(s, node, model);
  u_attr(s, node, "width", u_bind(s, progress_binding, model, PROGRESS_SIZE, 0));
  u_attr(s, node, "height", u_bind(s, progress_binding, model, PROGRESS_SIZE, 0));
  u_attr(s, node, "viewBox", u_text(s, "0 0 40 40"));
  UI_RETURN(node);
}

void mui_progress_ui_register(ZxRuntime *r) {
  zx_register_native(r, "mui.LinearProgress", linear_progress);
  zx_register_native(r, "mui.CircularProgress", circular_progress);
}
