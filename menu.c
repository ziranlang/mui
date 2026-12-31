#include "mui.h"
#include "../text/ziran_text.h"

enum {
  MENU_TRIGGER,
  MENU_CLICK,
  MENU_KEY,
  MENU_CLOSE,
  MENU_STYLE,
  MENU_LIST_KEY,
  MENU_ITEMS,
  MENU_CHOOSE,
  MENU_ITEM_KEY,
  MENU_ITEM_DISABLED,
  MENU_ITEM_CHECKED,
  MENU_ENTER,
  MENU_LEAVE,
  MENU_FOCUS
};

static void hint(zx_value model, zx_value text) {
  zx_value callback = u_get(u_get(model, "props"), "onHint");
  if (u_is_function(callback)) {
    zxv_call1(callback, text);
  }
}

static zx_value level_items(zx_value model) {
  return zxv_truth(u_get(model, "parent")) ? u_get(model, "items")
                                           : u_read(u_get(model, "props"), "items");
}

static void close_menu(zx_value model) {
  zx_value props = u_get(model, "props"), open = zxv_boolean(0);
  while (zxv_truth(u_get(model, "parent"))) {
    model = u_get(model, "parent");
  }
  u_set(model, "child", zxv_undefined());
  hint(model, zxv_string(""));
  u_call(u_get(props, "onOpenChange"), &open, 1);
  u_set(model, "prefix", zxv_string(""));
}

static zx_value menu_item_id(zx_value props, zx_value item) {
  return m_id(props, "-item-", u_get(item, "id"));
}

static int separator(zx_value item) {
  return u_is(u_get(item, "kind"), "separator");
}

static void focus_item(zx_value model, zx_value item) {
  u_set(model, "child", zxv_undefined());
  hint(model, m_optional(item, "hint", zxv_string("")));
  zxv_focus(menu_item_id(u_get(model, "props"), item));
}

static void focus_edge(zx_value model, int last) {
  zx_value items = level_items(model);
  u_set(model, "prefix", zxv_string(""));
  for (size_t n = 0; n < u_length(items); n++) {
    zx_value item = u_at(items, last ? u_length(items) - 1 - n : n);
    if (!separator(item)) {
      focus_item(model, item);
      return;
    }
  }
  zxv_focus(m_add(u_get(model, "id"), "-list"));
}

static void show_menu(zx_value model, int last) {
  zx_value props = u_get(model, "props");
  if (!zxv_truth(u_read(props, "disabled"))) {
    u_set(model, "child", zxv_undefined());
    zxv_call1(u_get(props, "onOpenChange"), zxv_boolean(1));
    focus_edge(model, last);
  }
}

static int has_submenu(zx_value item) {
  zx_value rows = u_get(item, "submenu");
  return u_is_function(rows) || u_length(rows) > 0;
}

static int expanded(zx_value model, zx_value item) {
  zx_value child = u_get(model, "child");
  return zxv_truth(child) && zxv_equal(u_get(child, "owner"), u_get(item, "id"));
}

static void open_child(zx_value model, zx_value item, int focus) {
  zx_value child = u_get(model, "child");
  if (!expanded(model, item)) {
    child = zxv_object();
    zx_value props = u_get(model, "props"), anchor = menu_item_id(props, item);
    u_set(child, "props", props);
    u_set(child, "render", u_get(model, "render"));
    u_set(child, "parent", model);
    u_set(child, "owner", u_get(item, "id"));
    u_set(child, "anchor", anchor);
    u_set(child, "parentHint", m_optional(item, "hint", zxv_string("")));
    u_set(child, "id", m_add(anchor, "-submenu"));
    u_set(child, "items", u_read(item, "submenu"));
    u_set(child, "prefix", zxv_string(""));
    u_set(model, "child", child);
  }
  if (focus) {
    focus_edge(child, 0);
  }
}

static void back_to_parent(zx_value model) {
  u_set(u_get(model, "parent"), "child", zxv_undefined());
  hint(model, u_get(model, "parentHint"));
  zxv_focus(u_get(model, "anchor"));
}

static void choose_menu(zx_value model, zx_value item) {
  zx_value props = u_get(model, "props");
  if (zxv_truth(u_read(props, "disabled")) || zxv_truth(u_get(item, "disabled")) ||
      separator(item)) {
    return;
  }
  if (has_submenu(item)) {
    open_child(model, item, 1);
    return;
  }
  zx_value id = u_get(item, "id");
  u_call(u_get(props, "onSelect"), &id, 1);
  close_menu(model);
}

