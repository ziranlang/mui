#include "mui.h"

enum { SWITCH_CHANGE, ACCORDION_CHANGE, ACCORDION_INDICATOR, CHOICE_CLASS };

static zx_value control_binding(zx_value capture, zx_value arguments) {
  (void)arguments;
  zx_value context = u_at(capture, 0);
  int op = u_int(capture, 1);
  if (op == CHOICE_CLASS) {
    return zxv_string(zxv_truth(u_read(context, "disabled"))
                          ? "mui-form-label mui-choice-disabled"
                          : "mui-form-label ");
  }
  const char *property = op == SWITCH_CHANGE ? "checked" : "expanded";
  int value = zxv_truth(u_read(context, property));
  if (op == ACCORDION_INDICATOR) {
    return zxv_string(value ? "−" : "+");
  }
  zx_value next = zxv_boolean(!value);
  u_call(u_get(context, "onChange"), &next, 1);
  return zxv_undefined();
}

static zx_value control_event(zx_value capture, zx_value arguments) {
  zx_value context = u_at(capture, 0);
  int op = u_int(capture, 1);
  zx_value handler = u_get(context, op ? "onCommit" : "onChange");
  if (zxv_truth(handler)) {
    zxv_call(handler, arguments);
  }
  return zxv_undefined();
}

zx_value mui_switch(zx_value props) {
  zx_value thumb = u_node("div", "mui-switch-thumb", zxv_undefined());
  zx_value node = u_node("button", "mui-switch", thumb);
  m_copy(node, props, "id");
  u_attr(node, "type", zxv_string("button"));
  u_attr(node, "role", zxv_string("switch"));
  u_attr(node, "aria-label", u_get(props, "label"));
  u_attr(node, "aria-checked", u_get(props, "checked"));
  u_attr(node, "disabled", m_optional(props, "disabled", zxv_boolean(0)));
  u_attr(node, "onClick", u_bind(control_binding, props, SWITCH_CHANGE, 0));
  return node;
}

zx_value mui_checkbox(zx_value props) {
  zx_value children = zxv_array();
  zx_value input = u_node("input", "", zxv_undefined());
  const char *keys[] = {"id", "name", "value", "checked"};
  for (size_t i = 0; i < 4; i++) {
    m_copy(input, props, keys[i]);
  }
  u_attr(input, "onChange", u_bind(control_event, props, 0, 0));
  u_attr(input, "type", zxv_string("checkbox"));
  u_attr(input, "className", m_optional(props, "className", zxv_string("")));
  u_attr(input, "aria-label", u_get(props, "label"));
  u_attr(input, "required", zxv_boolean(zxv_truth(u_get(props, "required"))));
  u_attr(input, "defaultChecked",
         zxv_boolean(zxv_truth(u_get(props, "defaultChecked"))));
  u_attr(input, "indeterminate", m_optional(props, "indeterminate", zxv_boolean(0)));
  u_attr(input, "disabled", m_optional(props, "disabled", zxv_boolean(0)));
  u_push(children, input);
  u_push(children, u_node("span", "", u_get(props, "label")));
  zx_value node = u_node("label", "", children);
  u_attr(node, "htmlFor", u_get(props, "id"));
  u_attr(node, "className", u_bind(control_binding, props, CHOICE_CLASS, 0));
  return node;
}

zx_value mui_slider(zx_value props) {
  zx_value node = u_node("input", "", zxv_undefined());
  const char *keys[] = {"id", "name", "value"};
  for (size_t i = 0; i < 3; i++) {
    m_copy(node, props, keys[i]);
  }
  u_attr(node, "className",
         m_join(zxv_string("mui-slider "),
                m_optional(props, "className", zxv_string(""))));
  u_attr(node, "type", zxv_string("range"));
  u_attr(node, "min", m_default(u_get(props, "min"), zxv_number(0)));
  u_attr(node, "max", m_default(u_get(props, "max"), zxv_number(100)));
  u_attr(node, "step", m_default(u_get(props, "step"), zxv_number(1)));
  u_attr(node, "aria-label", u_get(props, "label"));
  u_attr(node, "aria-valuetext", u_get(props, "valueText"));
  u_attr(node, "disabled", m_optional(props, "disabled", zxv_boolean(0)));
  u_attr(node, "onInput", u_bind(control_event, props, 0, 0));
  u_attr(node, "onChange", u_bind(control_event, props, 1, 0));
  return node;
}

