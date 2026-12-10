#include "native.h"

enum { SWITCH_CHANGE, ACCORDION_CHANGE, ACCORDION_INDICATOR, CHOICE_CLASS };

static UI_NATIVE(control_binding) {
  UI_SCOPE;
  UI_CONTEXT;
  if (op == CHOICE_CLASS) {
    UI_RETURN(u_text(s, zx_truth(u_read(s, context, "disabled"))
                            ? "mui-form-label mui-choice-disabled"
                            : "mui-form-label "));
  }
  const char *property = op == SWITCH_CHANGE ? "checked" : "expanded";
  int value = zx_truth(u_read(s, context, property));
  if (op == ACCORDION_INDICATOR) {
    UI_RETURN(u_text(s, value ? "−" : "+"));
  }
  ZxValue next = zx_boolean(!value);
  u_call(s, u_get(s, context, "onChange"), &next, 1);
  UI_RETURN(zx_void());
}

static UI_NATIVE(control_event) {
  UI_SCOPE;
  UI_CONTEXT;
  ZxValue handler = u_get(s, context, op ? "onCommit" : "onChange");
  if (zx_truth(handler)) {
    u_call(s, handler, args, count);
  }
  UI_RETURN(zx_void());
}

static UI_NATIVE(mui_switch) {
  UI_SCOPE;
  ZxValue props = m_argument(args, count, 0);
  ZxValue thumb = u_node(s, "div", "mui-switch-thumb", zx_void());
  ZxValue node = u_node(s, "button", "mui-switch", thumb);
  m_copy(s, node, props, "id");
  u_attr(s, node, "type", u_text(s, "button"));
  u_attr(s, node, "role", u_text(s, "switch"));
  u_attr(s, node, "aria-label", u_get(s, props, "label"));
  u_attr(s, node, "aria-checked", u_get(s, props, "checked"));
  u_attr(s, node, "disabled", m_optional(s, props, "disabled", zx_boolean(0)));
  u_attr(s, node, "onClick", u_bind(s, control_binding, props, SWITCH_CHANGE, 0));
  UI_RETURN(node);
}

static UI_NATIVE(checkbox) {
  UI_SCOPE;
  ZxValue props = m_argument(args, count, 0), children = u_array(s);
  ZxValue input = u_node(s, "input", "", zx_void());
  const char *keys[] = {"id", "name", "value", "checked"};
  for (size_t i = 0; i < 4; i++) {
    m_copy(s, input, props, keys[i]);
  }
  u_attr(s, input, "onChange", u_bind(s, control_event, props, 0, 0));
  u_attr(s, input, "type", u_text(s, "checkbox"));
  u_attr(s, input, "className", m_optional(s, props, "className", u_text(s, "")));
  u_attr(s, input, "aria-label", u_get(s, props, "label"));
  u_attr(s, input, "required", zx_boolean(zx_truth(u_get(s, props, "required"))));
  u_attr(s, input, "defaultChecked",
         zx_boolean(zx_truth(u_get(s, props, "defaultChecked"))));
  u_attr(s, input, "indeterminate",
         m_optional(s, props, "indeterminate", zx_boolean(0)));
  u_attr(s, input, "disabled", m_optional(s, props, "disabled", zx_boolean(0)));
  u_push(s, children, input);
  u_push(s, children, u_node(s, "span", "", u_get(s, props, "label")));
  ZxValue node = u_node(s, "label", "", children);
  u_attr(s, node, "htmlFor", u_get(s, props, "id"));
  u_attr(s, node, "className", u_bind(s, control_binding, props, CHOICE_CLASS, 0));
  UI_RETURN(node);
}

