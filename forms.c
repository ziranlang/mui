#include "mui.h"

enum {
  FIELD_CLASS,
  FIELD_TYPE,
  FIELD_MESSAGE,
  FIELD_INVALID,
  FIELD_MESSAGE_VISIBLE,
  FIELD_DESCRIPTION,
  FIELD_REVEAL_TEXT,
  FIELD_REVEAL_PRESSED,
  FIELD_REVEAL_CLICK
};

static zx_value field_class(zx_value props, int invalid) {
  zx_value classes = zxv_string(invalid ? "mui-field mui-field-error" : "mui-field");
  return zxv_truth(u_get(props, "fullWidth")) ? m_add(classes, " mui-full-width")
                                              : classes;
}

static zx_value field_binding(zx_value capture, zx_value arguments) {
  (void)arguments;
  zx_value context = u_at(capture, 0);
  int op = u_int(capture, 1);
  zx_value props = u_get(context, "props");
  zx_value error = u_read(props, "error");
  /* The binding API carries a message. Material uses a boolean error flag
   * and keeps the supplied helper text in both states. */
  int has_message = zxv_is_string(error) && u_length(error) > 0;
  int invalid = has_message || zxv_equal(error, zxv_boolean(1));
  int revealed = zxv_truth(u_get(context, "revealed"));
  switch (op) {
  case FIELD_CLASS:
    return field_class(props, invalid);
  case FIELD_TYPE:
    return revealed ? zxv_string("text")
                    : m_optional(props, "type", zxv_string("text"));
  case FIELD_MESSAGE:
    return has_message ? error : m_default(u_read(props, "helperText"), zxv_string(""));
  case FIELD_INVALID:
    return zxv_string(invalid ? "true" : "false");
  case FIELD_MESSAGE_VISIBLE:
  case FIELD_DESCRIPTION: {
    zx_value helper = u_read(props, "helperText");
    int visible = has_message || (zxv_is_string(helper) && u_length(helper));
    if (op == FIELD_DESCRIPTION) {
      return visible ? u_suffix(u_get(props, "id"), "-message") : zxv_undefined();
    }
    return zxv_boolean(visible);
  }
  case FIELD_REVEAL_TEXT:
    return m_default(u_read(props, revealed ? "hideLabel" : "showLabel"),
                     zxv_string(revealed ? "Hide" : "Show"));
  case FIELD_REVEAL_PRESSED:
    return zxv_string(revealed ? "true" : "false");
  case FIELD_REVEAL_CLICK:
    if (!zxv_truth(u_read(props, "disabled"))) {
      u_set(context, "revealed", zxv_boolean(!revealed));
    }
    break;
  }
  return zxv_undefined();
}

/* Material exposes a change event. The existing binding-based entry still
 * delivers its input string directly. Both entries build the same field. */
static zx_value change_text(zx_value props, zx_value arguments) {
  zx_value event = zxv_object(), target = zxv_object();
  u_set(target, "value", u_at(arguments, 0));
  u_set(target, "name", u_get(props, "name"));
  u_set(target, "id", u_get(props, "id"));
  u_set(event, "target", target);
  u_set(event, "currentTarget", target);
  return zxv_call1(u_get(props, "onChange"), event);
}

zx_value mui_text_field(zx_value props) {
  int reveal =
      zxv_truth(u_get(props, "reveal")) && u_is(u_get(props, "type"), "password");
  zx_value id = u_get(props, "id");
  zx_value label = u_node("label", "", u_get(props, "label"));
  u_attr(label, "for", id);
  zx_value input = u_node("input", reveal ? "mui-field-reveal" : "", zxv_undefined());
  zx_value attrs = u_get(input, "props");
  M_FORWARD(attrs, props, "id");
  M_FORWARD(attrs, props, "name");
  M_FORWARD(attrs, props, "value");
  M_FORWARD(attrs, props, "onInput");
  M_FORWARD(attrs, props, "onKeyDown");
  M_FORWARD(attrs, props, "autoComplete");
  M_FORWARD(attrs, props, "inputMode");
  M_FORWARD(attrs, props, "placeholder");
  M_FORWARD(attrs, props, "disabled");
  M_FORWARD(attrs, props, "readOnly");
  M_FORWARD(attrs, props, "required");
  M_FORWARD(attrs, props, "maxLength");
  M_FORWARD(attrs, props, "role");
  M_FORWARD(attrs, props, "aria-autocomplete");
  M_FORWARD(attrs, props, "aria-expanded");
  M_FORWARD(attrs, props, "aria-controls");
  M_FORWARD(attrs, props, "aria-activedescendant");
  if (u_is_function(u_get(props, "onChange"))) {
    u_attr(input, "onInput", zxv_bind(change_text, props));
  }
  /* Material supplies a fresh snapshot on each render. Only function-valued
   * validation props and password reveal need bindings between renders. */
  zx_value error = u_get(props, "error"), helper = u_get(props, "helperText");
  int dynamic = u_is_function(error) || u_is_function(helper);
  zx_value state = (reveal || dynamic)
                       ? zxv_record("props", props, "revealed", zxv_boolean(0))
                       : zxv_undefined();
  u_set(attrs, "type",
        reveal ? u_bind(field_binding, state, FIELD_TYPE, 0)
               : m_optional(props, "type", zxv_string("text")));
  zx_value classes, message;
  zx_value message_id = u_suffix(id, "-message");
  if (dynamic) {
    classes = u_bind(field_binding, state, FIELD_CLASS, 0);
    u_set(attrs, "aria-invalid", u_bind(field_binding, state, FIELD_INVALID, 0));
    u_set(attrs, "aria-describedby",
          u_bind(field_binding, state, FIELD_DESCRIPTION, 0));
    message = u_node("small", "mui-field-message",
                     u_bind(field_binding, state, FIELD_MESSAGE, 0));
    u_attr(message, "when", u_bind(field_binding, state, FIELD_MESSAGE_VISIBLE, 0));
  } else {
    int has_error = zxv_is_string(error) && u_length(error) > 0;
    int invalid = has_error || zxv_equal(error, zxv_boolean(1));
    classes = field_class(props, invalid);
    u_set(attrs, "aria-invalid", zxv_string(invalid ? "true" : "false"));
    message = zxv_undefined();
    if (has_error || (zxv_is_string(helper) && u_length(helper))) {
      u_set(attrs, "aria-describedby", message_id);
      message = u_node("small", "mui-field-message", has_error ? error : helper);
    }
  }
  zx_value controls = zxv_list(input);
  if (reveal) {
    zx_value button = u_node("button", "mui-field-toggle",
                             u_bind(field_binding, state, FIELD_REVEAL_TEXT, 0));
    u_attr(button, "id", u_suffix(id, "-reveal"));
    u_attr(button, "type", zxv_string("button"));
    u_attr(button, "aria-controls", id);
    u_attr(button, "aria-pressed",
           u_bind(field_binding, state, FIELD_REVEAL_PRESSED, 0));
    u_attr(button, "onClick", u_bind(field_binding, state, FIELD_REVEAL_CLICK, 0));
    m_copy(button, props, "disabled");
    u_push(controls, button);
  }
  zx_value children = zxv_list(label, u_node("div", "mui-field-control", controls));
  if (!u_is_undefined(message)) {
    u_attr(message, "id", message_id);
    u_push(children, message);
  }
  return u_element(zxv_string("div"), zxv_record("className", classes), children);
}
