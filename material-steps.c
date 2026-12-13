#include "material.h"

/* An error replaces the step number with a warning icon. An element icon is
 * shown as given. */
static zx_value step_icon(zx_value number, int completed, int active, int error) {
  if (error) {
    zx_value warning = path_icon("M1 21h22L12 2 1 21zm12-3h-2v-2h2v2zm0-4h-2v-4h2v4z");
    u_attr(warning, "className", zxv_string("mui-svg-icon mui-step-error"));
    return warning;
  }
  if (!zxv_is_number(number) && !zxv_is_string(number)) {
    return number;
  }
  zx_value icon = u_node("svg",
                         completed || active ? "mui-svg-icon mui-current-step"
                                             : "mui-svg-icon mui-future-step",
                         zxv_undefined());
  u_attr(icon, "viewBox", zxv_string("0 0 24 24"));
  u_attr(icon, "aria-hidden", zxv_string("true"));
  zx_value circle = u_node("circle", "", zxv_undefined());
  u_attr(circle, "cx", zxv_number(12));
  u_attr(circle, "cy", zxv_number(12));
  u_attr(circle, "r", zxv_number(12));
  u_push(u_get(icon, "children"), circle);
  if (completed) {
    zx_value tick = u_node("path", "mui-step-mark", zxv_undefined());
    u_attr(tick, "d", zxv_string("M5 12l2-2 3 3 7-7 2 2-9 9z"));
    u_push(u_get(icon, "children"), tick);
  } else {
    zx_value text = u_node("text", "mui-step-mark", number);
    u_attr(text, "x", zxv_number(12));
    u_attr(text, "y", zxv_number(16));
    u_attr(text, "text-anchor", zxv_string("middle"));
    u_push(u_get(icon, "children"), text);
  }
  return icon;
}

zx_value mat_step_icon(zx_value props) {
  zx_value icon =
      step_icon(u_get(props, "icon"), zxv_truth(u_get(props, "completed")),
                zxv_truth(u_get(props, "active")), zxv_truth(u_get(props, "error")));
  if (u_is_object(icon)) {
    m_copy(icon, props, "id");
  }
  return icon;
}

zx_value mat_step_label(zx_value props) {
  zx_value label = part(props, "span", "mui-step-label");
  add_part(label, "small", "mui-step-note", u_get(props, "optional"));
  u_set(label, "stepLabel", zxv_boolean(1));
  zx_value icon = u_get(props, "icon");
  if (!u_is_undefined(icon) && !u_is_null(icon)) {
    zx_value children =
        u_children(u_node("span", "mui-step-icon-slot",
                          step_icon(icon, 0, 0, zxv_truth(u_get(props, "error")))));
    u_push(children, u_get(label, "children"));
    u_set(label, "children", children);
    u_set(label, "stepIcon", zxv_boolean(1));
  }
  return label;
}

zx_value mat_step_button(zx_value props) {
  zx_value button = action(props, zxv_string("mui-step-button"));
  u_set(button, "stepLabel", zxv_boolean(1));
  return button;
}

zx_value mat_step_content(zx_value props) {
  zx_value content = part(props, "div", "mui-step-content");
  u_set(content, "stepContent", zxv_boolean(1));
  return content;
}

zx_value mat_step_connector(zx_value props) {
  zx_value item = part(props, "div", "mui-step-connector");
  add_part(item, "span", "mui-step-line", zxv_string(""));
  return item;
}

zx_value mat_step(zx_value props) {
  zx_value step = part(props, "div", "mui-step");
  u_set(step, "completed", u_get(props, "completed"));
  u_set(step, "active", u_get(props, "active"));
  u_set(step, "disabled", u_get(props, "disabled"));
  u_set(step, "expanded", u_get(props, "expanded"));
  return step;
}

