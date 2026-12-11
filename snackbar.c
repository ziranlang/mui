#include "mui.h"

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

static int snackbar_open(zx_value props) {
  return zxv_truth(u_read(props, "open")) &&
         u_length(zxv_to_string(u_read(props, "message"))) > 0;
}

static double snackbar_width(void) {
  double width = u_num(zxv_viewport(), "width") - 2 * snackbar_margin;
  return u_max(1, u_min(snackbar_max_width, width));
}

static double snackbar_height(zx_value props) {
  zx_value box = zxv_bounds(u_get(props, "id"));
  return zxv_truth(box) ? u_num(box, "height") : snackbar_default_height;
}

static double snackbar_duration(zx_value props) {
  zx_value duration = m_optional(props, "autoHideDuration", zxv_number(4000));
  if (!zxv_is_number(duration) || !u_is_finite(u_value_number(duration)) ||
      u_value_number(duration) < 0) {
    mui_error("mui.Snackbar: autoHideDuration must be a non-negative number");
  }
  return u_value_number(duration);
}

static zx_value snackbar_frame(zx_value model, double time) {
  zx_value props = u_get(model, "props");
  zx_value message = zxv_to_string(u_read(props, "message"));
  if (u_num(model, "start") < 0 || !zxv_equal(message, u_get(model, "shown"))) {
    u_set(model, "shown", message);
    u_number(model, "start", time);
  }
  double height = snackbar_height(props);
  int moved = height != u_num(model, "height");
  if (time - u_num(model, "start") < snackbar_duration(props)) {
    return zxv_boolean(moved);
  }
  u_number(model, "start", (1.0 / 0.0));
  zxv_call0(u_get(props, "onClose"));
  return zxv_boolean(1);
}

static zx_value snackbar_binding(zx_value capture, zx_value arguments) {
  zx_value context = u_at(capture, 0);
  int op = u_int(capture, 1);
  zx_value props = u_get(context, "props");
  if (op == SNACKBAR_OPEN) {
    int open = snackbar_open(props);
    if (!open) {
      u_number(context, "start", -1);
    }
    return zxv_boolean(open);
  }
  if (op == SNACKBAR_MESSAGE) {
    return zxv_to_string(u_read(props, "message"));
  }
  if (op == SNACKBAR_ACTION) {
    return u_read(props, "action");
  }
  if (op == SNACKBAR_HAS_ACTION) {
    zx_value action = u_get(props, "action");
    return zxv_boolean(zxv_truth(action) &&
                       u_length(zxv_to_string(u_eval(action))) > 0);
  }
  if (op == SNACKBAR_WIDTH) {
    return zxv_number(snackbar_width());
  }
  if (op == SNACKBAR_X) {
    return zxv_number(floor((u_num(zxv_viewport(), "width") - snackbar_width()) / 2));
  }
  if (op == SNACKBAR_Y) {
    double height = snackbar_height(props);
    u_number(context, "height", height);
    double top = u_num(zxv_viewport(), "height") - snackbar_bottom - height;
    return zxv_number(floor(u_max(0, top)));
  }
  if (op == SNACKBAR_CLOSE) {
    u_number(context, "start", (1.0 / 0.0));
    zxv_call0(u_get(props, "onClose"));
    return zxv_undefined();
  }
  double time = zxv_is_number(u_at(arguments, 0)) ? u_at_number(arguments, 0) : 0;
  return snackbar_frame(context, time);
}

zx_value mui_snackbar(zx_value props) {
  zx_value model = zxv_object();
  if (!zxv_truth(u_get(props, "id"))) {
    mui_error("mui.Snackbar: id is required");
  }
  u_set(model, "props", props);
  u_set(model, "shown", zxv_string(""));
  u_number(model, "start", -1);
  u_number(model, "height", snackbar_default_height);
  zx_value children = zxv_array();
  u_push(children, u_node("p", "mui-snackbar-message",
                          u_bind(snackbar_binding, model, SNACKBAR_MESSAGE, 0)));
  zx_value action = u_node("button", "mui-snackbar-action",
                           u_bind(snackbar_binding, model, SNACKBAR_ACTION, 0));
  u_attr(action, "type", zxv_string("button"));
  u_attr(action, "when", u_bind(snackbar_binding, model, SNACKBAR_HAS_ACTION, 0));
  u_attr(action, "onClick", u_bind(snackbar_binding, model, SNACKBAR_CLOSE, 0));
  u_push(children, action);
  zx_value node = u_node("div", "ziran-popover mui-snackbar", children);
  m_copy(node, props, "id");
  u_attr(node, "role", zxv_string("status"));
  u_attr(node, "aria-live", zxv_string("polite"));
  u_attr(node, "popover", zxv_string("manual"));
  u_attr(node, "popoverPlacement", zxv_string("top-start"));
  const char *keys[] = {"popoverOpen", "width", "popoverX", "popoverY"};
  const int ops[] = {SNACKBAR_OPEN, SNACKBAR_WIDTH, SNACKBAR_X, SNACKBAR_Y};
  for (int i = 0; i < 4; i++) {
    u_attr(node, keys[i], u_bind(snackbar_binding, model, ops[i], 0));
  }
  u_attr(node, "onDismiss", u_bind(snackbar_binding, model, SNACKBAR_CLOSE, 0));
  if (snackbar_duration(props) > 0) {
    u_attr(node, "onFrame", u_bind(snackbar_binding, model, SNACKBAR_FRAME, 0));
  }
  return node;
}
