#include "mui.h"

enum {
  SNACKBAR_OPEN,
  SNACKBAR_WIDTH,
  SNACKBAR_X,
  SNACKBAR_Y,
  SNACKBAR_MESSAGE,
  SNACKBAR_ACTION,
  SNACKBAR_HAS_ACTION,
  SNACKBAR_ACT,
  SNACKBAR_CLOSE_LABEL,
  SNACKBAR_CLOSE,
  SNACKBAR_FRAME
};

static const double snackbar_max_width = 400;
static const double snackbar_gap = 8;
/* The height of a phone top bar with its 44 px buttons. */
static const double snackbar_top_bar = 72;
/* A toast that misses its own deadline by this much was not on screen. */
static const double snackbar_absent = 1000;

/* One record per toast ID, in the order the toasts opened. Every open toast
 * measures the ones before it, so toasts from separate parts of an app share
 * one column. Keying by ID keeps the timer when a view is rendered again. */
static zx_value snackbar_stack;

static zx_value snackbar_records(void) {
  if (!zxv_is_array(snackbar_stack)) {
    snackbar_stack = zxv_array();
  }
  return snackbar_stack;
}

static zx_value snackbar_find(zx_value id) {
  zx_value records = snackbar_records();
  for (size_t i = 0; i < u_length(records); i++) {
    zx_value record = u_at(records, i);
    if (zxv_equal(u_get(record, "id"), id)) {
      return record;
    }
  }
  return zxv_undefined();
}

static void snackbar_remove(zx_value id) {
  zx_value records = snackbar_records(), kept = zxv_array();
  for (size_t i = 0; i < u_length(records); i++) {
    zx_value record = u_at(records, i);
    if (!zxv_equal(u_get(record, "id"), id)) {
      u_push(kept, record);
    }
  }
  snackbar_stack = kept;
}

static zx_value snackbar_message(zx_value props) {
  return zxv_to_string(u_read(props, "message"));
}

static int snackbar_open(zx_value props) {
  zx_value id = u_get(props, "id"), record = snackbar_find(id);
  if (!zxv_truth(u_read(props, "open"))) {
    if (!u_is_undefined(record)) {
      snackbar_remove(id);
    }
    return 0;
  }
  zx_value message = snackbar_message(props);
  if (!u_length(message)) {
    if (!u_is_undefined(record)) {
      snackbar_remove(id);
    }
    return 0;
  }
  if (!u_is_undefined(record) && zxv_equal(u_get(record, "message"), message)) {
    return !zxv_truth(u_get(record, "dismissed"));
  }
  if (!u_is_undefined(record) && zxv_truth(u_get(record, "dismissed"))) {
    snackbar_remove(id);
    record = zxv_undefined();
  }
  if (u_is_undefined(record)) {
    record = zxv_record("id", id, "dismissed", zxv_boolean(0));
    u_push(snackbar_records(), record);
  }
  u_set(record, "message", message);
  u_number(record, "start", -1);
  return 1;
}

static double snackbar_margin(void) {
  return u_num(zxv_viewport(), "width") < 600 ? 8 : 16;
}

static double snackbar_width(void) {
  double width = u_num(zxv_viewport(), "width") - 2 * snackbar_margin();
  return u_max(1, u_min(snackbar_max_width, width));
}

/* Narrow windows keep their top bar, with its back and session buttons, free:
 * the first toast starts below it. Wider windows have room beside the bar. */
static double snackbar_start(void) {
  return u_num(zxv_viewport(), "width") < 600
             ? snackbar_top_bar + snackbar_margin()
             : snackbar_margin();
}

static double snackbar_top(zx_value id) {
  zx_value records = snackbar_records();
  double top = snackbar_start();
  for (size_t i = 0; i < u_length(records); i++) {
    zx_value record = u_at(records, i);
    if (zxv_equal(u_get(record, "id"), id)) {
      break;
    }
    zx_value box = zxv_truth(u_get(record, "dismissed"))
                       ? zxv_undefined()
                       : zxv_bounds(u_get(record, "id"));
    if (zxv_truth(box) && u_num(box, "height") > 0) {
      top += u_num(box, "height") + snackbar_gap;
    }
  }
  return top;
}

static double snackbar_duration(zx_value props) {
  zx_value duration = m_optional(props, "autoHideDuration", zxv_number(4000));
  if (!zxv_is_number(duration) || !u_is_finite(u_value_number(duration)) ||
      u_value_number(duration) < 0) {
    mui_error("mui.Snackbar: autoHideDuration must be a non-negative number");
  }
  return u_value_number(duration);
}

/* The app owns `open` when it handles onClose. Otherwise the toast stays
 * dismissed until `open` turns false or the message changes. */
static void snackbar_close(zx_value props) {
  zx_value record = snackbar_find(u_get(props, "id"));
  zx_value close = u_get(props, "onClose");
  if (!u_is_undefined(record)) {
    u_number(record, "start", -1);
    u_set(record, "dismissed", zxv_boolean(!u_is_function(close)));
  }
  if (u_is_function(close)) {
    zxv_call0(close);
  }
}