static int starts_with_folded(zx_value label, zx_value search) {
  if (!zxv_is_string(label) || !zxv_is_string(search)) {
    mui_error("text.equalIgnoringCase requires a string");
  }
  size_t length = u_length(search);
  if (u_length(label) < length) {
    return 0;
  }
  for (size_t i = 0; i < length; i++) {
    if (zx_text_fold_ascii(u_code(label, i)) != zx_text_fold_ascii(u_code(search, i))) {
      return 0;
    }
  }
  return 1;
}

/* The access key's place in the label, first in the case that the item gives. */
static long access_place(zx_value item) {
  zx_value key = u_get(item, "accessKey"), label = u_get(item, "label");
  if (!zxv_is_string(key) || u_length(key) != 1 || !zxv_is_string(label)) {
    return -1;
  }
  long folded = -1;
  for (size_t i = 0; i < u_length(label); i++) {
    if (u_code(label, i) == u_code(key, 0)) {
      return (long)i;
    }
    if (folded < 0 &&
        zx_text_fold_ascii(u_code(label, i)) == zx_text_fold_ascii(u_code(key, 0))) {
      folded = (long)i;
    }
  }
  return folded;
}

static zx_value menu_label(zx_value item) {
  zx_value label = u_get(item, "label");
  long place = access_place(item);
  if (place < 0) {
    return u_node("span", "", label);
  }
  zx_value parts = zxv_array();
  u_push(parts, zxv_units(label, 0, place));
  u_push(parts, u_node("span", "mui-access-key", zxv_units(label, place, 1)));
  u_push(parts, zxv_units_after(label, place + 1));
  return u_node("span", "", parts);
}

/* Like GTK, activate a unique enabled target and cycle focus on ambiguity.
 * Compare IDs because callers can rebuild the items for every key event. */
static int menu_access(zx_value model, zx_value items, zx_value id, zx_value event) {
  zx_value key = u_get(event, "key");
  if (u_length(key) != 1 || zxv_truth(u_get(event, "ctrlKey"))) {
    return 0;
  }
  size_t count = u_length(items), first = count, next = count, matches = 0;
  int after = 0, handled = 0;
  for (size_t i = 0; i < count; i++) {
    zx_value item = u_at(items, i);
    if (access_place(item) < 0 ||
        zx_text_fold_ascii(u_code(key, 0)) !=
            zx_text_fold_ascii(u_code(u_get(item, "accessKey"), 0))) {
      continue;
    }
    handled = 1;
    if (zxv_truth(u_get(item, "disabled"))) {
      continue;
    }
    if (matches++ == 0) {
      first = i;
    }
    if (after && next == count) {
      next = i;
    }
    if (zxv_equal(u_get(item, "id"), id)) {
      after = 1;
    }
  }
  if (matches == 1) {
    choose_menu(model, u_at(items, first));
  } else if (matches > 1) {
    u_set(model, "prefix", zxv_string(""));
    focus_item(model, u_at(items, next == count ? first : next));
  }
  return handled;
}

