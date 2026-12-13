#include "material.h"

enum { NAV_TABS, NAV_BOTTOM, NAV_TOGGLES };

static zx_value select_item(zx_value context, zx_value args) {
  zx_value props = u_get(context, "group"), item = u_get(context, "value");
  zx_value click = u_get(context, "onClick"), event = u_at(args, 0);
  if (u_is_function(click)) {
    zxv_call1(click, event);
  }
  zx_value change = u_get(props, "onChange");
  if (!u_is_function(change)) {
    return zxv_undefined();
  }
  int mode = (int)u_num(context, "mode");
  zx_value value = u_get(props, "value");
  if (mode == NAV_TABS && zxv_equal(value, item)) {
    return zxv_undefined();
  }
  if (mode == NAV_TOGGLES) {
    if (zxv_truth(u_get(props, "exclusive"))) {
      if (zxv_equal(value, item)) {
        item = zxv_null();
      }
    } else {
      zx_value updated = zxv_array();
      int found = 0;
      for (size_t i = 0; i < u_length(value); i++) {
        if (zxv_equal(u_at(value, i), item)) {
          found = 1;
        } else {
          u_push(updated, u_at(value, i));
        }
      }
      if (!found) {
        u_push(updated, item);
      }
      item = updated;
    }
  }
  return zxv_call2(change, event, item);
}

/* JSX expressions are lazy and maps return nested arrays. Bind exactly the
 * elements we render, once their values and order are known for this frame. */
static void append_actions(zx_value output, zx_value children, zx_value props,
                           zx_value value, int mode) {
  for (size_t i = 0; i < u_length(children); i++) {
    zx_value child = u_eval(u_at(children, i));
    if (zxv_is_array(child)) {
      append_actions(output, child, props, value, mode);
      continue;
    }
    if (!u_is_object(child)) {
      u_push(output, child);
      continue;
    }
    zx_value item = m_optional(child, "itemValue", zxv_number(u_length(output)));
    int selected = zxv_equal(item, value);
    if (zxv_is_array(value)) {
      for (size_t j = 0; j < u_length(value); j++) {
        if (zxv_equal(item, u_at(value, j))) {
          selected = 1;
        }
      }
    }
    if (mode == NAV_TABS) {
      u_attr(child, "aria-selected", flag_text(selected));
      u_attr(child, "tabIndex", zxv_number(selected ? 0 : -1));
    } else if (mode == NAV_TOGGLES) {
      u_attr(child, "aria-pressed", flag_text(selected));
    } else {
      u_attr(child, "aria-current", selected ? zxv_string("page") : zxv_undefined());
    }
    zx_value context = zxv_object();
    u_set(context, "group", props);
    // A static child may be rendered again with the same group. Never wrap
    // the previously installed group handler as the original click callback.
    if (u_is_undefined(u_get(child, "itemClick"))) {
      u_set(child, "itemClick",
            m_optional(u_get(child, "props"), "onClick", zxv_null()));
    }
    u_set(context, "onClick", u_get(child, "itemClick"));
    u_set(context, "value", item);
    u_number(context, "mode", mode);
    u_attr(child, "onClick", zxv_bind(select_item, context));
    u_push(output, child);
  }
}

static zx_value render_actions(zx_value context, zx_value args) {
  (void)args;
  zx_value props = u_get(context, "group"), output = zxv_array();
  append_actions(output, u_get(context, "children"), props, u_get(props, "value"),
                 (int)u_num(context, "mode"));
  return output;
}

static zx_value group(zx_value props, const char *classes, int mode) {
  zx_value node = part(props, "div", classes), children = u_get(node, "children");
  if (mode == NAV_TABS) {
    u_attr(node, "role", zxv_string("tablist"));
  }
  if (mode == NAV_TOGGLES) {
    u_attr(node, "role", zxv_string("group"));
  }
  zx_value context = zxv_object();
  u_set(context, "group", props);
  u_set(context, "children", children);
  u_number(context, "mode", mode);
  u_set(node, "children", u_children(zxv_bind(render_actions, context)));
  return node;
}

static zx_value labelled_action(zx_value props, const char *classes) {
  zx_value node = action(props, zxv_string(classes));
  u_set(node, "itemValue", u_get(props, "value"));
  zx_value children = u_children(u_get(props, "icon"));
  u_push(children, u_get(props, "label"));
  u_set(node, "children", children);
  return node;
}

zx_value mat_tab(zx_value props) {
  zx_value node = labelled_action(props, "mui-nav-tab");
  u_attr(node, "role", zxv_string("tab"));
  return node;
}

zx_value mat_tabs(zx_value props) {
  return group(props, "mui-nav-tabs", NAV_TABS);
}

zx_value mat_toggle_button(zx_value props) {
  zx_value node = action(props, zxv_string("mui-toggle-button"));
  u_set(node, "itemValue", u_get(props, "value"));
  u_attr(node, "aria-pressed", flag_text(zxv_truth(u_get(props, "selected"))));
  return node;
}

zx_value mat_toggle_button_group(zx_value props) {
  return group(props, "mui-button-group", NAV_TOGGLES);
}

zx_value mat_bottom_navigation(zx_value props) {
  return group(props, "mui-bottom-nav", NAV_BOTTOM);
}

zx_value mat_bottom_navigation_action(zx_value props) {
  return labelled_action(props, "mui-bottom-action");
}

zx_value mat_pagination_item(zx_value props) {
  zx_value node = action(props, zxv_string("mui-page-number"));
  u_set(node, "children", u_children(u_get(props, "page")));
  if (zxv_truth(u_get(props, "selected"))) {
    u_attr(node, "aria-current", zxv_string("page"));
  }
  return node;
}
