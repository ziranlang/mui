#include "mui.h"

/* The public component names share a single conversion from TSX props to
 * semantic ZX nodes. Leave event handlers and lazy children intact. */
static zx_value material_node(zx_value props, zx_value tag, zx_value classes) {
  zx_value extra = u_get(props, "className");
  if (zxv_truth(extra)) {
    classes = zxv_truth(classes) ? m_join(m_add(classes, " "), extra) : extra;
  }
  zx_value content = u_get(props, "children");
  zx_value node = u_element(tag, zxv_object(),
                            zxv_is_array(content) ? content : u_children(content));
  u_attr(node, "className", classes);
  const char *keys[] = {"id", "role", "aria-label", "onClick"};
  u_copy_attrs(node, props, keys, u_count(keys));
  return node;
}

static zx_value token_class(zx_value value) {
  return m_join(zxv_string("mui-"), value);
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
  zx_value node = material_node(props, zxv_string("button"), classes);
  u_attr(node, "type", m_optional(props, "type", zxv_string("button")));
  u_attr(node, "disabled", m_optional(props, "disabled", zxv_boolean(0)));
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
  zx_value node = material_node(props, zxv_string("div"),
                                m_join(zxv_string("mui-chip mui-"), color));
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