static int menu_move(zx_value model, zx_value id, zx_value event) {
  zx_value items = level_items(model);
  if (menu_access(model, items, id, event)) {
    return 1;
  }
  if (zxv_truth(u_get(event, "ctrlKey")) || zxv_truth(u_get(event, "altKey"))) {
    return 0;
  }
  zx_value key = u_get(event, "key");
  long count = (long)u_length(items), current = -1;
  if (u_is(key, "Tab")) {
    close_menu(model);
    return 0;
  }
  for (long i = 0; i < count; i++) {
    if (zxv_equal(u_get(u_at(items, i), "id"), id)) {
      current = i;
    }
  }
  if ((u_is(key, "ArrowLeft") || u_is(key, "Escape")) &&
      zxv_truth(u_get(model, "parent"))) {
    back_to_parent(model);
    return 1;
  }
  if (u_is(key, "ArrowRight") && current >= 0 && has_submenu(u_at(items, current))) {
    choose_menu(model, u_at(items, current));
    return 1;
  }
  int before = u_is(key, "ArrowUp"), after = u_is(key, "ArrowDown");
  int home = u_is(key, "Home"), end = u_is(key, "End");
  if (before || after || home || end) {
    u_set(model, "prefix", zxv_string(""));
    if (home) {
      current = -1;
    }
    if (end) {
      current = count;
    }
    for (long n = 1; n <= count; n++) {
      zx_value item =
          u_at(items, (current + (before || end ? -n : n) + count * 2) % count);
      if (!separator(item)) {
        focus_item(model, item);
        return 1;
      }
    }
    return 1;
  }
  if (u_is(key, "Enter") || u_is(key, " ")) {
    if (current >= 0) {
      choose_menu(model, u_at(items, current));
    }
    return 1;
  }
  if (u_length(key) != 1) {
    return 0;
  }
  double now = zxv_now(), gap = now - u_num(model, "lastTyped");
  zx_value search = gap >= 0 && gap < 500 ? m_join(u_get(model, "prefix"), key) : key;
  int repeated = 1;
  for (size_t i = 0; i < u_length(search); i++) {
    if (zx_text_fold_ascii(u_code(search, i)) != zx_text_fold_ascii(u_code(key, 0))) {
      repeated = 0;
    }
  }
  if (repeated) {
    search = key;
  }
  long start = u_length(search) > 1 ? 0 : 1;
  for (int attempt = 0; attempt < 2; attempt++) {
    for (long n = start; n < count + start; n++) {
      zx_value item = u_at(items, (current + n + count) % count);
      zx_value label = u_get(item, "label");
      if (!separator(item) && starts_with_folded(label, search)) {
        u_set(model, "prefix", search);
        u_number(model, "lastTyped", now);
        focus_item(model, item);
        return 1;
      }
    }
    search = key;
  }
  u_set(model, "prefix", key);
  u_number(model, "lastTyped", now);
  return 1;
}

static zx_value menu_binding(zx_value capture, zx_value arguments);

static zx_value menu_popup(zx_value model, zx_value anchor);

static int marked(zx_value item) {
  zx_value kind = u_get(item, "kind");
  return u_is(kind, "checkbox") || u_is(kind, "radio");
}

static zx_value row_content(zx_value item, int gutter) {
  zx_value parts = zxv_array();
  if (gutter) {
    int checked = zxv_truth(u_get(item, "checked"));
    const char *glyph = u_is(u_get(item, "kind"), "radio") ? (checked ? "●" : "○")
                        : marked(item)                     ? (checked ? "☑" : "☐")
                                                           : "";
    zx_value mark = u_node("span", "mui-menu-mark", zxv_string(glyph));
    u_attr(mark, "aria-hidden", zxv_boolean(1));
    u_push(parts, mark);
  }
  zx_value label = menu_label(item);
  u_attr(label, "className", zxv_string("mui-menu-label"));
  u_push(parts, label);
  zx_value accelerator = u_get(item, "accelerator");
  if (zxv_truth(accelerator)) {
    u_push(parts, u_node("span", "mui-menu-accelerator", accelerator));
  }
  if (has_submenu(item)) {
    zx_value arrow = u_node("span", "mui-menu-arrow", zxv_string("▸"));
    u_attr(arrow, "aria-hidden", zxv_boolean(1));
    u_push(parts, arrow);
  }
  return parts;
}