static UI_NATIVE(slider) {
  UI_SCOPE;
  ZxValue props = m_argument(args, count, 0);
  ZxValue node = u_node(s, "input", "", zx_void());
  const char *keys[] = {"id", "name", "value"};
  for (size_t i = 0; i < 3; i++) {
    m_copy(s, node, props, keys[i]);
  }
  u_attr(s, node, "className",
         m_join(s, u_text(s, "mui-slider "),
                m_optional(s, props, "className", u_text(s, ""))));
  u_attr(s, node, "type", u_text(s, "range"));
  u_attr(s, node, "min", m_default(u_get(s, props, "min"), zx_number(0)));
  u_attr(s, node, "max", m_default(u_get(s, props, "max"), zx_number(100)));
  u_attr(s, node, "step", m_default(u_get(s, props, "step"), zx_number(1)));
  u_attr(s, node, "aria-label", u_get(s, props, "label"));
  u_attr(s, node, "aria-valuetext", u_get(s, props, "valueText"));
  u_attr(s, node, "disabled", m_optional(s, props, "disabled", zx_boolean(0)));
  u_attr(s, node, "onInput", u_bind(s, control_event, props, 0, 0));
  u_attr(s, node, "onChange", u_bind(s, control_event, props, 1, 0));
  UI_RETURN(node);
}

static UI_NATIVE(accordion) {
  UI_SCOPE;
  ZxValue props = m_argument(args, count, 0), children = u_array(s),
          heading_children = u_array(s);
  u_push(s, heading_children,
         u_node(s, "span", "mui-accordion-label", u_get(s, props, "label")));
  ZxValue indicator = u_node(s, "span", "mui-accordion-indicator",
                             u_bind(s, control_binding, props, ACCORDION_INDICATOR, 0));
  u_attr(s, indicator, "aria-hidden", zx_boolean(1));
  u_push(s, heading_children, indicator);
  ZxValue button = u_node(s, "button", "mui-accordion-summary", heading_children);
  u_attr(s, button, "id", m_add(s, u_get(s, props, "id"), "-summary"));
  u_attr(s, button, "type", u_text(s, "button"));
  u_attr(s, button, "aria-label", u_get(s, props, "label"));
  u_attr(s, button, "aria-expanded", u_get(s, props, "expanded"));
  u_attr(s, button, "aria-controls", m_add(s, u_get(s, props, "id"), "-panel"));
  u_attr(s, button, "disabled", m_optional(s, props, "disabled", zx_boolean(0)));
  u_attr(s, button, "onClick", u_bind(s, control_binding, props, ACCORDION_CHANGE, 0));
  u_push(s, children, u_node(s, "h3", "mui-accordion-heading", button));
  ZxValue panel =
      u_node(s, "div", "mui-accordion-details", u_get(s, props, "children"));
  u_attr(s, panel, "id", m_add(s, u_get(s, props, "id"), "-panel"));
  u_attr(s, panel, "role", u_text(s, "region"));
  u_attr(s, panel, "aria-labelledby", m_add(s, u_get(s, props, "id"), "-summary"));
  u_attr(s, panel, "when", u_get(s, props, "expanded"));
  u_push(s, children, panel);
  ZxValue node = u_node(s, "section", "mui-accordion", children);
  m_copy(s, node, props, "id");
  UI_RETURN(node);
}

enum {
  RADIO_CHILDREN,
  RADIO_CLASS,
  RADIO_TAB,
  RADIO_CHECKED,
  RADIO_DISABLED,
  RADIO_CHANGE
};

static int radio_disabled(UiScope *s, ZxValue props, ZxValue item) {
  return zx_truth(u_get(s, item, "disabled")) || zx_truth(u_read(s, props, "disabled"));
}

static ZxValue radio_stop(UiScope *s, ZxValue props) {
  ZxValue items = u_read(s, props, "items"), first = u_text(s, "");
  for (size_t i = 0; i < u_length(items); i++) {
    ZxValue item = u_at(s, items, i), id = u_get(s, item, "id");
    if (radio_disabled(s, props, item)) {
      continue;
    }
    if (m_equal(id, u_read(s, props, "value"))) {
      return id;
    }
    if (!zx_truth(first)) {
      first = id;
    }
  }
  return first;
}

