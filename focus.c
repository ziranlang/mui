#include "material.h"

static void tabbable(zx_value node, zx_value list, zx_value prefix) {
  if (!u_is_object(node)) {
    return;
  }
  zx_value attrs = u_get(node, "props"), tag = u_get(node, "tag");
  if (!u_is_object(attrs) || zxv_truth(u_get(attrs, "hidden"))) {
    return;
  }
  zx_value tab = u_get(attrs, "tabIndex");
  int focusable = u_is(tag, "button") || u_is(tag, "input") || u_is(tag, "select") ||
                  u_is(tag, "textarea") ||
                  (u_is(tag, "a") && zxv_truth(u_get(attrs, "href")));
  if (!u_is_undefined(tab)) {
    focusable = zxv_as_number(tab) >= 0;
  }
  if (focusable && !zxv_truth(u_get(attrs, "disabled")) &&
      !u_is(u_get(attrs, "type"), "hidden")) {
    if (!zxv_truth(u_get(attrs, "id"))) {
      u_set(attrs, "id", m_join(m_add(prefix, "-tab-"), zxv_number(u_length(list))));
    }
    u_push(list, attrs);
  }
  zx_value children = u_get(node, "children");
  for (size_t i = 0; i < u_length(children); ++i) {
    tabbable(u_at(children, i), list, prefix);
  }
}

static zx_value cycle_focus(zx_value state, zx_value args) {
  zx_value event = u_at(args, 0), own = u_get(state, "own");
  if (u_is_function(own) && zxv_truth(zxv_call1(own, event))) {
    return zxv_boolean(1);
  }
  if (!u_is(u_get(event, "key"), "Tab")) {
    return zxv_boolean(0);
  }
  zx_value order = u_get(state, "order");
  int i = (int)u_num(state, "index"), count = (int)u_length(order);
  int backward = zxv_truth(u_get(event, "shiftKey"));
  if (count) {
    int next =
        i < 0 ? (backward ? count - 1 : 0) : (i + count + (backward ? -1 : 1)) % count;
    zxv_focus(u_get(u_at(order, next), "id"));
  }
  return zxv_boolean(1);
}

static void bind_tab(zx_value attrs, zx_value order, int index) {
  zx_value state = zxv_record("own", u_get(attrs, "onKeyDown"), "order", order, "index",
                              zxv_number(index));
  u_set(attrs, "onKeyDown", zxv_bind(cycle_focus, state));
}

zx_value mui_focus_trap(zx_value props, zx_value id) {
  zx_value child = u_at(material_children(props), 0),
           enabled = u_get(props, "isEnabled");
  if (!zxv_truth(u_get(props, "open")) ||
      (u_is_function(enabled) && !zxv_truth(zxv_call0(enabled)))) {
    return child;
  }
  zx_value attrs = u_get(child, "props"), order = zxv_array();
  if (!zxv_truth(u_get(attrs, "id"))) {
    u_set(attrs, "id", id);
  }
  if (u_is_undefined(u_get(attrs, "tabIndex"))) {
    u_number(attrs, "tabIndex", -1);
  }
  if (!zxv_truth(u_get(props, "disableAutoFocus"))) {
    u_set(attrs, "autoFocus", zxv_boolean(1));
  }
  if (!zxv_truth(u_get(props, "disableEnforceFocus"))) {
    tabbable(child, order, id);
    bind_tab(attrs, order, -1);
    for (size_t i = 0; i < u_length(order); ++i) {
      bind_tab(u_at(order, i), order, (int)i);
    }
  }
  return child;
}