static zx_value menu_items(zx_value model) {
  zx_value props = u_get(model, "props"), children = zxv_array();
  if (!zxv_truth(u_read(props, "open"))) {
    u_set(model, "child", zxv_undefined());
    return children;
  }
  zx_value items = level_items(model);
  int gutter = 0, track = u_is_function(u_get(props, "onHint"));
  for (size_t i = 0; i < u_length(items); i++) {
    zx_value item = u_at(items, i);
    gutter = gutter || marked(item);
    track = track || has_submenu(item);
  }
  for (size_t i = 0; i < u_length(items); i++) {
    zx_value item = u_at(items, i), state = zxv_object(), pair = zxv_array();
    u_set(state, "model", model);
    u_set(state, "item", item);
    int is_separator = separator(item);
    zx_value divider = u_node("div", "mui-divider", zxv_undefined());
    u_attr(divider, "when", zxv_boolean(is_separator));
    u_attr(divider, "role", zxv_string("separator"));
    u_push(pair, divider);
    zx_value button = u_node("button", "mui-menu-item", row_content(item, gutter));
    u_attr(button, "when", zxv_boolean(!is_separator));
    u_attr(button, "id", menu_item_id(props, item));
    u_attr(button, "type", zxv_string("button"));
    u_attr(button, "lang", u_get(item, "lang"));
    u_attr(button, "dir", u_get(item, "dir"));
    zx_value kind = u_get(item, "kind");
    u_attr(button, "role",
           zxv_string(u_is(kind, "checkbox") ? "menuitemcheckbox"
                      : u_is(kind, "radio")  ? "menuitemradio"
                                             : "menuitem"));
    u_attr(button, "tabIndex", zxv_number(-1));
    const char *keys[] = {"onClick", "onKeyDown", "aria-disabled", "aria-checked"};
    for (int j = 0; j < 4; j++) {
      u_attr(button, keys[j], u_bind(menu_binding, state, MENU_CHOOSE + j, 0));
    }
    if (!is_separator && track) {
      u_attr(button, "onPointerEnter", u_bind(menu_binding, state, MENU_ENTER, 0));
      if (u_is_function(u_get(props, "onHint"))) {
        u_attr(button, "onPointerLeave", u_bind(menu_binding, state, MENU_LEAVE, 0));
        u_attr(button, "onFocus", u_bind(menu_binding, state, MENU_FOCUS, 0));
      }
    }
    u_push(pair, button);
    if (has_submenu(item)) {
      int active = expanded(model, item) && !zxv_truth(u_get(item, "disabled"));
      u_attr(button, "aria-haspopup", zxv_string("menu"));
      u_attr(button, "aria-expanded", zxv_boolean(active));
      if (active) {
        zx_value child = u_get(model, "child");
        /* A loader owns one snapshot per expansion. Static arrays can still
           update their checks and labels while the popup stays open. */
        if (!u_is_function(u_get(item, "submenu"))) {
          u_set(child, "items", u_get(item, "submenu"));
        }
        u_attr(button, "aria-controls", m_add(u_get(child, "id"), "-list"));
        u_push(pair, menu_popup(child, menu_item_id(props, item)));
      }
    }
    u_push(children, u_node("div", "", pair));
  }
  return children;
}

