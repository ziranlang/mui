#include "native.h"

enum {
  SNACKBAR_OPEN,
  SNACKBAR_MESSAGE,
  SNACKBAR_ACTION,
  SNACKBAR_HAS_ACTION,
  SNACKBAR_WIDTH,
  SNACKBAR_X,
  SNACKBAR_Y,
  SNACKBAR_CLOSE,
  SNACKBAR_FRAME
};

static const double snackbar_margin = 8;
static const double snackbar_bottom = 16;
static const double snackbar_max_width = 568;
static const double snackbar_default_height = 48;

static int snackbar_open(UiScope *s, ZxValue props) {
  return zx_truth(u_read(s, props, "open")) &&
         u_length(m_text(s, u_read(s, props, "message"))) > 0;
}

static double snackbar_width(UiScope *s) {
  double width = u_num(s, u_viewport(s), "width") - 2 * snackbar_margin;
  return fmax(1, fmin(snackbar_max_width, width));
}

static double snackbar_height(UiScope *s, ZxValue props) {
  ZxValue box = u_bounds(s, u_get(s, props, "id"));
  return zx_truth(box) ? u_num(s, box, "height") : snackbar_default_height;
}

static double snackbar_duration(UiScope *s, ZxValue props) {
  ZxValue duration = m_optional(s, props, "autoHideDuration", zx_number(4000));
  if (duration.type != ZX_NUMBER || !isfinite(duration.number) || duration.number < 0) {
    zx_error("mui.Snackbar: autoHideDuration must be a non-negative number");
  }
  return duration.number;
}

static ZxValue snackbar_frame(UiScope *s, ZxValue model, double time) {
  ZxValue props = u_get(s, model, "props");
  ZxValue message = m_text(s, u_read(s, props, "message"));
  if (u_num(s, model, "start") < 0 || !m_equal(message, u_get(s, model, "shown"))) {
    u_set(s, model, "shown", message);
    u_number(s, model, "start", time);
  }
  double height = snackbar_height(s, props);
  int moved = height != u_num(s, model, "height");
  if (time - u_num(s, model, "start") < snackbar_duration(s, props)) {
    return zx_boolean(moved);
  }
  u_number(s, model, "start", INFINITY);
  u_call(s, u_get(s, props, "onClose"), NULL, 0);
  return zx_boolean(1);
}

static UI_NATIVE(snackbar_binding) {
  UI_SCOPE;
  UI_CONTEXT;
  ZxValue props = u_get(s, context, "props");
  if (op == SNACKBAR_OPEN) {
    int open = snackbar_open(s, props);
    if (!open) {
      u_number(s, context, "start", -1);
    }
    UI_RETURN(zx_boolean(open));
  }
  if (op == SNACKBAR_MESSAGE) {
    UI_RETURN(m_text(s, u_read(s, props, "message")));
  }
  if (op == SNACKBAR_ACTION) {
    UI_RETURN(u_read(s, props, "action"));
  }
  if (op == SNACKBAR_HAS_ACTION) {
    ZxValue action = u_get(s, props, "action");
    UI_RETURN(
        zx_boolean(zx_truth(action) && u_length(m_text(s, u_eval(s, action))) > 0));
  }
  if (op == SNACKBAR_WIDTH) {
    UI_RETURN(zx_number(snackbar_width(s)));
  }
  if (op == SNACKBAR_X) {
    UI_RETURN(
        zx_number(floor((u_num(s, u_viewport(s), "width") - snackbar_width(s)) / 2)));
  }
  if (op == SNACKBAR_Y) {
    double height = snackbar_height(s, props);
    u_number(s, context, "height", height);
    double top = u_num(s, u_viewport(s), "height") - snackbar_bottom - height;
    UI_RETURN(zx_number(floor(fmax(0, top))));
  }
  if (op == SNACKBAR_CLOSE) {
    u_number(s, context, "start", INFINITY);
    u_call(s, u_get(s, props, "onClose"), NULL, 0);
    UI_RETURN(zx_void());
  }
  double time = count > 0 && args[0].type == ZX_NUMBER ? args[0].number : 0;
  UI_RETURN(snackbar_frame(s, context, time));
}

static UI_NATIVE(snackbar) {
  UI_SCOPE;
  ZxValue props = m_argument(args, count, 0), model = u_object(s);
  if (!zx_truth(u_get(s, props, "id"))) {
    zx_error("mui.Snackbar: id is required");
  }
  u_set(s, model, "props", props);
  u_set(s, model, "shown", u_text(s, ""));
  u_number(s, model, "start", -1);
  u_number(s, model, "height", snackbar_default_height);
  ZxValue children = u_array(s);
  u_push(s, children,
         u_node(s, "p", "mui-snackbar-message",
                u_bind(s, snackbar_binding, model, SNACKBAR_MESSAGE, 0)));
  ZxValue action = u_node(s, "button", "mui-snackbar-action",
                          u_bind(s, snackbar_binding, model, SNACKBAR_ACTION, 0));
  u_attr(s, action, "type", u_text(s, "button"));
  u_attr(s, action, "when", u_bind(s, snackbar_binding, model, SNACKBAR_HAS_ACTION, 0));
  u_attr(s, action, "onClick", u_bind(s, snackbar_binding, model, SNACKBAR_CLOSE, 0));
  u_push(s, children, action);
  ZxValue node = u_node(s, "div", "ziran-popover mui-snackbar", children);
  m_copy(s, node, props, "id");
  u_attr(s, node, "role", u_text(s, "status"));
  u_attr(s, node, "aria-live", u_text(s, "polite"));
  u_attr(s, node, "popover", u_text(s, "manual"));
  u_attr(s, node, "popoverPlacement", u_text(s, "top-start"));
  const char *keys[] = {"popoverOpen", "width", "popoverX", "popoverY"};
  const int ops[] = {SNACKBAR_OPEN, SNACKBAR_WIDTH, SNACKBAR_X, SNACKBAR_Y};
  for (int i = 0; i < 4; i++) {
    u_attr(s, node, keys[i], u_bind(s, snackbar_binding, model, ops[i], 0));
  }
  u_attr(s, node, "onDismiss", u_bind(s, snackbar_binding, model, SNACKBAR_CLOSE, 0));
  if (snackbar_duration(s, props) > 0) {
    u_attr(s, node, "onFrame", u_bind(s, snackbar_binding, model, SNACKBAR_FRAME, 0));
  }
  UI_RETURN(node);
}

void mui_snackbar_register(ZxRuntime *r) {
  zx_register_native(r, "mui.Snackbar", snackbar);
}
