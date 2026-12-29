#include "material.h"

/* The ZX host delivers the changed input value. Material callbacks read the
 * identity, checked state and value from the event target. */
static zx_value change(zx_value input, zx_value args) {
  zx_value changed = u_at(args, 0), target = zxv_object(), event = zxv_object();
  u_set(target, "id", u_get(input, "id"));
  u_set(target, "name", u_get(input, "name"));
  zx_value type = u_get(input, "type");
  int choice = u_is(type, "radio") || u_is(type, "checkbox");
  u_set(target, "value",
        choice ? m_optional(input, "value", zxv_string("on")) : changed);
  if (choice) {
    u_set(target, "checked", changed);
  }
  u_set(event, "target", target);
  u_set(event, "currentTarget", target);
  zx_value handler = u_get(input, "onChange");
  if (zxv_truth(u_get(input, "group"))) {
    return zxv_call2(handler, event, u_get(input, "value"));
  }
  if (choice || u_is(type, "range")) {
    return zxv_call2(handler, event, changed);
  }
  return zxv_call1(handler, event);
}

static zx_value field(zx_value props, const char *tag, zx_value type, int text) {
  zx_value node = u_node(tag, "", zxv_undefined());
  zx_value attrs = u_get(node, "props");
  M_FORWARD(attrs, props, "id");
  M_FORWARD(attrs, props, "name");
  M_FORWARD(attrs, props, "value");
  M_FORWARD(attrs, props, "defaultValue");
  M_FORWARD(attrs, props, "autoComplete");
  M_FORWARD(attrs, props, "maxLength");
  zx_value input = u_get(props, "inputProps");
  if (u_is_object(input)) {
    M_FORWARD(attrs, input, "maxLength");
    M_FORWARD(attrs, input, "min");
    M_FORWARD(attrs, input, "max");
    M_FORWARD(attrs, input, "step");
    M_FORWARD(attrs, input, "spellCheck");
  }
  M_FORWARD(attrs, props, "placeholder");
  M_FORWARD(attrs, props, "required");
  M_FORWARD(attrs, props, "readOnly");
  M_FORWARD(attrs, props, "disabled");
  M_FORWARD(attrs, props, "aria-label");
  M_FORWARD(attrs, props, "aria-describedby");
  M_FORWARD(attrs, props, "onClick");
  M_FORWARD(attrs, props, "onKeyDown");
  M_FORWARD(attrs, props, "tabIndex");
  if (!u_is_undefined(type)) {
    u_attr(node, "type", type);
  }
  if (!u_is_undefined(u_get(props, "error"))) {
    u_attr(node, "aria-invalid", flag_text(zxv_truth(u_get(props, "error"))));
  }
  if (u_is_function(u_get(props, "onChange"))) {
    zx_value context = zxv_object();
    u_set(context, "type", type);
    u_set(context, "id", u_get(props, "id"));
    u_set(context, "name", u_get(props, "name"));
    u_set(context, "value", u_get(props, "value"));
    u_set(context, "onChange", u_get(props, "onChange"));
    u_attr(node, text ? "onInput" : "onChange", zxv_bind(change, context));
  }
  return node;
}

static zx_value text_field(zx_value props, const char *classes, int outlined) {
  zx_value input =
      field(props, "input", m_optional(props, "type", zxv_string("text")), 1);
  zx_value node = u_node("div", classes, zxv_undefined()),
           children = u_get(node, "children");
  u_push(children, u_get(props, "startAdornment"));
  u_push(children, input);
  u_push(children, u_get(props, "endAdornment"));
  if (outlined) {
    zx_value border = u_node("fieldset", "mui-outline", zxv_undefined());
    u_attr(border, "aria-hidden", zxv_string("true"));
    add_part(border, "legend", "", u_get(props, "label"));
    u_push(children, border);
  }
  return node;
}

zx_value mat_input(zx_value props) {
  return text_field(props, "mui-input-root mui-input-line", 0);
}

zx_value mat_input_base(zx_value props) {
  return text_field(props, "mui-input-root", 0);
}

