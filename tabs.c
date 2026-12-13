#include "mui.h"

enum { TABS_CHILDREN, TAB_SELECT, TAB_KEY, PANEL_VISIBLE };

// Resolve roving focus once from the same item snapshot used for rendering.
// An item provider may construct and translate the entire list on each read.
static zx_value tab_stop(zx_value model, zx_value items, zx_value selected) {
  if (!zxv_equal(u_get(model, "selection"), selected)) {
    u_set(model, "selection", selected);
    u_set(model, "focused", zxv_string(""));
  }
  zx_value focused = u_get(model, "focused"), stop = zxv_undefined();
  for (size_t i = 0; i < u_length(items); i++) {
    zx_value item = u_at(items, i);
    if (zxv_truth(u_get(item, "disabled"))) {
      continue;
    }
    zx_value id = u_get(item, "id");
    if (zxv_equal(id, focused)) {
      return id;
    }
    if (u_is_undefined(stop) || zxv_equal(id, selected)) {
      stop = id;
    }
  }
  return stop;
}

static int tab_move(zx_value model, zx_value id, zx_value event) {
  if (zxv_truth(u_get(event, "ctrlKey")) || zxv_truth(u_get(event, "altKey"))) {
    return 0;
  }
  zx_value props = u_get(model, "props"), key = u_get(event, "key");
  int vertical = u_is(u_get(props, "orientation"), "vertical");
  int before = u_is(key, vertical ? "ArrowUp" : "ArrowLeft");
  int after = u_is(key, vertical ? "ArrowDown" : "ArrowRight");
  int home = u_is(key, "Home"), end = u_is(key, "End");
  if (!before && !after && !home && !end) {
    return 0;
  }
  zx_value items = u_read(props, "items");
  long count = (long)u_length(items), current = -1;
  for (long i = 0; i < count; i++) {
    if (zxv_equal(u_get(u_at(items, i), "id"), id)) {
      current = i;
    }
  }
  if (home) {
    current = -1;
  }
  if (end) {
    current = count;
  }
  for (long n = 1; n <= count; n++) {
    long at = (current + (before || end ? -n : n) + count * 2) % count;
    zx_value item = u_at(items, at);
    if (!zxv_truth(u_get(item, "disabled"))) {
      zx_value next = u_get(item, "id");
      u_set(model, "focused", next);
      if (!u_is(u_get(props, "activation"), "manual")) {
        u_call(u_get(props, "onChange"), &next, 1);
      }
      zxv_focus(m_id(props, "-tab-", next));
      return 1;
    }
  }
  return 1;
}

static zx_value tab_binding(zx_value capture, zx_value arguments) {
  zx_value context = u_at(capture, 0);
  int op = u_int(capture, 1);
  if (op == PANEL_VISIBLE) {
    return zxv_boolean(zxv_equal(u_read(context, "selected"), u_get(context, "value")));
  }
  if (op == TABS_CHILDREN) {
    zx_value props = u_get(context, "props"), items = u_read(props, "items");
    zx_value selected = u_read(props, "value"),
             stop = tab_stop(context, items, selected);
    zx_value children = zxv_array();
    for (size_t i = 0; i < u_length(items); i++) {
      zx_value item = u_at(items, i), id = u_get(item, "id"), state = zxv_object();
      int disabled = zxv_truth(u_get(item, "disabled"));
      u_set(state, "model", context);
      u_set(state, "id", id);
      zx_value node = u_node("button", "mui-tab", u_get(item, "label"));
      u_attr(node, "id", m_id(props, "-tab-", id));
      u_attr(node, "type", zxv_string("button"));
      u_attr(node, "role", zxv_string("tab"));
      u_attr(node, "aria-controls", m_id(props, "-panel-", id));
      u_attr(node, "disabled", zxv_boolean(disabled));
      u_attr(node, "tabIndex", zxv_number(!disabled && zxv_equal(stop, id) ? 0 : -1));
      u_attr(node, "aria-selected", zxv_boolean(zxv_equal(selected, id)));
      u_attr(node, "onClick", u_bind(tab_binding, state, TAB_SELECT, 0));
      u_attr(node, "onKeyDown", u_bind(tab_binding, state, TAB_KEY, 0));
      u_push(children, node);
    }
    return children;
  }
  zx_value model = u_get(context, "model"), id = u_get(context, "id");
  zx_value props = u_get(model, "props");
  if (op == TAB_KEY) {
    return zxv_boolean(tab_move(model, id, u_at(arguments, 0)));
  }
  u_set(model, "focused", id);
  u_call(u_get(props, "onChange"), &id, 1);
  return zxv_undefined();
}

zx_value mui_tabs(zx_value props) {
  zx_value model = zxv_object();
  u_set(model, "props", props);
  u_set(model, "focused", zxv_string(""));
  int vertical = u_is(u_get(props, "orientation"), "vertical");
  zx_value node = u_node("div", vertical ? "mui-tabs mui-tabs-vertical" : "mui-tabs ",
                         u_bind(tab_binding, model, TABS_CHILDREN, 0));
  m_copy(node, props, "id");
  u_attr(node, "role", zxv_string("tablist"));
  u_attr(node, "aria-label", u_get(props, "label"));
  u_attr(node, "aria-orientation", zxv_string(vertical ? "vertical" : "horizontal"));
  return node;
}

zx_value mui_tab_panel(zx_value props) {
  zx_value prefix = u_get(props, "tabs"), value = u_get(props, "value");
  zx_value node = u_node("section", "mui-tab-panel", u_get(props, "children"));
  u_attr(node, "id", m_join(m_add(prefix, "-panel-"), value));
  u_attr(node, "role", zxv_string("tabpanel"));
  u_attr(node, "aria-labelledby", m_join(m_add(prefix, "-tab-"), value));
  u_attr(node, "tabIndex", zxv_number(0));
  u_attr(node, "when", u_bind(tab_binding, props, PANEL_VISIBLE, 0));
  return node;
}