static zx_value menu_binding(zx_value capture, zx_value arguments) {
  zx_value context = u_at(capture, 0);
  int op = u_int(capture, 1);
  if (op >= MENU_CHOOSE) {
    zx_value model = u_get(context, "model"), item = u_get(context, "item");
    zx_value props = u_get(model, "props");
    if (op >= MENU_ENTER) {
      if (op == MENU_ENTER) {
        if (has_submenu(item) && !zxv_truth(u_get(item, "disabled")) &&
            !zxv_truth(u_read(props, "disabled"))) {
          open_child(model, item, 0);
        } else {
          u_set(model, "child", zxv_undefined());
        }
      }
      hint(model, op == MENU_LEAVE ? zxv_string("")
                                   : m_optional(item, "hint", zxv_string("")));
      return zxv_undefined();
    }
    if (op == MENU_CHOOSE) {
      choose_menu(model, item);
      return zxv_undefined();
    }
    if (op == MENU_ITEM_KEY) {
      return zxv_boolean(menu_move(model, u_get(item, "id"), u_at(arguments, 0)));
    }
    if (op == MENU_ITEM_DISABLED) {
      return zxv_boolean(zxv_truth(u_get(item, "disabled")) ||
                         zxv_truth(u_read(props, "disabled")));
    }
    return marked(item) ? zxv_boolean(zxv_truth(u_get(item, "checked")))
                        : zxv_undefined();
  }
  zx_value props = u_get(context, "props");
  if (op == MENU_TRIGGER) {
    zx_value trigger = u_get(props, "trigger");
    return zxv_truth(trigger) ? zxv_call0(trigger) : u_read(props, "label");
  }
  if (op == MENU_ITEMS) {
    return menu_items(context);
  }
  if (op == MENU_STYLE) {
    zx_value height = u_get(props, "maxHeight");
    return u_is_undefined(height)
               ? zxv_string("")
               : m_add(m_join(zxv_string("max-height:"), u_eval(height)),
                       "px;overflow-y:auto");
  }
  if (op == MENU_KEY) {
    zx_value key = u_get(u_at(arguments, 0), "key");
    if (!u_is(key, "ArrowDown") && !u_is(key, "ArrowUp")) {
      return zxv_boolean(0);
    }
    show_menu(context, u_is(key, "ArrowUp"));
    return zxv_boolean(1);
  }
  if (op == MENU_LIST_KEY) {
    zx_value items = level_items(context);
    for (size_t i = 0; i < u_length(items); i++) {
      if (!separator(u_at(items, i))) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(menu_move(context, zxv_string(""), u_at(arguments, 0)));
  }
  if (op == MENU_CLOSE && zxv_truth(u_get(context, "parent"))) {
    back_to_parent(context);
  } else if (op == MENU_CLICK && !zxv_truth(u_read(props, "open"))) {
    show_menu(context, 0);
  } else {
    close_menu(context);
  }
  return zxv_undefined();
}

static zx_value menu_popup(zx_value model, zx_value trigger_id) {
  zx_value props = u_get(model, "props"), id = u_get(model, "id");
  zx_value list = u_node("div", "", u_bind(menu_binding, model, MENU_ITEMS, 0));
  u_attr(list, "id", m_add(id, "-list"));
  u_attr(list, "role", zxv_string("menu"));
  u_attr(list, "aria-labelledby", trigger_id);
  u_attr(list, "tabIndex", zxv_number(-1));
  u_attr(list, "style", u_bind(menu_binding, model, MENU_STYLE, 0));
  u_attr(list, "onKeyDown", u_bind(menu_binding, model, MENU_LIST_KEY, 0));
  zx_value popover = zxv_object();
  u_set(popover, "id", id);
  u_set(popover, "anchor", trigger_id);
  u_set(popover, "open", u_get(props, "open"));
  u_set(popover, "onClose", u_bind(menu_binding, model, MENU_CLOSE, 0));
  u_set(popover, "width", u_get(props, "width"));
  u_set(popover, "placement", u_get(props, "placement"));
  u_set(popover, "className", zxv_string("mui-menu"));
  u_set(popover, "children", list);
  if (zxv_truth(u_get(model, "parent"))) {
    zx_value box = zxv_bounds(trigger_id), view = zxv_viewport();
    if (zxv_truth(box)) {
      double width = u_min(240, u_num(view, "width"));
      double left = u_num(box, "x"), right = left + u_num(box, "width");
      /* Prefer the outside edge with room. On narrow screens keep the
         submenu on screen while exposing as much of its parent as possible. */
      double space = u_num(view, "width") - right;
      double x = space >= width || space >= left
                     ? u_min(right, u_num(view, "width") - width)
                     : u_max(0, left - width);
      double height = u_num(view, "height");
      double rows = u_length(level_items(model)) * u_num(box, "height") + 16;
      double y = u_max(0, u_min(u_num(box, "y") - 8, height - rows));
      u_set(popover, "position", zxv_record("x", zxv_number(x), "y", zxv_number(y)));
      u_number(popover, "width", width);
      u_attr(list, "style",
             u_pixels("max-height:", u_max(1, height - y - 16), "px;overflow-y:auto"));
    }
  }
  return zxv_call1(u_get(model, "render"), popover);
}

zx_value mui_menu(zx_value props, zx_value render_popover) {
  zx_value model = zxv_object(), children = zxv_array();
  u_set(model, "props", props);
  u_set(model, "prefix", zxv_string(""));
  u_number(model, "lastTyped", 0);
  zx_value trigger = u_node("button", "", u_bind(menu_binding, model, MENU_TRIGGER, 0));
  zx_value id = u_get(props, "id"), trigger_id = m_add(id, "-trigger");
  u_attr(trigger, "id", trigger_id);
  u_attr(trigger, "type", zxv_string("button"));
  u_attr(trigger, "className", m_optional(props, "triggerClassName", zxv_string("")));
  u_attr(trigger, "aria-label", u_get(props, "label"));
  u_attr(trigger, "title", u_get(props, "label"));
  u_attr(trigger, "aria-haspopup", zxv_string("menu"));
  u_attr(trigger, "aria-expanded", u_get(props, "open"));
  u_attr(trigger, "aria-controls", m_add(id, "-list"));
  u_attr(trigger, "disabled", m_optional(props, "disabled", zxv_boolean(0)));
  u_attr(trigger, "onClick", u_bind(menu_binding, model, MENU_CLICK, 0));
  u_attr(trigger, "onKeyDown", u_bind(menu_binding, model, MENU_KEY, 0));
  u_push(children, trigger);
  u_set(model, "id", id);
  u_set(model, "render", render_popover);
  u_push(children, menu_popup(model, trigger_id));
  zx_value node = u_node("div", "", children);
  u_attr(node, "className",
         m_join(zxv_string("mui-menu-control "),
                m_optional(props, "className", zxv_string(""))));
  return node;
}

zx_value Menu(zx_value props) {
  zxv_load("../ui/popover.css");
  return mui_menu(props, zxv_import("../ui/surfaces.c", "ui_popover"));
}
