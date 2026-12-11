#include "native.h"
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

static void close_menu(UiScope *s, ZxValue model) {
  ZxValue props = u_get(s, model, "props"), open = zx_boolean(0);
  u_call(s, u_get(s, props, "onOpenChange"), &open, 1);
  u_set(s, model, "prefix", u_text(s, ""));
}

static ZxValue menu_item_id(UiScope *s, ZxValue props, ZxValue item) {
  return m_id(s, props, "-item-", u_get(s, item, "id"));
}

static int separator(UiScope *s, ZxValue item) {
  return u_is(u_get(s, item, "kind"), "separator");
}

static void show_menu(UiScope *s, ZxValue model, int last) {
  ZxValue props = u_get(s, model, "props");
  if (zx_truth(u_read(s, props, "disabled"))) {
    return;
  }
  ZxValue items = u_read(s, props, "items"), open = zx_boolean(1);
  u_call(s, u_get(s, props, "onOpenChange"), &open, 1);
  u_set(s, model, "prefix", u_text(s, ""));
  for (size_t n = 0; n < u_length(items); n++) {
    ZxValue item = u_at(s, items, last ? u_length(items) - 1 - n : n);
    if (!separator(s, item)) {
      u_focus(s, menu_item_id(s, props, item));
      return;
    }
  }
  u_focus(s, m_add(s, u_get(s, props, "id"), "-list"));
}

static void choose_menu(UiScope *s, ZxValue model, ZxValue item) {
  ZxValue props = u_get(s, model, "props");
  if (zx_truth(u_read(s, props, "disabled")) || zx_truth(u_get(s, item, "disabled")) ||
      separator(s, item)) {
    return;
  }
  ZxValue id = u_get(s, item, "id");
  u_call(s, u_get(s, props, "onSelect"), &id, 1);
  close_menu(s, model);
}

static int equal_case(ZxValue a, ZxValue b) {
  if (a.type != ZX_STRING || b.type != ZX_STRING) {
    zx_error("text.equalIgnoringCase requires a string");
  }
  if (a.heap->length != b.heap->length) {
    return 0;
  }
  for (size_t i = 0; i < a.heap->length; i++) {
    if (zx_text_fold_ascii(a.heap->text[i]) != zx_text_fold_ascii(b.heap->text[i])) {
      return 0;
    }
  }
  return 1;
}

static int menu_move(UiScope *s, ZxValue model, ZxValue id, ZxValue event) {
  if (zx_truth(u_get(s, event, "ctrlKey")) || zx_truth(u_get(s, event, "altKey"))) {
    return 0;
  }
  ZxValue props = u_get(s, model, "props"), key = u_get(s, event, "key");
  ZxValue items = u_read(s, props, "items");
  long count = (long)u_length(items), current = -1;
  if (u_is(key, "Tab")) {
    close_menu(s, model);
    return 0;
  }
  for (long i = 0; i < count; i++) {
    if (m_equal(u_get(s, u_at(s, items, i), "id"), id)) {
      current = i;
    }
  }
  int before = u_is(key, "ArrowUp"), after = u_is(key, "ArrowDown");
  int home = u_is(key, "Home"), end = u_is(key, "End");
  if (before || after || home || end) {
    u_set(s, model, "prefix", u_text(s, ""));
    if (home) {
      current = -1;
    }
    if (end) {
      current = count;
    }
    for (long n = 1; n <= count; n++) {
      ZxValue item =
          u_at(s, items, (current + (before || end ? -n : n) + count * 2) % count);
      if (!separator(s, item)) {
        u_focus(s, menu_item_id(s, props, item));
        return 1;
      }
    }
    return 1;
  }
  if (u_is(key, "Enter") || u_is(key, " ")) {
    if (current >= 0) {
      choose_menu(s, model, u_at(s, items, current));
    }
    return 1;
  }
  if (u_length(key) != 1) {
    return 0;
  }
  if (!s->runtime->now) {
    zx_error("mui.Menu: clock host unavailable");
  }
  double now = s->runtime->now(s->runtime->host),
         gap = now - u_num(s, model, "lastTyped");
  ZxValue search =
      gap >= 0 && gap < 500 ? m_join(s, u_get(s, model, "prefix"), key) : key;
  int repeated = 1;
  for (size_t i = 0; i < u_length(search); i++) {
    ZxValue letter = u_keep(s, zx_string(s->runtime, search.heap->text + i, 1));
    if (!equal_case(letter, key)) {
      repeated = 0;
    }
  }
  if (repeated) {
    search = key;
  }
  long start = u_length(search) > 1 ? 0 : 1;
  for (int attempt = 0; attempt < 2; attempt++) {
    for (long n = start; n < count + start; n++) {
      ZxValue item = u_at(s, items, (current + n + count) % count);
      ZxValue label = u_get(s, item, "label");
      size_t length =
          u_length(search) < u_length(label) ? u_length(search) : u_length(label);
      ZxValue prefix = u_keep(s, zx_string(s->runtime, label.heap->text, length));
      if (!separator(s, item) && equal_case(prefix, search)) {
        u_set(s, model, "prefix", search);
        u_number(s, model, "lastTyped", now);
        u_focus(s, menu_item_id(s, props, item));
        return 1;
      }
    }
    search = key;
  }
  u_set(s, model, "prefix", key);
  u_number(s, model, "lastTyped", now);
  return 1;
}

