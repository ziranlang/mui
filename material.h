#ifndef ZIRAN_MUI_MATERIAL_H
#define ZIRAN_MUI_MATERIAL_H

#include "mui.h"

zx_value mui_declarations(zx_value style);

zx_value material_node(zx_value props, zx_value tag, zx_value classes);
zx_value material_content(zx_value props, zx_value tag, zx_value classes,
                          zx_value children);

static inline zx_value material_children(zx_value props) {
  zx_value content = u_get(props, "children");
  return zxv_is_array(content) ? content : u_children(content);
}

static inline zx_value token_class(zx_value value) {
  return m_join(zxv_string("mui-"), value);
}

/* Keep literal tag and class names visible to the ZX compiler. */
#define part(props, tag, classes)                                                      \
  material_node((props), zxv_string(tag), zxv_string(classes))

static inline void add_part(zx_value parent, const char *tag, const char *classes,
                            zx_value child) {
  if (!u_is_null(child) && !u_is_undefined(child)) {
    u_push(u_get(parent, "children"), u_node(tag, classes, child));
  }
}

static inline zx_value flag_text(int flag) {
  return zxv_string(flag ? "true" : "false");
}

/* A decorative 24 by 24 Material icon drawn from one path. */
static inline zx_value path_icon(const char *d) {
  zx_value path = u_node("path", "", zxv_undefined());
  u_attr(path, "d", zxv_string(d));
  zx_value icon = u_node("svg", "mui-svg-icon", path);
  u_attr(icon, "aria-hidden", zxv_string("true"));
  u_attr(icon, "focusable", zxv_string("false"));
  u_attr(icon, "viewBox", zxv_string("0 0 24 24"));
  return icon;
}

/* A focusable element with the button role activates on Enter and Space, after
 * the caller's own key handler. */
static inline zx_value activate_key(zx_value props, zx_value args) {
  zx_value event = u_at(args, 0), own = u_get(props, "onKeyDown");
  if (u_is_function(own) && zxv_truth(zxv_call1(own, event))) {
    return zxv_boolean(1);
  }
  zx_value key = u_get(event, "key"), click = u_get(props, "onClick");
  if (!(u_is(key, "Enter") || u_is(key, " ")) || !u_is_function(click)) {
    return zxv_boolean(0);
  }
  zxv_call1(click, event);
  return zxv_boolean(1);
}

static inline zx_value action(zx_value props, zx_value classes) {
  zx_value href = u_get(props, "href");
  int disabled = zxv_truth(u_get(props, "disabled"));
  zx_value node =
      material_node(props, zxv_string(u_is_undefined(href) ? "button" : "a"), classes);
  m_copy(node, props, "title");
  if (u_is(u_get(node, "tag"), "button")) {
    u_attr(node, "type", m_optional(props, "type", zxv_string("button")));
    u_attr(node, "disabled", zxv_boolean(disabled));
    if (disabled) {
      u_attr(node, "tabIndex", zxv_number(-1));
    }
  } else if (disabled) {
    u_attr(node, "aria-disabled", zxv_string("true"));
    u_attr(node, "tabIndex", zxv_number(-1));
    u_attr(node, "onClick", zxv_undefined());
  } else if (!u_is_undefined(href)) {
    u_attr(node, "href", href);
  } else {
    u_attr(node, "role", m_optional(props, "role", zxv_string("button")));
    u_attr(node, "tabIndex", m_optional(props, "tabIndex", zxv_number(0)));
    u_attr(node, "onKeyDown", zxv_bind(activate_key, props));
  }
  return node;
}

/* Each used control needs one stable component identity, shared by its
 * instances. Deferring the binding keeps unused controls out of the image. */
#define MATERIAL_CONTROL(name)                                                         \
  static zx_value name##_component;                                                    \
  static zx_value name##_render(zx_value props, zx_value hooks);                       \
  static zx_value name##_draw(zx_value hooks, zx_value args) {                         \
    return name##_render(u_at(args, 0), hooks);                                        \
  }                                                                                    \
  zx_value name(zx_value props) {                                                      \
    if (!zxv_truth(name##_component)) {                                                \
      zx_value hooks = zxv_record("state", zxv_import("ziran/react", "useState"), "id",   \
                                  zxv_import("ziran/react", "useId"));                    \
      name##_component = zxv_call1(zxv_import("ziran/react", "component"),                \
                                   zxv_bind(name##_draw, hooks));                      \
    }                                                                                  \
    return zxv_call1(name##_component, props);                                         \
  }                                                                                    \
  static zx_value name##_render(zx_value props, zx_value hooks)

/* A controlled value is owned by the caller. In uncontrolled mode the
 * same pair carries the local value and its persistent state dispatcher. */
static inline zx_value local_value(zx_value hooks, zx_value controlled,
                                   zx_value initial) {
  zx_value state = zxv_call1(u_get(hooks, "state"), initial);
  if (u_is_undefined(controlled)) {
    return state;
  }
  return u_children(controlled);
}

static inline void change_value(zx_value state, zx_value value) {
  if (u_is_function(u_at(state, 1))) {
    zxv_call1(u_at(state, 1), value);
  }
}

#endif
