#include "material.h"

/* TSX supplies a record of the caller's own properties. Inspect those keys
 * before loading values so a small component need not read every possible
 * event handler and ARIA attribute. Never pass component-only props to DOM. */
static int material_attribute(zx_value key) {
  return u_is(key, "id") || u_is(key, "key") || u_is(key, "role") ||
         u_is(key, "style") || u_is(key, "tabIndex") || u_is(key, "onClick") ||
         u_is(key, "onKeyDown") || u_is(key, "onPointerDown") ||
         u_is(key, "onPointerMove") || u_is(key, "onPointerUp") ||
         u_is(key, "onPointerCancel") || u_is(key, "aria-label") ||
         u_is(key, "aria-labelledby") || u_is(key, "aria-describedby") ||
         u_is(key, "aria-controls") || u_is(key, "aria-expanded") ||
         u_is(key, "aria-pressed") || u_is(key, "aria-current");
}

/* The public component names share a single conversion from TSX props to
 * semantic ZX nodes. Leave event handlers and lazy children intact. */
zx_value material_node(zx_value props, zx_value tag, zx_value classes) {
  return material_content(props, tag, classes, material_children(props));
}

zx_value material_content(zx_value props, zx_value tag, zx_value classes,
                          zx_value children) {
  tag = m_optional(props, "component", tag);
  zx_value extra = u_get(props, "className");
  if (zxv_truth(extra)) {
    classes = zxv_truth(classes) ? m_join(m_add(classes, " "), extra) : extra;
  }
  zx_value attrs = zxv_record("className", classes);
  zx_value keys = zxv_keys(props);
  size_t count = (size_t)zxv_length(keys);
  for (size_t i = 0; i < count; i++) {
    zx_value key = u_at(keys, i);
    if (material_attribute(key)) {
      zx_value value = zxv_get(props, key);
      if (!u_is_undefined(value)) {
        zxv_set(attrs, key, value);
      }
    }
  }
  return u_element(tag, attrs, children);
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
  return material_node(props, tag, token_class(variant));
}

zx_value mui_divider(zx_value props) {
  return material_node(props, zxv_string("hr"), zxv_string("mui-divider"));
}

zx_value mui_chip(zx_value props) {
  zx_value color = m_optional(props, "color", zxv_string("primary"));
  zx_value classes = u_is(color, "primary")
                         ? zxv_string("mui-chip mui-primary")
                         : m_join(zxv_string("mui-chip mui-"), color);
  if (u_is(u_get(props, "size"), "small")) {
    classes = zxv_concat(classes, zxv_string(" mui-small"));
  }
  return material_content(props, zxv_string("div"), classes,
                          u_children(u_get(props, "label")));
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
