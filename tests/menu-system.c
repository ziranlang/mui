#include <zx.h>

static int opened;

static Value open_menu(void) {
  return zx_bool(opened);
}

static void change(Value next) {
  opened = zx_truth(next);
}

static Value status, selected;

static void hint(Value text) {
  status = text;
}

static void select_item(Value item) {
  selected = item;
}

static Value items(void) {
  return zx_list(zx_props("id", "view", "label", "View", "kind", "checkbox", "checked",
                          zx_bool(1), "accelerator", "Ctrl+V", "hint", "Show view"),
                 zx_props("id", "mode", "label", "Mode", "kind", "radio", "checked",
                          zx_bool(0), "disabled", zx_bool(1)));
}

static Value content(Value node) {
  return zx_get(zx_get(node, "children"), 0);
}

static Value button(Value rows, int i) {
  return zx_get(content(zx_get(rows, i)), 1);
}

int main(void) {
  Value menu =
      zx_call(zx_import("../menu.c", "Menu"),
              zx_props("id", "file", "open", open_menu, "items", items, "onOpenChange",
                       change, "width", 376, "onHint", hint, "onSelect", select_item));
  Value children = zx_get(zx_get(menu, "children"), 0);
  Value trigger = zx_get(zx_get(children, 0), "props");
  Value popup = zx_get(zx_get(children, 1), "props");
  if (!zxv_equal(zx_get(popup, "popoverAnchor"), zx_get(trigger, "id")) ||
      zx_number(zx_call(zx_get(popup, "width"))) != 376) {
    return 1;
  }
  opened = 1;
  if (!zx_truth(zx_call(zx_get(popup, "popoverOpen")))) {
    return 2;
  }
  Value rows = zx_call(content(content(zx_get(children, 1))));
  Value check = button(rows, 0), radio = button(rows, 1);
  Value props = zx_get(check, "props");
  if (!zx_equal(content(zx_get(content(check), 0)), "☑") ||
      !zx_equal(content(zx_get(content(check), 2)), "Ctrl+V") ||
      !zx_equal(content(zx_get(content(radio), 0)), "○") ||
      !zx_truth(zx_call(zx_get(props, "aria-checked")))) {
    return 7;
  }
  zx_call(zx_get(props, "onPointerEnter"));
  if (!zx_equal(status, "Show view")) {
    return 8;
  }
  zx_call(zx_get(props, "onPointerLeave"));
  zx_call(zx_get(zx_get(radio, "props"), "onClick"));
  if (!zx_equal(status, "") || !opened || zx_truth(selected)) {
    return 9;
  }
  zx_call(zx_get(props, "onClick"));
  if (!zx_equal(selected, "view") || opened) {
    return 10;
  }
  opened = 1;
  zx_call(zx_get(popup, "onDismiss"));
  if (opened) {
    return 3;
  }
  Value theme = zx_call(zx_import("../system.c", "systemTheme"), zx_object());
  if (zx_number(zx_call(zx_get(theme, "due"))) != 0) {
    return 4;
  }
  zx_call(zx_get(theme, "frame"), 100);
  if (!(zx_number(zx_call(zx_get(theme, "due"))) > 100)) {
    return 5;
  }
  zx_call(zx_get(theme, "frame"), 150);
  if (zx_number(zx_call(zx_get(theme, "due"))) != 350) {
    return 6;
  }
  zxv_print(zx("menu and system theme passed"));
  return 0;
}