static zx_value snackbar_frame(zx_value context, double time) {
  zx_value props = u_get(context, "props"), id = u_get(props, "id");
  zx_value record = snackbar_find(id);
  if (u_is_undefined(record)) {
    return zxv_boolean(1);
  }
  double duration = snackbar_duration(props), start = u_num(record, "start");
  double top = snackbar_top(id);
  /* A toast below the window waits for room before its time starts. */
  if (start < 0 || time > start + duration + snackbar_absent ||
      top >= u_num(zxv_viewport(), "height")) {
    start = time;
    u_number(record, "start", start);
  }
  if (duration > 0 && time >= start + duration) {
    snackbar_close(props);
    return zxv_boolean(1);
  }
  if (top != u_num(context, "top")) {
    return zxv_boolean(1);
  }
  return zxv_record("nextFrame",
                    zxv_number(duration > 0 ? start + duration : time + 60000));
}

static zx_value snackbar_binding(zx_value capture, zx_value arguments) {
  zx_value context = u_at(capture, 0);
  zx_value props = u_get(context, "props");
  switch (u_int(capture, 1)) {
  case SNACKBAR_OPEN:
    return zxv_boolean(snackbar_open(props));
  case SNACKBAR_WIDTH:
    return zxv_number(snackbar_width());
  case SNACKBAR_X:
    return zxv_number(
        floor(u_num(zxv_viewport(), "width") - snackbar_margin() - snackbar_width()));
  case SNACKBAR_Y: {
    double top = snackbar_top(u_get(props, "id"));
    u_number(context, "top", top);
    return zxv_number(floor(top));
  }
  case SNACKBAR_MESSAGE:
    return snackbar_message(props);
  case SNACKBAR_ACTION:
    return u_read(props, "action");
  case SNACKBAR_HAS_ACTION: {
    zx_value action = u_get(props, "action");
    return zxv_boolean(zxv_truth(action) &&
                       u_length(zxv_to_string(u_eval(action))) > 0);
  }
  case SNACKBAR_ACT:
    if (u_is_function(u_get(props, "onAction"))) {
      zxv_call0(u_get(props, "onAction"));
    }
    snackbar_close(props);
    return zxv_undefined();
  case SNACKBAR_CLOSE_LABEL:
    return u_eval(m_optional(props, "closeLabel", zxv_string("Close")));
  case SNACKBAR_CLOSE:
    snackbar_close(props);
    return zxv_undefined();
  }
  double time = zxv_is_number(u_at(arguments, 0)) ? u_at_number(arguments, 0) : 0;
  return snackbar_frame(context, time);
}

static zx_value snackbar_dismiss(zx_value context) {
  zx_value path = u_node("path", "", zxv_undefined());
  u_attr(path, "d", zxv_string("M6 6L18 18M18 6L6 18"));
  u_attr(path, "fill", zxv_string("none"));
  u_attr(path, "stroke", zxv_string("currentColor"));
  u_attr(path, "stroke-width", zxv_number(2));
  u_attr(path, "stroke-linecap", zxv_string("round"));
  zx_value icon = u_node("svg", "", path);
  u_attr(icon, "width", zxv_number(20));
  u_attr(icon, "height", zxv_number(20));
  u_attr(icon, "viewBox", zxv_string("0 0 24 24"));
  u_attr(icon, "aria-hidden", zxv_boolean(1));
  zx_value button = u_node("button", "mui-snackbar-close", icon);
  u_attr(button, "id", u_suffix(u_get(u_get(context, "props"), "id"), "-close"));
  u_attr(button, "type", zxv_string("button"));
  u_attr(button, "aria-label",
         u_bind(snackbar_binding, context, SNACKBAR_CLOSE_LABEL, 0));
  u_attr(button, "onClick", u_bind(snackbar_binding, context, SNACKBAR_CLOSE, 0));
  return button;
}

zx_value mui_snackbar(zx_value props) {
  if (!zxv_truth(u_get(props, "id"))) {
    mui_error("mui.Snackbar: id is required");
  }
  snackbar_duration(props);
  zx_value context = zxv_record("props", props, "top", zxv_number(0));
  zx_value children = zxv_array();
  /* A div, since apps style their paragraphs and those rules reach toasts. */
  u_push(children, u_node("div", "mui-snackbar-message",
                          u_bind(snackbar_binding, context, SNACKBAR_MESSAGE, 0)));
  zx_value action = u_node("button", "mui-snackbar-action",
                           u_bind(snackbar_binding, context, SNACKBAR_ACTION, 0));
  u_attr(action, "id", u_suffix(u_get(props, "id"), "-action"));
  u_attr(action, "type", zxv_string("button"));
  u_attr(action, "when", u_bind(snackbar_binding, context, SNACKBAR_HAS_ACTION, 0));
  u_attr(action, "onClick", u_bind(snackbar_binding, context, SNACKBAR_ACT, 0));
  u_push(children, action);
  u_push(children, snackbar_dismiss(context));
  zx_value node = u_node("div", "ziran-popover mui-snackbar", children);
  m_copy(node, props, "id");
  u_attr(node, "role", zxv_string("status"));
  u_attr(node, "aria-live", zxv_string("polite"));
  u_attr(node, "popover", zxv_string("manual"));
  /* Toasts stay above dialogs and never take a tap meant for the page. */
  u_attr(node, "popoverPersistent", zxv_boolean(1));
  u_attr(node, "popoverPlacement", zxv_string("bottom-end"));
  const char *keys[] = {"popoverOpen", "width", "popoverX", "popoverY"};
  for (int i = 0; i < 4; i++) {
    u_attr(node, keys[i], u_bind(snackbar_binding, context, i, 0));
  }
  u_attr(node, "onDismiss", u_bind(snackbar_binding, context, SNACKBAR_CLOSE, 0));
  u_attr(node, "onFrame", u_bind(snackbar_binding, context, SNACKBAR_FRAME, 0));
  return node;
}
