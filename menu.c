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
  MENU_ITEM_CHECKED
};

static void close_menu(zx_value model) {
  zx_value props = u_get(model, "props"), open = zxv_boolean(0);
  u_call(u_get(props, "onOpenChange"), &open, 1);
  u_set(model, "prefix", zxv_string(""));
}

static zx_value menu_item_id(zx_value props, zx_value item) {
  return m_id(props, "-item-", u_get(item, "id"));
}

static int separator(zx_value item) {
  return u_is(u_get(item, "kind"), "separator");
}

static void show_menu(zx_value model, int last) {
  zx_value props = u_get(model, "props");
  if (zxv_truth(u_read(props, "disabled"))) {
    return;
  }
  zx_value items = u_read(props, "items"), open = zxv_boolean(1);
  u_call(u_get(props, "onOpenChange"), &open, 1);
  u_set(model, "prefix", zxv_string(""));
  for (size_t n = 0; n < u_length(items); n++) {
    zx_value item = u_at(items, last ? u_length(items) - 1 - n : n);
    if (!separator(item)) {
      zxv_focus(menu_item_id(props, item));
      return;
    }
  }
  zxv_focus(m_add(u_get(props, "id"), "-list"));
}

static void choose_menu(zx_value model, zx_value item) {
  zx_value props = u_get(model, "props");
  if (zxv_truth(u_read(props, "disabled")) || zxv_truth(u_get(item, "disabled")) ||
      separator(item)) {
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

/* An access key runs its item at once, also while Alt is still held. */
static int menu_access(zx_value model, zx_value items, zx_value event) {
  zx_value key = u_get(event, "key");
  if (u_length(key) != 1 || zxv_truth(u_get(event, "ctrlKey"))) {
    return 0;
  }
  for (size_t i = 0; i < u_length(items); i++) {
    zx_value item = u_at(items, i);
    if (access_place(item) >= 0 &&
        zx_text_fold_ascii(u_code(key, 0)) ==
            zx_text_fold_ascii(u_code(u_get(item, "accessKey"), 0))) {
      choose_menu(model, item);
      return 1;
    }
  }
  return 0;
}

static int menu_move(zx_value model, zx_value id, zx_value event) {
  if (menu_access(model, u_read(u_get(model, "props"), "items"), event)) {
    return 1;
  }
  if (zxv_truth(u_get(event, "ctrlKey")) || zxv_truth(u_get(event, "altKey"))) {
    return 0;
  }
  zx_value props = u_get(model, "props"), key = u_get(event, "key");
  zx_value items = u_read(props, "items");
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
        zxv_focus(menu_item_id(props, item));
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
        zxv_focus(menu_item_id(props, item));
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

static zx_value menu_items(zx_value model) {
  zx_value props = u_get(model, "props"), children = zxv_array();
  if (!zxv_truth(u_read(props, "open"))) {
    return children;
  }
  zx_value items = u_read(props, "items");
  for (size_t i = 0; i < u_length(items); i++) {
    zx_value item = u_at(items, i), state = zxv_object(), pair = zxv_array();
    u_set(state, "model", model);
    u_set(state, "item", item);
    int is_separator = separator(item);
    zx_value divider = u_node("div", "mui-divider", zxv_undefined());
    u_attr(divider, "when", zxv_boolean(is_separator));
    u_attr(divider, "role", zxv_string("separator"));
    u_push(pair, divider);
    zx_value button = u_node("button", "mui-menu-item", menu_label(item));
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
    u_push(pair, button);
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
    zx_value kind = u_get(item, "kind");
    return u_is(kind, "checkbox") || u_is(kind, "radio")
               ? zxv_boolean(zxv_truth(u_get(item, "checked")))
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
    zx_value items = u_read(props, "items");
    for (size_t i = 0; i < u_length(items); i++) {
      if (!separator(u_at(items, i))) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(menu_move(context, zxv_string(""), u_at(arguments, 0)));
  }
  if (op == MENU_CLICK && !zxv_truth(u_read(props, "open"))) {
    show_menu(context, 0);
  } else {
    close_menu(context);
  }
  return zxv_undefined();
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
  u_push(children, u_call(render_popover, &popover, 1));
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
