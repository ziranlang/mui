#include "native.h"

enum { TABS_CHILDREN, TAB_STOP, TAB_SELECTED, TAB_SELECT, TAB_KEY, PANEL_VISIBLE };

static ZxValue tab_stop(UiScope *s, ZxValue model) {
  ZxValue props = u_get(s, model, "props"), items = u_read(s, props, "items");
  ZxValue selected = u_read(s, props, "value");
  if (!m_equal(u_get(s, model, "selection"), selected)) {
    u_set(s, model, "selection", selected);
    u_set(s, model, "focused", u_text(s, ""));
  }
  for (int pass = 0; pass < 3; pass++) {
    for (size_t i = 0; i < u_length(items); i++) {
      ZxValue item = u_at(s, items, i), id = u_get(s, item, "id");
      if (!zx_truth(u_get(s, item, "disabled")) &&
          (pass == 2 ||
           m_equal(id, pass == 0 ? u_get(s, model, "focused") : selected))) {
        return id;
      }
    }
  }
  return u_text(s, "");
}

static int tab_move(UiScope *s, ZxValue model, ZxValue id, ZxValue event) {
  if (zx_truth(u_get(s, event, "ctrlKey")) || zx_truth(u_get(s, event, "altKey"))) {
    return 0;
  }
  ZxValue props = u_get(s, model, "props"), key = u_get(s, event, "key");
  int vertical = u_is(u_get(s, props, "orientation"), "vertical");
  int before = u_is(key, vertical ? "ArrowUp" : "ArrowLeft");
  int after = u_is(key, vertical ? "ArrowDown" : "ArrowRight");
  int home = u_is(key, "Home"), end = u_is(key, "End");
  if (!before && !after && !home && !end) {
    return 0;
  }
  ZxValue items = u_read(s, props, "items");
  long count = (long)u_length(items), current = -1;
  for (long i = 0; i < count; i++) {
    if (m_equal(u_get(s, u_at(s, items, i), "id"), id)) {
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
    ZxValue item = u_at(s, items, at);
    if (!zx_truth(u_get(s, item, "disabled"))) {
      ZxValue next = u_get(s, item, "id");
      u_set(s, model, "focused", next);
      if (!u_is(u_get(s, props, "activation"), "manual")) {
        u_call(s, u_get(s, props, "onChange"), &next, 1);
      }
      u_focus(s, m_id(s, props, "-tab-", next));
      return 1;
    }
  }
  return 1;
}

static UI_NATIVE(tab_binding) {
  UI_SCOPE;
  UI_CONTEXT;
  if (op == PANEL_VISIBLE) {
    UI_RETURN(zx_boolean(
        m_equal(u_read(s, context, "selected"), u_get(s, context, "value"))));
  }
  if (op == TABS_CHILDREN) {
    ZxValue props = u_get(s, context, "props"), items = u_read(s, props, "items");
    ZxValue children = u_array(s);
    for (size_t i = 0; i < u_length(items); i++) {
      ZxValue item = u_at(s, items, i), state = u_object(s);
      u_set(s, state, "model", context);
      u_set(s, state, "item", item);
      ZxValue node = u_node(s, "button", "mui-tab", u_get(s, item, "label"));
      u_attr(s, node, "id", m_id(s, props, "-tab-", u_get(s, item, "id")));
      u_attr(s, node, "type", u_text(s, "button"));
      u_attr(s, node, "role", u_text(s, "tab"));
      u_attr(s, node, "aria-controls", m_id(s, props, "-panel-", u_get(s, item, "id")));
      u_attr(s, node, "disabled", zx_boolean(zx_truth(u_get(s, item, "disabled"))));
      const char *keys[] = {"tabIndex", "aria-selected", "onClick", "onKeyDown"};
      for (int j = 0; j < 4; j++) {
        u_attr(s, node, keys[j], u_bind(s, tab_binding, state, TAB_STOP + j, 0));
      }
      u_push(s, children, node);
    }
    UI_RETURN(children);
  }
  ZxValue model = u_get(s, context, "model"), item = u_get(s, context, "item");
  ZxValue props = u_get(s, model, "props"), id = u_get(s, item, "id");
  if (op == TAB_STOP) {
    UI_RETURN(zx_number(
        !zx_truth(u_get(s, item, "disabled")) && m_equal(tab_stop(s, model), id) ? 0
                                                                                 : -1));
  }
  if (op == TAB_SELECTED) {
    UI_RETURN(zx_boolean(m_equal(u_read(s, props, "value"), id)));
  }
  if (op == TAB_KEY) {
    UI_RETURN(zx_boolean(tab_move(s, model, id, args[0])));
  }
  u_set(s, model, "focused", id);
  u_call(s, u_get(s, props, "onChange"), &id, 1);
  UI_RETURN(zx_void());
}

static UI_NATIVE(tabs) {
  UI_SCOPE;
  ZxValue props = args[0], model = u_object(s);
  u_set(s, model, "props", props);
  u_set(s, model, "focused", u_text(s, ""));
  u_set(s, model, "selection", u_read(s, props, "value"));
  int vertical = u_is(u_get(s, props, "orientation"), "vertical");
  ZxValue node = u_node(s, "div", vertical ? "mui-tabs mui-tabs-vertical" : "mui-tabs ",
                        u_bind(s, tab_binding, model, TABS_CHILDREN, 0));
  m_copy(s, node, props, "id");
  u_attr(s, node, "role", u_text(s, "tablist"));
  u_attr(s, node, "aria-label", u_get(s, props, "label"));
  u_attr(s, node, "aria-orientation", u_text(s, vertical ? "vertical" : "horizontal"));
  UI_RETURN(node);
}

static UI_NATIVE(tab_panel) {
  UI_SCOPE;
  ZxValue props = args[0], prefix = u_get(s, props, "tabs"),
          value = u_get(s, props, "value");
  ZxValue node = u_node(s, "section", "mui-tab-panel", u_get(s, props, "children"));
  u_attr(s, node, "id", m_join(s, m_add(s, prefix, "-panel-"), value));
  u_attr(s, node, "role", u_text(s, "tabpanel"));
  u_attr(s, node, "aria-labelledby", m_join(s, m_add(s, prefix, "-tab-"), value));
  u_attr(s, node, "tabIndex", zx_number(0));
  u_attr(s, node, "when", u_bind(s, tab_binding, props, PANEL_VISIBLE, 0));
  UI_RETURN(node);
}

void mui_tabs_register(ZxRuntime *r) {
  zx_register_native(r, "mui.Tabs", tabs);
  zx_register_native(r, "mui.TabPanel", tab_panel);
}