static UI_NATIVE(menu_binding);

static ZxValue menu_items(UiScope *s, ZxValue model) {
  ZxValue props = u_get(s, model, "props"), children = u_array(s);
  if (!zx_truth(u_read(s, props, "open"))) {
    return children;
  }
  ZxValue items = u_read(s, props, "items");
  for (size_t i = 0; i < u_length(items); i++) {
    ZxValue item = u_at(s, items, i), state = u_object(s), pair = u_array(s);
    u_set(s, state, "model", model);
    u_set(s, state, "item", item);
    int is_separator = separator(s, item);
    ZxValue divider = u_node(s, "div", "mui-divider", zx_void());
    u_attr(s, divider, "when", zx_boolean(is_separator));
    u_attr(s, divider, "role", u_text(s, "separator"));
    u_push(s, pair, divider);
    ZxValue label = u_node(s, "span", "", u_get(s, item, "label"));
    ZxValue button = u_node(s, "button", "mui-menu-item", label);
    u_attr(s, button, "when", zx_boolean(!is_separator));
    u_attr(s, button, "id", menu_item_id(s, props, item));
    u_attr(s, button, "type", u_text(s, "button"));
    u_attr(s, button, "lang", u_get(s, item, "lang"));
    u_attr(s, button, "dir", u_get(s, item, "dir"));
    ZxValue kind = u_get(s, item, "kind");
    u_attr(s, button, "role",
           u_text(s, u_is(kind, "checkbox") ? "menuitemcheckbox"
                     : u_is(kind, "radio")  ? "menuitemradio"
                                            : "menuitem"));
    u_attr(s, button, "tabIndex", zx_number(-1));
    const char *keys[] = {"onClick", "onKeyDown", "aria-disabled", "aria-checked"};
    for (int j = 0; j < 4; j++) {
      u_attr(s, button, keys[j], u_bind(s, menu_binding, state, MENU_CHOOSE + j, 0));
    }
    u_push(s, pair, button);
    u_push(s, children, u_node(s, "div", "", pair));
  }
  return children;
}

static UI_NATIVE(menu_binding) {
  UI_SCOPE;
  UI_CONTEXT;
  if (op >= MENU_CHOOSE) {
    ZxValue model = u_get(s, context, "model"), item = u_get(s, context, "item");
    ZxValue props = u_get(s, model, "props");
    if (op == MENU_CHOOSE) {
      choose_menu(s, model, item);
      UI_RETURN(zx_void());
    }
    if (op == MENU_ITEM_KEY) {
      UI_RETURN(zx_boolean(menu_move(s, model, u_get(s, item, "id"), args[0])));
    }
    if (op == MENU_ITEM_DISABLED) {
      UI_RETURN(zx_boolean(zx_truth(u_get(s, item, "disabled")) ||
                           zx_truth(u_read(s, props, "disabled"))));
    }
    ZxValue kind = u_get(s, item, "kind");
    UI_RETURN(u_is(kind, "checkbox") || u_is(kind, "radio")
                  ? zx_boolean(zx_truth(u_get(s, item, "checked")))
                  : zx_void());
  }
  ZxValue props = u_get(s, context, "props");
  if (op == MENU_TRIGGER) {
    ZxValue trigger = u_get(s, props, "trigger");
    UI_RETURN(zx_truth(trigger) ? u_call(s, trigger, NULL, 0)
                                : u_read(s, props, "label"));
  }
  if (op == MENU_ITEMS) {
    UI_RETURN(menu_items(s, context));
  }
  if (op == MENU_STYLE) {
    ZxValue height = u_get(s, props, "maxHeight");
    UI_RETURN(height.type == ZX_VOID
                  ? u_text(s, "")
                  : m_add(s, m_join(s, u_text(s, "max-height:"), u_eval(s, height)),
                          "px;overflow-y:auto"));
  }
  if (op == MENU_KEY) {
    ZxValue key = u_get(s, args[0], "key");
    if (!u_is(key, "ArrowDown") && !u_is(key, "ArrowUp")) {
      UI_RETURN(zx_boolean(0));
    }
    show_menu(s, context, u_is(key, "ArrowUp"));
    UI_RETURN(zx_boolean(1));
  }
  if (op == MENU_LIST_KEY) {
    ZxValue items = u_read(s, props, "items");
    for (size_t i = 0; i < u_length(items); i++) {
      if (!separator(s, u_at(s, items, i))) {
        UI_RETURN(zx_boolean(0));
      }
    }
    UI_RETURN(zx_boolean(menu_move(s, context, u_text(s, ""), args[0])));
  }
  if (op == MENU_CLICK && !zx_truth(u_read(s, props, "open"))) {
    show_menu(s, context, 0);
  } else {
    close_menu(s, context);
  }
  UI_RETURN(zx_void());
}

