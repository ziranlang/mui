#include "native.h"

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

static UI_NATIVE(field_binding) {
  UI_SCOPE;
  UI_CONTEXT;
  ZxValue props = u_get(s, context, "props");
  ZxValue error = u_read(s, props, "error");
  int invalid = error.type == ZX_STRING && u_length(error) > 0;
  int revealed = zx_truth(u_get(s, context, "revealed"));
  switch (op) {
  case FIELD_CLASS:
    UI_RETURN(u_text(s, invalid ? "mui-field mui-field-error" : "mui-field"));
  case FIELD_TYPE:
    UI_RETURN(revealed ? u_text(s, "text")
                       : m_optional(s, props, "type", u_text(s, "text")));
  case FIELD_MESSAGE:
    UI_RETURN(invalid ? error
                      : m_default(u_read(s, props, "helperText"), u_text(s, "")));
  case FIELD_INVALID:
    UI_RETURN(u_text(s, invalid ? "true" : "false"));
  case FIELD_MESSAGE_VISIBLE:
  case FIELD_DESCRIPTION: {
    ZxValue helper = u_read(s, props, "helperText");
    int visible = invalid || (helper.type == ZX_STRING && u_length(helper));
    if (op == FIELD_DESCRIPTION) {
      UI_RETURN(visible ? u_suffix(s, u_get(s, props, "id"), "-message") : zx_void());
    }
    UI_RETURN(zx_boolean(visible));
  }
  case FIELD_REVEAL_TEXT:
    UI_RETURN(m_default(u_read(s, props, revealed ? "hideLabel" : "showLabel"),
                        u_text(s, revealed ? "Hide" : "Show")));
  case FIELD_REVEAL_PRESSED:
    UI_RETURN(u_text(s, revealed ? "true" : "false"));
  case FIELD_REVEAL_CLICK:
    if (!zx_truth(u_read(s, props, "disabled"))) {
      u_set(s, context, "revealed", zx_boolean(!revealed));
    }
    break;
  }
  UI_RETURN(zx_void());
}

static UI_NATIVE(text_field) {
  UI_SCOPE;
  ZxValue props = m_argument(args, count, 0);
  ZxValue state = u_object(s);
  u_set(s, state, "props", props);
  u_set(s, state, "revealed", zx_boolean(0));
  int reveal =
      zx_truth(u_get(s, props, "reveal")) && u_is(u_get(s, props, "type"), "password");
  ZxValue id = u_get(s, props, "id");
  ZxValue label = u_node(s, "label", "", u_get(s, props, "label"));
  u_attr(s, label, "for", id);
  ZxValue input = u_node(s, "input", reveal ? "mui-field-reveal" : "", zx_void());
  const char *keys[] = {"id",           "name",      "value",       "onInput",
                        "autoComplete", "inputMode", "placeholder", "disabled",
                        "readOnly",     "required",  "maxLength"};
  for (size_t i = 0; i < sizeof keys / sizeof *keys; i++) {
    m_copy(s, input, props, keys[i]);
  }
  u_attr(s, input, "type", u_bind(s, field_binding, state, FIELD_TYPE, 0));
  u_attr(s, input, "aria-invalid", u_bind(s, field_binding, state, FIELD_INVALID, 0));
  u_attr(s, input, "aria-describedby",
         u_bind(s, field_binding, state, FIELD_DESCRIPTION, 0));
  ZxValue controls = u_array(s);
  u_push(s, controls, input);
  if (reveal) {
    ZxValue button = u_node(s, "button", "mui-field-toggle",
                            u_bind(s, field_binding, state, FIELD_REVEAL_TEXT, 0));
    u_attr(s, button, "id", u_suffix(s, id, "-reveal"));
    u_attr(s, button, "type", u_text(s, "button"));
    u_attr(s, button, "aria-controls", id);
    u_attr(s, button, "aria-pressed",
           u_bind(s, field_binding, state, FIELD_REVEAL_PRESSED, 0));
    u_attr(s, button, "onClick",
           u_bind(s, field_binding, state, FIELD_REVEAL_CLICK, 0));
    m_copy(s, button, props, "disabled");
    u_push(s, controls, button);
  }
  ZxValue message = u_node(s, "small", "mui-field-message",
                           u_bind(s, field_binding, state, FIELD_MESSAGE, 0));
  u_attr(s, message, "id", u_suffix(s, id, "-message"));
  u_attr(s, message, "when", u_bind(s, field_binding, state, FIELD_MESSAGE_VISIBLE, 0));
  ZxValue children = u_array(s);
  u_push(s, children, label);
  u_push(s, children, u_node(s, "div", "mui-field-control", controls));
  u_push(s, children, message);
  ZxValue node = u_node(s, "div", "", children);
  u_attr(s, node, "className", u_bind(s, field_binding, state, FIELD_CLASS, 0));
  UI_RETURN(node);
}

void mui_forms_register(ZxRuntime *r) {
  zx_register_native(r, "mui.TextField", text_field);
}