static void step_state(zx_value step, int index, int count, int current, int linear) {
  int active = zxv_truth(m_optional(step, "active", zxv_boolean(index == current)));
  int complete =
      zxv_truth(m_optional(step, "completed", zxv_boolean(linear && index < current)));
  int disabled =
      zxv_truth(m_optional(step, "disabled", zxv_boolean(linear && index > current)));
  zx_value items = u_get(step, "children");
  for (size_t i = 0; i < u_length(items); i++) {
    zx_value item = u_at(items, i);
    if (!u_is_object(item)) {
      continue;
    }
    if (zxv_truth(u_get(item, "stepLabel"))) {
      if (!zxv_truth(u_get(item, "stepIcon"))) {
        zx_value children =
            u_children(step_icon(zxv_number(index + 1), complete, active, 0));
        u_push(children, u_get(item, "children"));
        u_set(item, "children", children);
      }
      if (u_is(u_get(item, "tag"), "button")) {
        u_attr(item, "disabled", zxv_boolean(disabled));
        u_attr(item, "role", zxv_string("tab"));
        u_attr(item, "aria-selected", flag_text(active));
        u_attr(item, "aria-posinset", zxv_number(index + 1));
        u_attr(item, "aria-setsize", zxv_number(count));
        u_set(step, "stepButton", zxv_boolean(1));
      }
    } else if (zxv_truth(u_get(item, "stepContent")) && !active &&
               !zxv_truth(u_get(step, "expanded"))) {
      u_set(item, "children", zxv_array());
    }
  }
}

zx_value mat_stepper(zx_value props) {
  int vertical = u_is(u_get(props, "orientation"), "vertical");
  zx_value node = part(props, "div", vertical ? "mui-steps mui-column" : "mui-steps");
  zx_value children = u_get(node, "children"), output = zxv_array();
  zx_value connector = u_get(props, "connector");
  int active = (int)u_num(props, "activeStep"),
      linear = !zxv_truth(u_get(props, "nonLinear"));
  int count = 0, tabs = 0;
  for (size_t i = 0; i < u_length(children); i++) {
    count += u_is_object(u_at(children, i));
  }
  for (size_t i = 0; i < u_length(children); i++) {
    zx_value step = u_at(children, i);
    if (!u_is_object(step)) {
      continue;
    }
    if (i && !u_is_null(connector)) {
      u_push(output,
             u_is_undefined(connector) ? mat_step_connector(zxv_object()) : connector);
    }
    step_state(step, (int)i, count, active, linear);
    tabs |= zxv_truth(u_get(step, "stepButton"));
    u_push(output, step);
  }
  if (tabs) {
    u_attr(node, "role", zxv_string("tablist"));
    u_attr(node, "aria-orientation", zxv_string(vertical ? "vertical" : "horizontal"));
  }
  u_set(node, "children", output);
  return node;
}

zx_value mat_mobile_stepper(zx_value props) {
  zx_value classes = m_join(zxv_string("mui-mobile-stepper mui-mobile-"),
                            m_optional(props, "position", zxv_string("bottom")));
  zx_value node = material_node(props, zxv_string("div"), classes);
  double steps = u_num(props, "steps"), current = u_num(props, "activeStep");
  zx_value children = u_children(u_get(props, "backButton")),
           variant = u_get(props, "variant");
  if (u_is(variant, "text")) {
    u_push(children, m_join(m_add(zxv_number(current + 1), " / "), zxv_number(steps)));
  } else if (u_is(variant, "progress")) {
    zx_value meter = u_node("progress", "", zxv_undefined());
    u_attr(meter, "max", zxv_number(u_max(steps - 1, 1)));
    u_attr(meter, "value", zxv_number(current));
    u_push(children, meter);
  } else {
    zx_value dots = u_node("div", "mui-step-dots", zxv_undefined());
    for (int i = 0; i < steps; i++) {
      add_part(dots, "span",
               i == current ? "mui-step-dot mui-current-step" : "mui-step-dot",
               zxv_string(""));
    }
    u_push(children, dots);
  }
  u_push(children, u_get(props, "nextButton"));
  u_set(node, "children", children);
  return node;
}
