#include "mui.h"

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

static double metric(zx_value props, const char *key, double otherwise) {
  return u_value_number(u_eval(m_optional(props, key, zxv_number(otherwise))));
}

static zx_value progress_path(zx_value model) {
  zx_value props = u_get(model, "props");
  int determinate = zxv_truth(u_get(props, "value"));
  double percent = -1;
  if (determinate) {
    double current = u_num(props, "value");
    double min = u_value_number(m_default(u_get(props, "min"), zxv_number(0)));
    double max = u_value_number(m_default(u_get(props, "max"), zxv_number(100)));
    percent = mui_progress_percent(current, min, max);
  }
  double thickness = metric(props, "thickness", 3.6);
  if (determinate) {
    return percent >= 0 ? mui_arc(percent, thickness, 0) : zxv_undefined();
  }
  zx_value clock = u_get(model, "clock");
  zx_value frame = mui_circular_frame(u_num(clock, "elapsed"));
  return mui_arc(u_num(frame, "percent"), thickness, u_num(frame, "rotation"));
}

static zx_value progress_binding(zx_value capture, zx_value arguments) {
  (void)arguments;
  zx_value context = u_at(capture, 0);
  int op = u_int(capture, 1);
  zx_value props = u_get(context, "props");
  int circular = zxv_truth(u_get(context, "circular"));
  int determinate = zxv_truth(u_get(props, "value"));
  if (op == PROGRESS_SIZE) {
    return zxv_number(metric(props, "size", 40));
  }
  if (op == PROGRESS_THICKNESS || op == PROGRESS_RADIUS) {
    double thickness = metric(props, "thickness", 3.6);
    return zxv_number(op == PROGRESS_RADIUS ? (40 - thickness) / 2 : thickness);
  }
  if (op == PROGRESS_PATH) {
    return progress_path(context);
  }
  double current = 0, min = 0, max = 100, percent = -1, buffer = -1;
  int valid = 0;
  if (determinate) {
    current = u_num(props, "value");
    min = u_value_number(m_default(u_get(props, "min"), zxv_number(0)));
    max = u_value_number(m_default(u_get(props, "max"), zxv_number(100)));
    double buffered = !circular && zxv_truth(u_get(props, "buffer"))
                          ? u_num(props, "buffer")
                          : current;
    percent = mui_progress_percent(current, min, max);
    buffer = circular ? percent : mui_progress_percent(buffered, min, max);
    valid = percent >= 0 && buffer >= 0 &&
            u_max(min, u_min(max, buffered)) >= u_max(min, u_min(max, current));
    current = u_max(min, u_min(max, current));
  }
  if (op == PROGRESS_VISIBLE) {
    if (circular) {
      double size = metric(props, "size", 40);
      return zxv_boolean(size == floor(size) && size > 0 && size <= 32767 &&
                         !u_is_undefined(progress_path(context)));
    }
    return zxv_boolean(determinate ? valid : !zxv_truth(u_get(props, "buffer")));
  }
  if (op == PROGRESS_TEXT) {
    zx_value text = u_get(props, "valueText");
    return zxv_truth(text)        ? u_eval(text)
           : determinate && valid ? zxv_to_string(zxv_number(current))
                                  : zxv_undefined();
  }
  if (op >= PROGRESS_MIN && op <= PROGRESS_VALUE) {
    if (!determinate || !valid) {
      return zxv_undefined();
    }
    double value = op == PROGRESS_MIN ? min : op == PROGRESS_MAX ? max : current;
    return zxv_number(value);
  }
  double grow = 0;
  if (determinate && valid) {
    grow = op == LINEAR_BAR      ? percent
           : op == LINEAR_BUFFER ? buffer - percent
                                 : 100 - buffer;
  } else if (!determinate) {
    zx_value frame = mui_linear_frame(u_num(u_get(context, "clock"), "elapsed"),
                                      zxv_truth(u_get(props, "reverse")));
    grow = u_num(frame, op == LINEAR_BEFORE ? "before"
                        : op == LINEAR_BAR  ? "bar"
                                            : "after");
  }
  return m_add(m_join(zxv_string("flex-grow:"), zxv_number(grow)), ";");
}

static zx_value progress_model(zx_value props, int circular, zx_value animation_clock) {
  zx_value model = zxv_object();
  u_set(model, "props", props);
  u_set(model, "circular", zxv_boolean(circular));
  if (!zxv_truth(u_get(props, "value"))) {
    u_set(model, "clock", zxv_call0(animation_clock));
  }
  return model;
}