zx_value mat_outlined_input(zx_value props) {
  return text_field(props, "mui-input-root mui-input-outlined", 1);
}

zx_value mat_filled_input(zx_value props) {
  return text_field(props, "mui-input-root mui-input-line mui-input-filled", 0);
}

static zx_value choice(zx_value props, const char *type, const char *classes) {
  zx_value input = field(props, "input", zxv_string(type), 0);
  zx_value attrs = u_get(input, "props");
  M_FORWARD(attrs, props, "checked");
  M_FORWARD(attrs, props, "defaultChecked");
  M_FORWARD(attrs, props, "indeterminate");
  return u_node("span", classes, input);
}

zx_value mat_checkbox(zx_value props) {
  return choice(props, "checkbox", "mui-choice");
}

zx_value mat_radio(zx_value props) {
  return choice(props, "radio", "mui-choice");
}

zx_value mat_switch(zx_value props) {
  return choice(props, "checkbox", "mui-choice mui-choice-switch");
}

zx_value mat_form_group(zx_value props) {
  return part(props, "div",
              zxv_truth(u_get(props, "row")) ? "mui-form-group"
                                             : "mui-form-group mui-column");
}

static void inherit(zx_value props, zx_value child, const char *name) {
  if (u_is_undefined(u_get(u_get(child, "props"), name))) {
    m_copy(child, props, name);
  }
}

/* Apply a parent control only to the inputs it owns. A nested form control
 * introduces a new scope. */
static void configure_inputs(zx_value node, zx_value props, int radio) {
  if (!u_is_object(node)) {
    return;
  }
  zx_value attrs = u_get(node, "props");
  if (!u_is_object(attrs) || zxv_truth(u_get(node, "formScope"))) {
    return;
  }
  zx_value tag = u_get(node, "tag");
  if (u_is(tag, "input") || u_is(tag, "select") || u_is(tag, "textarea")) {
    if (!radio && !u_is_undefined(u_get(props, "control"))) {
      inherit(props, node, "value");
    }
    inherit(props, node, "required");
    inherit(props, node, "disabled");
    if (u_is_undefined(u_get(attrs, "aria-invalid")) &&
        !u_is_undefined(u_get(props, "error"))) {
      u_attr(node, "aria-invalid", flag_text(zxv_truth(u_get(props, "error"))));
    }
    if (radio && u_is(u_get(attrs, "type"), "radio")) {
      inherit(props, node, "name");
      zx_value value = u_get(props, "value"), initial = u_get(props, "defaultValue"),
               item = u_get(attrs, "value");
      if (!u_is_undefined(value)) {
        u_attr(node, "checked", zxv_boolean(zxv_equal(value, item)));
      } else if (!u_is_undefined(initial)) {
        u_attr(node, "defaultChecked", zxv_boolean(zxv_equal(initial, item)));
      }
      if (u_is_function(u_get(props, "onChange"))) {
        zx_value context = zxv_object();
        u_set(context, "name", u_get(attrs, "name"));
        u_set(context, "id", u_get(attrs, "id"));
        u_set(context, "type", zxv_string("radio"));
        u_set(context, "value", item);
        u_set(context, "onChange", u_get(props, "onChange"));
        u_set(context, "group", zxv_boolean(1));
        u_attr(node, "onChange", zxv_bind(change, context));
      }
    }
  }
  zx_value children = u_get(node, "children");
  for (size_t i = 0; i < u_length(children); i++) {
    configure_inputs(u_at(children, i), props, radio);
  }
}

zx_value mat_form_control(zx_value props) {
  zx_value node = part(props, "div", "mui-control-root");
  configure_inputs(node, props, 0);
  u_set(node, "formScope", zxv_boolean(1));
  return node;
}

zx_value mat_radio_group(zx_value props) {
  zx_value node = mat_form_group(props);
  u_attr(node, "role", zxv_string("radiogroup"));
  configure_inputs(node, props, 1);
  return node;
}

