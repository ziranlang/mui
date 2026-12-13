#ifndef ZIRAN_MUI_MATERIAL_H
#define ZIRAN_MUI_MATERIAL_H

#include "mui.h"

zx_value mui_declarations(zx_value style);

/* The public component names share a single conversion from TSX props to
 * semantic ZX nodes. Leave event handlers and lazy children intact. */
static inline zx_value material_node(zx_value props, zx_value tag, zx_value classes) {
  tag = m_optional(props, "component", tag);
  zx_value extra = u_get(props, "className");
  if (zxv_truth(extra)) {
    classes = zxv_truth(classes) ? m_join(m_add(classes, " "), extra) : extra;
  }
  zx_value content = u_get(props, "children");
  zx_value node = u_element(tag, zxv_object(),
                            zxv_is_array(content) ? content : u_children(content));
  u_attr(node, "className", classes);
  /* Keep literal attribute names visible to the ZX compiler. Materializing a
   * C pointer array here used to decode every key on every component render,
   * and populated the DOM patch with mostly absent attributes. */
  zx_value attrs = u_get(node, "props");
#define COPY_ATTR(key)                                                                 \
  do {                                                                                 \
    zx_value value = u_get(props, key);                                                \
    if (!zxv_equal(value, zxv_undefined())) {                                          \
      u_set(attrs, key, value);                                                        \
    }                                                                                  \
  } while (0)
  COPY_ATTR("id");
  COPY_ATTR("key");
  COPY_ATTR("role");
  COPY_ATTR("aria-label");
  COPY_ATTR("aria-labelledby");
  COPY_ATTR("aria-describedby");
  COPY_ATTR("aria-controls");
  COPY_ATTR("aria-expanded");
  COPY_ATTR("aria-pressed");
  COPY_ATTR("aria-current");
  COPY_ATTR("onKeyDown");
  COPY_ATTR("onPointerDown");
  COPY_ATTR("onPointerMove");
  COPY_ATTR("onPointerUp");
  COPY_ATTR("onPointerCancel");
  COPY_ATTR("onClick");
  COPY_ATTR("tabIndex");
  COPY_ATTR("style");
#undef COPY_ATTR
  return node;
}

static inline zx_value token_class(zx_value value) {
  return m_join(zxv_string("mui-"), value);
}

static inline zx_value part(zx_value props, const char *tag, const char *classes) {
  return material_node(props, zxv_string(tag), zxv_string(classes));
}

static inline void add_part(zx_value parent, const char *tag, const char *classes,
                            zx_value child) {
  if (!u_is_null(child) && !u_is_undefined(child)) {
    u_push(u_get(parent, "children"), u_node(tag, classes, child));
  }
}

static inline zx_value flag_text(int flag) {
  return zxv_string(flag ? "true" : "false");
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
  } else if (disabled) {
    u_attr(node, "aria-disabled", zxv_string("true"));
    u_attr(node, "tabIndex", zxv_number(-1));
    u_attr(node, "onClick", zxv_undefined());
  } else if (!u_is_undefined(href)) {
    u_attr(node, "href", href);
  } else {
    u_attr(node, "role", m_optional(props, "role", zxv_string("button")));
    u_attr(node, "tabIndex", m_optional(props, "tabIndex", zxv_number(0)));
  }
  return node;
}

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