ZxValue mui_menu(UiScope *s, ZxValue props, ZxValue render_popover) {
  ZxValue model = u_object(s), children = u_array(s);
  u_set(s, model, "props", props);
  u_set(s, model, "prefix", u_text(s, ""));
  u_number(s, model, "lastTyped", 0);
  ZxValue trigger =
      u_node(s, "button", "", u_bind(s, menu_binding, model, MENU_TRIGGER, 0));
  ZxValue id = u_get(s, props, "id"), trigger_id = m_add(s, id, "-trigger");
  u_attr(s, trigger, "id", trigger_id);
  u_attr(s, trigger, "type", u_text(s, "button"));
  u_attr(s, trigger, "className",
         m_optional(s, props, "triggerClassName", u_text(s, "")));
  u_attr(s, trigger, "aria-label", u_get(s, props, "label"));
  u_attr(s, trigger, "title", u_get(s, props, "label"));
  u_attr(s, trigger, "aria-haspopup", u_text(s, "menu"));
  u_attr(s, trigger, "aria-expanded", u_get(s, props, "open"));
  u_attr(s, trigger, "aria-controls", m_add(s, id, "-list"));
  u_attr(s, trigger, "disabled", m_optional(s, props, "disabled", zx_boolean(0)));
  u_attr(s, trigger, "onClick", u_bind(s, menu_binding, model, MENU_CLICK, 0));
  u_attr(s, trigger, "onKeyDown", u_bind(s, menu_binding, model, MENU_KEY, 0));
  u_push(s, children, trigger);
  ZxValue list = u_node(s, "div", "", u_bind(s, menu_binding, model, MENU_ITEMS, 0));
  u_attr(s, list, "id", m_add(s, id, "-list"));
  u_attr(s, list, "role", u_text(s, "menu"));
  u_attr(s, list, "aria-labelledby", trigger_id);
  u_attr(s, list, "tabIndex", zx_number(-1));
  u_attr(s, list, "style", u_bind(s, menu_binding, model, MENU_STYLE, 0));
  u_attr(s, list, "onKeyDown", u_bind(s, menu_binding, model, MENU_LIST_KEY, 0));
  ZxValue popover = u_object(s);
  u_set(s, popover, "id", id);
  u_set(s, popover, "anchor", trigger_id);
  u_set(s, popover, "open", u_get(s, props, "open"));
  u_set(s, popover, "onClose", u_bind(s, menu_binding, model, MENU_CLOSE, 0));
  u_set(s, popover, "width", u_get(s, props, "width"));
  u_set(s, popover, "placement", u_get(s, props, "placement"));
  u_set(s, popover, "className", u_text(s, "mui-menu"));
  u_set(s, popover, "children", list);
  u_push(s, children, u_call(s, render_popover, &popover, 1));
  ZxValue node = u_node(s, "div", "", children);
  u_attr(s, node, "className",
         m_join(s, u_text(s, "mui-menu-control "),
                m_optional(s, props, "className", u_text(s, ""))));
  return node;
}

static UI_NATIVE(menu) {
  UI_SCOPE;
  UI_RETURN(mui_menu(s, m_argument(args, count, 0), m_argument(args, count, 1)));
}

void mui_menu_register(ZxRuntime *r) {
  zx_register_native(r, "mui.Menu", menu);
}