zx_value mat_form_control_label(zx_value props) {
  zx_value node = part(props, "label", "mui-control-label");
  zx_value control = u_get(props, "control");
  configure_inputs(control, props, 0);
  u_set(node, "children", u_children(control));
  add_part(node, "span", "mui-body1", u_get(props, "label"));
  if (zxv_truth(u_get(props, "required"))) {
    zx_value star = u_node("span", "mui-asterisk", zxv_string("\u2009*"));
    u_attr(star, "aria-hidden", zxv_string("true"));
    u_push(u_get(node, "children"), star);
  }
  return node;
}

zx_value mat_form_label(zx_value props) {
  zx_value node =
      part(props, "label",
           zxv_truth(u_get(props, "error")) ? "mui-input-caption mui-invalid"
                                            : "mui-input-caption");
  u_attr(node, "for", m_optional(props, "htmlFor", u_get(props, "for")));
  if (zxv_truth(u_get(props, "required"))) {
    zx_value star = u_node("span", "", zxv_string(" *"));
    u_attr(star, "aria-hidden", zxv_string("true"));
    u_push(u_get(node, "children"), star);
  }
  return node;
}

zx_value mat_input_label(zx_value props) {
  zx_value node = mat_form_label(props);
  u_attr(node, "data-shrink", flag_text(zxv_truth(u_get(props, "shrink"))));
  return node;
}

/* A single space reserves one line without announcing anything. */
zx_value mat_form_helper_text(zx_value props) {
  zx_value node =
      part(props, "p",
           zxv_truth(u_get(props, "error")) ? "mui-helper mui-invalid" : "mui-helper");
  zx_value children = u_get(node, "children");
  if (u_length(children) == 1 && u_is(u_eval(u_at(children, 0)), " ")) {
    zx_value space = u_node("span", "notranslate", zxv_string("\u200b"));
    u_attr(space, "aria-hidden", zxv_string("true"));
    u_set(node, "children", u_children(space));
  }
  return node;
}

zx_value mat_input_adornment(zx_value props) {
  zx_value classes =
      zxv_string(u_is(u_get(props, "position"), "end") ? "mui-end-adornment"
                                                       : "mui-start-adornment");
  if (zxv_truth(u_get(props, "disablePointerEvents"))) {
    classes = m_add(classes, " mui-ignore-pointer");
  }
  return material_node(props, zxv_string("div"), classes);
}

zx_value mat_slider(zx_value props) {
  zx_value input = field(props, "input", zxv_string("range"), 0);
  u_attr(input, "min", m_optional(props, "min", zxv_number(0)));
  u_attr(input, "max", m_optional(props, "max", zxv_number(100)));
  u_attr(input, "step", m_optional(props, "step", zxv_number(1)));
  u_attr(input, "id", zxv_undefined());
  zx_value node = u_node("span", "mui-slider-input-wrap", input);
  m_copy(node, props, "id");
  return node;
}

zx_value mat_native_select(zx_value props) {
  zx_value node = field(props, "select", zxv_undefined(), 0);
  zx_value children = u_get(props, "children"), initial = u_get(props, "defaultValue");
  u_set(node, "children", children);
  if (!u_is_undefined(initial) && u_is_undefined(u_get(props, "value"))) {
    for (size_t i = 0; i < u_length(children); i++) {
      zx_value option = u_at(children, i);
      if (u_is_object(option) && u_is(u_get(option, "tag"), "option")) {
        zx_value value = u_read(u_get(option, "props"), "value");
        u_attr(option, "selected", zxv_boolean(zxv_equal(value, initial)));
      }
    }
  }
  return node;
}

zx_value mat_textarea_autosize(zx_value props) {
  zx_value node = field(props, "textarea", zxv_undefined(), 1);
  double min = u_max(1, u_num(props, "minRows"));
  double max = u_num(props, "maxRows");
  zx_value style = mui_declarations(u_get(props, "style"));
  style = u_number_suffix(m_add(style, ";field-sizing:content;resize:none;min-height:"),
                          min, "lh;");
  if (max > 0) {
    style = u_number_suffix(m_add(style, "max-height:"), u_max(min, max), "lh;");
  }
  u_attr(node, "rows", zxv_number(min));
  u_attr(node, "style", style);
  return node;
}