static UI_NATIVE(radio_binding) {
  UI_SCOPE;
  UI_CONTEXT;
  ZxValue props = u_get(s, context, "props"), item = u_get(s, context, "item");
  if (op == RADIO_CHILDREN) {
    ZxValue items = u_read(s, props, "items"), children = u_array(s);
    for (size_t i = 0; i < u_length(items); i++) {
      ZxValue option = u_at(s, items, i), state = u_object(s);
      u_set(s, state, "props", props);
      u_set(s, state, "item", option);
      ZxValue id = m_id(s, props, "-", u_get(s, option, "id"));
      ZxValue input = u_node(s, "input", "", zx_void());
      u_attr(s, input, "id", id);
      u_attr(s, input, "type", u_text(s, "radio"));
      u_attr(s, input, "name", m_optional(s, props, "name", u_get(s, props, "id")));
      u_attr(s, input, "value", u_get(s, option, "id"));
      u_attr(s, input, "aria-label", u_get(s, option, "label"));
      u_attr(s, input, "required", zx_boolean(zx_truth(u_get(s, props, "required"))));
      const char *keys[] = {"tabIndex", "checked", "disabled", "onChange"};
      for (int j = 0; j < 4; j++) {
        u_attr(s, input, keys[j], u_bind(s, radio_binding, state, RADIO_TAB + j, 0));
      }
      ZxValue pair = u_array(s);
      u_push(s, pair, input);
      u_push(s, pair, u_node(s, "span", "", u_get(s, option, "label")));
      ZxValue label = u_node(s, "label", "", pair);
      u_attr(s, label, "htmlFor", id);
      u_attr(s, label, "className", u_bind(s, radio_binding, state, RADIO_CLASS, 0));
      u_push(s, children, label);
    }
    UI_RETURN(children);
  }
  if (op == RADIO_CLASS) {
    UI_RETURN(u_text(s, radio_disabled(s, props, item)
                            ? "mui-form-label mui-choice-disabled"
                            : "mui-form-label "));
  }
  if (op == RADIO_TAB) {
    UI_RETURN(zx_number(m_equal(u_get(s, item, "id"), radio_stop(s, props)) ? 0 : -1));
  }
  if (op == RADIO_CHECKED) {
    UI_RETURN(zx_boolean(m_equal(u_get(s, item, "id"), u_read(s, props, "value"))));
  }
  if (op == RADIO_DISABLED) {
    UI_RETURN(zx_boolean(radio_disabled(s, props, item)));
  }
  if (count && zx_truth(args[0])) {
    ZxValue id = u_get(s, item, "id");
    u_call(s, u_get(s, props, "onChange"), &id, 1);
  }
  UI_RETURN(zx_void());
}

static UI_NATIVE(radio_group) {
  UI_SCOPE;
  ZxValue props = m_argument(args, count, 0), context = u_object(s);
  u_set(s, context, "props", props);
  ZxValue node =
      u_node(s, "div", "", u_bind(s, radio_binding, context, RADIO_CHILDREN, 0));
  m_copy(s, node, props, "id");
  u_attr(s, node, "role", u_text(s, "radiogroup"));
  u_attr(s, node, "aria-label", u_get(s, props, "label"));
  u_attr(s, node, "aria-required", zx_boolean(zx_truth(u_get(s, props, "required"))));
  int row = zx_truth(u_get(s, props, "row"));
  u_attr(s, node, "aria-orientation", u_text(s, row ? "horizontal" : "vertical"));
  u_attr(s, node, "className",
         m_join(s,
                u_text(s, row ? "mui-radio-group mui-radio-group-row "
                              : "mui-radio-group  "),
                m_optional(s, props, "className", u_text(s, ""))));
  UI_RETURN(node);
}

void mui_controls_register(ZxRuntime *r) {
  zx_register_native(r, "mui.Switch", mui_switch);
  zx_register_native(r, "mui.Checkbox", checkbox);
  zx_register_native(r, "mui.Slider", slider);
  zx_register_native(r, "mui.Accordion", accordion);
  zx_register_native(r, "mui.RadioGroup", radio_group);
}
