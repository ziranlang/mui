#include "material.h"

/* The public component names share a single conversion from TSX props to
 * semantic ZX nodes. Leave event handlers and lazy children intact. */
zx_value material_node(zx_value props, zx_value tag, zx_value classes) {
  tag = m_optional(props, "component", tag);
  zx_value extra = u_get(props, "className");
  if (zxv_truth(extra)) {
    classes = zxv_truth(classes) ? m_join(m_add(classes, " "), extra) : extra;
  }
  zx_value content = u_get(props, "children");
  zx_value node = u_element(tag, zxv_object(),
                            zxv_is_array(content) ? content : u_children(content));
  u_attr(node, "className", classes);
  zx_value attrs = u_get(node, "props");
  M_FORWARD(attrs, props, "id");
  M_FORWARD(attrs, props, "key");
  M_FORWARD(attrs, props, "role");
  M_FORWARD(attrs, props, "aria-label");
  M_FORWARD(attrs, props, "aria-labelledby");
  M_FORWARD(attrs, props, "aria-describedby");
  M_FORWARD(attrs, props, "aria-controls");
  M_FORWARD(attrs, props, "aria-expanded");
  M_FORWARD(attrs, props, "aria-pressed");
  M_FORWARD(attrs, props, "aria-current");
  M_FORWARD(attrs, props, "onKeyDown");
  M_FORWARD(attrs, props, "onPointerDown");
  M_FORWARD(attrs, props, "onPointerMove");
  M_FORWARD(attrs, props, "onPointerUp");
  M_FORWARD(attrs, props, "onPointerCancel");
  M_FORWARD(attrs, props, "onClick");
  M_FORWARD(attrs, props, "tabIndex");
  M_FORWARD(attrs, props, "style");
  return node;
}

zx_value mui_button(zx_value props) {
  zx_value variant = m_optional(props, "variant", zxv_string("text"));
  zx_value classes =
      u_is(variant, "contained") ? zxv_string("mui-filled") : token_class(variant);
  zx_value color = m_optional(props, "color", zxv_string("primary"));
  classes = m_join(m_add(classes, " mui-"), color);
  zx_value size = m_optional(props, "size", zxv_string("medium"));
  if (!u_is(size, "medium")) {
    classes = m_join(m_add(classes, " mui-"), size);
  }
  if (zxv_truth(u_get(props, "fullWidth"))) {
    classes = m_add(classes, " mui-full-width");
  }
  zx_value before = u_get(props, "startIcon"), after = u_get(props, "endIcon");
  if (!zxv_truth(before) && !zxv_truth(after)) {
    return action(props, classes);
  }
  zx_value node = action(props, m_add(classes, " mui-button-icons"));
  zx_value content = u_get(node, "children");
  u_set(node, "children", zxv_array());
  add_part(node, "span", "mui-start-icon", before);
  for (size_t i = 0; i < u_length(content); i++) {
    u_push(u_get(node, "children"), u_at(content, i));
  }
  add_part(node, "span", "mui-end-icon", after);
  return node;
}

static zx_value surface(zx_value props, const char *base) {
  zx_value classes = zxv_string(base);
  if (u_is(u_get(props, "variant"), "outlined")) {
    classes = m_add(classes, " mui-card-outlined");
  } else {
    zx_value elevation = m_optional(props, "elevation", zxv_number(1));
    classes = m_join(m_add(classes, " mui-elevation-"), elevation);
  }
  if (zxv_truth(u_get(props, "square"))) {
    classes = m_add(classes, " mui-square");
  }
  return material_node(props, zxv_string("div"), classes);
}

zx_value mui_card(zx_value props) {
  return surface(props, "mui-card");
}

zx_value mui_paper(zx_value props) {
  return surface(props, "mui-paper");
}

zx_value mui_box(zx_value props) {
  return material_node(props, zxv_string("div"), zxv_string(""));
}

zx_value mui_stack(zx_value props) {
  zx_value direction = m_optional(props, "direction", zxv_string("column"));
  zx_value spacing = m_optional(props, "spacing", zxv_number(0));
  zx_value node = material_node(props, zxv_string("div"), zxv_string("mui-stack"));
  zx_value style = m_join(zxv_string("flex-direction:"), direction);
  u_attr(node, "style",
         u_number_suffix(m_add(style, ";gap:"), zxv_as_number(spacing) * 8, "px"));
  return node;
}

zx_value mui_typography(zx_value props) {
  zx_value variant = m_optional(props, "variant", zxv_string("body1"));
  zx_value tag = zxv_string("span");
  if (u_is(variant, "body1") || u_is(variant, "body2")) {
    tag = zxv_string("p");
  } else if (u_is(variant, "subtitle1") || u_is(variant, "subtitle2")) {
    tag = zxv_string("h6");
  } else if (u_length(variant) == 2 && u_code(variant, 0) == 'h') {
    tag = variant;
  }
  return material_node(props, m_optional(props, "component", tag),
                       token_class(variant));
}

zx_value mui_divider(zx_value props) {
  return material_node(props, zxv_string("hr"), zxv_string("mui-divider"));
}

zx_value mui_chip(zx_value props) {
  zx_value color = m_optional(props, "color", zxv_string("primary"));
  zx_value classes = m_join(zxv_string("mui-chip mui-"), color);
  if (u_is(u_get(props, "size"), "small")) {
    classes = m_add(classes, " mui-small");
  }
  zx_value node = material_node(props, zxv_string("div"), classes);
  u_set(node, "children", u_children(u_get(props, "label")));
  return node;
}

zx_value mui_alert(zx_value props) {
  zx_value severity = m_optional(props, "severity", zxv_string("success"));
  zx_value classes = m_join(zxv_string("mui-alert mui-"), severity);
  zx_value variant = m_optional(props, "variant", zxv_string("standard"));
  if (!u_is(variant, "standard")) {
    classes = m_join(m_add(classes, " mui-alert-"), variant);
  }
  zx_value node = material_node(props, zxv_string("div"), classes);
  u_attr(node, "role", m_optional(props, "role", zxv_string("alert")));
  return node;
}

zx_value mui_avatar(zx_value props) {
  return material_node(props, zxv_string("div"), zxv_string("mui-avatar"));
}

zx_value mui_list(zx_value props) {
  return material_node(props, zxv_string("ul"), zxv_string("mui-list"));
}

zx_value mui_list_item(zx_value props) {
  return material_node(props, zxv_string("li"), zxv_string("mui-list-item"));
}

/* A stateful control owns a component frame. Keep its hooks out of the
 * caller's hook sequence, including when controls are conditional or keyed. */
static zx_value render_control(zx_value hooks, zx_value args) {
  return zxv_call2(u_get(hooks, "render"), u_at(args, 0), hooks);
}

zx_value material_control(zx_value render, zx_value state, zx_value id,
                          zx_value component) {
  zx_value hooks = zxv_object();
  u_set(hooks, "render", render);
  u_set(hooks, "state", state);
  u_set(hooks, "id", id);
  return zxv_call1(component, zxv_bind(render_control, hooks));
}
