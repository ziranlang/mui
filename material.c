#include "material.h"

/* TSX supplies a record of the caller's own properties. Inspect those keys
 * before loading values so a small component need not read every possible
 * event handler. ARIA and data attributes pass through as in Material UI.
 * Never pass component-only props to DOM. */
static int material_attribute(zx_value key) {
  if (u_length(key) <= 5) {
    return u_is(key, "id") || u_is(key, "key") || u_is(key, "role") ||
           u_is(key, "style");
  }
  /* Both prefixes require a nonempty suffix. Keep each literal in ZX so
   * forwarding a prop never needs a C string scan or byte conversion. */
  if (u_is(u_at(key, 4), "-")) {
    return zxv_truth(zxv_method1(key, "startsWith", zxv_string("aria-"))) ||
           zxv_truth(zxv_method1(key, "startsWith", zxv_string("data-")));
  }
  return u_is(key, "tabIndex") || u_is(key, "autoFocus") || u_is(key, "onClick") ||
         u_is(key, "onKeyDown") || u_is(key, "onPointerDown") ||
         u_is(key, "onPointerMove") || u_is(key, "onPointerUp") ||
         u_is(key, "onPointerCancel");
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

/* A vertical divider or one with content is a separator element. */
zx_value mui_divider(zx_value props) {
  zx_value orientation = m_optional(props, "orientation", zxv_string("horizontal"));
  int vertical = u_is(orientation, "vertical");
  int content = u_length(material_children(props)) > 0;
  zx_value classes =
      zxv_string(vertical ? "mui-divider mui-divider-vertical" : "mui-divider");
  if (zxv_truth(u_get(props, "flexItem"))) {
    classes = m_add(classes, " mui-divider-flex");
  }
  zx_value node =
      material_node(props, zxv_string(vertical || content ? "div" : "hr"), classes);
  if (!u_is(u_get(node, "tag"), "hr")) {
    u_attr(node, "role", m_optional(props, "role", zxv_string("separator")));
    u_attr(node, "aria-orientation", orientation);
  } else if (vertical) {
    u_attr(node, "aria-orientation", orientation);
  }
  return node;
}

/* A deletable chip removes itself with Backspace or Delete. */
static zx_value chip_key(zx_value props, zx_value args) {
  zx_value event = u_at(args, 0), own = u_get(props, "onKeyDown");
  if (u_is_function(own) && zxv_truth(zxv_call1(own, event))) {
    return zxv_boolean(1);
  }
  zx_value key = u_get(event, "key");
  if (u_is(key, "Backspace") || u_is(key, "Delete")) {
    zxv_call1(u_get(props, "onDelete"), event);
    return zxv_boolean(1);
  }
  return zxv_boolean(0);
}

zx_value mui_chip(zx_value props) {
  zx_value color = m_optional(props, "color", zxv_string("primary"));
  zx_value classes = u_is(color, "primary")
                         ? zxv_string("mui-chip mui-primary")
                         : m_join(zxv_string("mui-chip mui-"), color);
  if (u_is(u_get(props, "size"), "small")) {
    classes = zxv_concat(classes, zxv_string(" mui-small"));
  }
  zx_value remove = u_get(props, "onDelete");
  if (!u_is_function(remove)) {
    return material_content(props, zxv_string("div"), classes,
                            u_children(u_get(props, "label")));
  }
  zx_value icon =
      path_icon("M12 2C6.47 2 2 6.47 2 12s4.47 10 10 10 10-4.47 10-10S17.53 2 "
                "12 2zm5 13.59L15.59 17 12 13.41 8.41 17 7 15.59 10.59 12 7 "
                "8.41 8.41 7 12 10.59 15.59 7 17 8.41 13.41 12 17 15.59z");
  u_attr(icon, "className", zxv_string("mui-svg-icon mui-chip-delete"));
  u_attr(icon, "onClick", remove);
  zx_value node = material_content(
      props, zxv_string("div"), m_add(classes, " mui-chip-deletable"),
      zxv_list(u_node("span", "mui-chip-label", u_get(props, "label")), icon));
  u_attr(node, "tabIndex", m_optional(props, "tabIndex", zxv_number(0)));
  u_attr(node, "onKeyDown", zxv_bind(chip_key, props));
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
  zx_value action = u_get(props, "action"), close = u_get(props, "onClose");
  if (u_is_undefined(action) && u_is_function(close)) {
    zx_value button =
        u_node("button", "mui-icon-button mui-alert-close",
               path_icon("M19 6.41 17.59 5 12 10.59 6.41 5 5 6.41 10.59 12 "
                         "5 17.59 6.41 19 12 13.41 17.59 19 19 17.59 13.41 12z"));
    u_attr(button, "type", zxv_string("button"));
    u_attr(button, "aria-label", zxv_string("Close"));
    u_attr(button, "title", zxv_string("Close"));
    u_attr(button, "onClick", close);
    action = button;
  }
  if (!u_is_undefined(action)) {
    u_attr(node, "className",
           m_add(u_get(u_get(node, "props"), "className"), " mui-alert-actions"));
    zx_value message = u_node("div", "mui-alert-message", u_get(node, "children"));
    u_set(node, "children",
          zxv_list(message, u_node("div", "mui-alert-action", action)));
  }
  return node;
}

static zx_value image_failed(zx_value state, zx_value args) {
  (void)args;
  zxv_call1(u_get(state, "set"), u_get(state, "src"));
  return zxv_undefined();
}

/* An image that fails to load falls back to the children, the first letter of
 * its alternative text or a person icon. */
MATERIAL_CONTROL(mui_avatar) {
  zx_value src = u_get(props, "src"),
           failed = local_value(hooks, zxv_undefined(), zxv_null());
  zx_value node = material_node(props, zxv_string("div"), zxv_string("mui-avatar"));
  zx_value alt = u_get(props, "alt");
  if (zxv_truth(src) && !zxv_equal(u_at(failed, 0), src)) {
    zx_value image = u_node("img", "mui-avatar-img", zxv_undefined());
    u_attr(image, "src", src);
    u_attr(image, "alt", alt);
    zx_value state = zxv_object();
    u_set(state, "src", src);
    u_set(state, "set", u_at(failed, 1));
    u_attr(image, "onError", zxv_bind(image_failed, state));
    u_set(node, "children", u_children(image));
  } else if (!u_length(u_get(node, "children"))) {
    u_set(node, "children",
          zxv_truth(src) && zxv_truth(alt)
              ? u_children(zxv_method2(alt, "slice", zxv_number(0), zxv_number(1)))
              : u_children(path_icon(
                    "M12 12c2.21 0 4-1.79 4-4s-1.79-4-4-4-4 1.79-4 4 1.79 4 4 "
                    "4zm0 2c-2.67 0-8 1.34-8 4v2h16v-2c0-2.66-5.33-4-8-4z")));
  }
  return node;
}

zx_value mui_list(zx_value props) {
  return material_node(props, zxv_string("ul"), zxv_string("mui-list"));
}

zx_value mui_list_item(zx_value props) {
  zx_value classes = zxv_string("mui-list-item");
  if (u_is(u_get(props, "alignItems"), "flex-start")) {
    classes = m_add(classes, " mui-align-start");
  }
  if (zxv_truth(u_get(props, "disableGutters"))) {
    classes = m_add(classes, " mui-no-gutters");
  }
  return material_node(props, zxv_string("li"), classes);
}

zx_value mat_popover_paper(zx_value props) {
  return surface(props, "mui-paper mui-popover-paper");
}