zx_value mui_accordion(zx_value props) {
  zx_value children = zxv_array(), heading_children = zxv_array();
  u_push(heading_children,
         u_node("span", "mui-accordion-label", u_get(props, "label")));
  zx_value indicator = u_node("span", "mui-accordion-indicator",
                              u_bind(control_binding, props, ACCORDION_INDICATOR, 0));
  u_attr(indicator, "aria-hidden", zxv_boolean(1));
  u_push(heading_children, indicator);
  zx_value button = u_node("button", "mui-accordion-summary", heading_children);
  u_attr(button, "id", m_add(u_get(props, "id"), "-summary"));
  u_attr(button, "type", zxv_string("button"));
  u_attr(button, "aria-label", u_get(props, "label"));
  u_attr(button, "aria-expanded", u_get(props, "expanded"));
  u_attr(button, "aria-controls", m_add(u_get(props, "id"), "-panel"));
  u_attr(button, "disabled", m_optional(props, "disabled", zxv_boolean(0)));
  u_attr(button, "onClick", u_bind(control_binding, props, ACCORDION_CHANGE, 0));
  u_push(children, u_node("h3", "mui-accordion-heading", button));
  zx_value panel = u_node("div", "mui-accordion-details", u_get(props, "children"));
  u_attr(panel, "id", m_add(u_get(props, "id"), "-panel"));
  u_attr(panel, "role", zxv_string("region"));
  u_attr(panel, "aria-labelledby", m_add(u_get(props, "id"), "-summary"));
  u_attr(panel, "when", u_get(props, "expanded"));
  u_push(children, panel);
  zx_value node = u_node("section", "mui-accordion", children);
  m_copy(node, props, "id");
  return node;
}

enum {
  RADIO_CHILDREN,
  RADIO_CLASS,
  RADIO_TAB,
  RADIO_CHECKED,
  RADIO_DISABLED,
  RADIO_CHANGE
};

static int radio_disabled(zx_value props, zx_value item) {
  return zxv_truth(u_get(item, "disabled")) || zxv_truth(u_read(props, "disabled"));
}

static zx_value radio_stop(zx_value props) {
  zx_value items = u_read(props, "items"), first = zxv_string("");
  for (size_t i = 0; i < u_length(items); i++) {
    zx_value item = u_at(items, i), id = u_get(item, "id");
    if (radio_disabled(props, item)) {
      continue;
    }
    if (zxv_equal(id, u_read(props, "value"))) {
      return id;
    }
    if (!zxv_truth(first)) {
      first = id;
    }
  }
  return first;
}

static zx_value radio_binding(zx_value capture, zx_value arguments) {
  zx_value context = u_at(capture, 0);
  int op = u_int(capture, 1);
  zx_value props = u_get(context, "props"), item = u_get(context, "item");
  if (op == RADIO_CHILDREN) {
    zx_value items = u_read(props, "items"), children = zxv_array();
    for (size_t i = 0; i < u_length(items); i++) {
      zx_value option = u_at(items, i), state = zxv_object();
      u_set(state, "props", props);
      u_set(state, "item", option);
      zx_value id = m_id(props, "-", u_get(option, "id"));
      zx_value input = u_node("input", "", zxv_undefined());
      u_attr(input, "id", id);
      u_attr(input, "type", zxv_string("radio"));
      u_attr(input, "name", m_optional(props, "name", u_get(props, "id")));
      u_attr(input, "value", u_get(option, "id"));
      u_attr(input, "aria-label", u_get(option, "label"));
      u_attr(input, "required", zxv_boolean(zxv_truth(u_get(props, "required"))));
      const char *keys[] = {"tabIndex", "checked", "disabled", "onChange"};
      for (int j = 0; j < 4; j++) {
        u_attr(input, keys[j], u_bind(radio_binding, state, RADIO_TAB + j, 0));
      }
      zx_value pair = zxv_array();
      u_push(pair, input);
      u_push(pair, u_node("span", "", u_get(option, "label")));
      zx_value label = u_node("label", "", pair);
      u_attr(label, "htmlFor", id);
      u_attr(label, "className", u_bind(radio_binding, state, RADIO_CLASS, 0));
      u_push(children, label);
    }
    return children;
  }
  if (op == RADIO_CLASS) {
    return zxv_string(radio_disabled(props, item) ? "mui-form-label mui-choice-disabled"
                                                  : "mui-form-label ");
  }
  if (op == RADIO_TAB) {
    return zxv_number(zxv_equal(u_get(item, "id"), radio_stop(props)) ? 0 : -1);
  }
  if (op == RADIO_CHECKED) {
    return zxv_boolean(zxv_equal(u_get(item, "id"), u_read(props, "value")));
  }
  if (op == RADIO_DISABLED) {
    return zxv_boolean(radio_disabled(props, item));
  }
  if (zxv_truth(u_at(arguments, 0))) {
    zx_value id = u_get(item, "id");
    u_call(u_get(props, "onChange"), &id, 1);
  }
  return zxv_undefined();
}

zx_value mui_radio_group(zx_value props) {
  zx_value context = zxv_object();
  u_set(context, "props", props);
  zx_value node = u_node("div", "", u_bind(radio_binding, context, RADIO_CHILDREN, 0));
  m_copy(node, props, "id");
  u_attr(node, "role", zxv_string("radiogroup"));
  u_attr(node, "aria-label", u_get(props, "label"));
  u_attr(node, "aria-required", zxv_boolean(zxv_truth(u_get(props, "required"))));
  int row = zxv_truth(u_get(props, "row"));
  u_attr(node, "aria-orientation", zxv_string(row ? "horizontal" : "vertical"));
  u_attr(node, "className",
         m_join(zxv_string(row ? "mui-radio-group mui-radio-group-row "
                               : "mui-radio-group  "),
                m_optional(props, "className", zxv_string(""))));
  return node;
}