static zx_value progress_frame(zx_value capture, zx_value arguments) {
  zx_value model = u_at(capture, 0);
  zx_value clock = u_get(model, "clock");
  zx_value changed = zxv_call(u_get(clock, "frame"), arguments);
  zx_value result = zxv_call(u_get(u_get(model, "props"), "onFrame"), arguments);
  /* The built-in clock requests an ordinary refresh. A caller cannot suppress
   * that animation; an idle clock leaves the caller's result intact. */
  return zxv_equal(changed, zxv_boolean(0)) ? result : changed;
}

static void progress_attributes(zx_value node, zx_value model) {
  zx_value props = u_get(model, "props");
  m_copy(node, props, "id");
  u_attr(node, "role", zxv_string("progressbar"));
  u_attr(node, "aria-label", u_get(props, "label"));
  zx_value clock = u_get(model, "clock");
  zx_value frame = u_is_undefined(clock) ? zxv_undefined() : u_get(clock, "frame");
  if (!zxv_truth(u_get(model, "circular"))) {
    zx_value caller = u_get(props, "onFrame");
    if (!u_is_undefined(caller)) {
      frame = u_is_undefined(frame) ? caller : u_bind(progress_frame, model, 0, 0);
    }
  }
  u_attr(node, "onFrame", frame);
  const char *keys[] = {"when", "aria-valuemin", "aria-valuemax", "aria-valuenow",
                        "aria-valuetext"};
  for (int i = 0; i < 5; i++) {
    u_attr(node, keys[i], u_bind(progress_binding, model, PROGRESS_VISIBLE + i, 0));
  }
}

zx_value mui_linear_progress(zx_value props, zx_value animation_clock) {
  zx_value model = progress_model(props, 0, animation_clock), children = zxv_array();
  for (int i = 0; i < 4; i++) {
    const char *class_name = i == 1   ? "mui-linear-progress-bar"
                             : i == 2 ? "mui-linear-progress-buffer"
                                      : "mui-linear-progress-remaining";
    zx_value child = u_node("div", class_name, zxv_undefined());
    u_attr(child, "aria-hidden", zxv_boolean(1));
    u_attr(child, "style", u_bind(progress_binding, model, LINEAR_BEFORE + i, 0));
    if (i == 0 || i == 2) {
      u_attr(child, "when",
             zxv_boolean(i == 0 ? !zxv_truth(u_get(props, "value"))
                                : zxv_truth(u_get(props, "buffer"))));
    }
    u_push(children, child);
  }
  zx_value node = u_node("div", "", children);
  zx_value prefix = zxv_string(zxv_truth(u_get(props, "buffer"))
                                   ? "mui-linear-progress mui-linear-progress-buffered "
                                   : "mui-linear-progress  ");
  u_attr(node, "className",
         m_join(prefix, m_optional(props, "className", zxv_string(""))));
  progress_attributes(node, model);
  return node;
}

zx_value mui_circular_progress(zx_value props, zx_value animation_clock) {
  zx_value model = progress_model(props, 1, animation_clock), children = zxv_array();
  zx_value circle = u_node("circle", "", zxv_undefined());
  u_attr(circle, "when", zxv_boolean(zxv_truth(u_get(props, "track"))));
  u_attr(circle, "cx", zxv_number(20));
  u_attr(circle, "cy", zxv_number(20));
  u_attr(circle, "r", u_bind(progress_binding, model, PROGRESS_RADIUS, 0));
  u_attr(circle, "stroke-opacity", zxv_number(0.2));
  zx_value path = u_node("path", "", zxv_undefined());
  u_attr(path, "d", u_bind(progress_binding, model, PROGRESS_PATH, 0));
  zx_value nodes[] = {circle, path};
  for (size_t i = 0; i < 2; i++) {
    u_attr(nodes[i], "fill", zxv_string("none"));
    u_attr(nodes[i], "stroke", zxv_string("currentColor"));
    u_attr(nodes[i], "stroke-width",
           u_bind(progress_binding, model, PROGRESS_THICKNESS, 0));
    u_attr(nodes[i], "aria-hidden", zxv_string("true"));
    u_push(children, nodes[i]);
  }
  zx_value node = u_node("svg", "", children);
  u_attr(node, "className",
         m_join(zxv_string("mui-circular-progress "),
                m_optional(props, "className", zxv_string(""))));
  progress_attributes(node, model);
  u_attr(node, "width", u_bind(progress_binding, model, PROGRESS_SIZE, 0));
  u_attr(node, "height", u_bind(progress_binding, model, PROGRESS_SIZE, 0));
  u_attr(node, "viewBox", zxv_string("0 0 40 40"));
  return node;
}
