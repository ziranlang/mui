#include <zx.h>

static int opened;
static Value open_menu(void) { return zx_bool(opened); }
static void change(Value next) { opened = zx_truth(next); }
static Value items(void) { return zx_array(); }

int main(void) {
  Value menu = zx_call(zx_import("../menu.c", "Menu"),
                       zx_props("id", "file", "open", open_menu, "items", items,
                                "onOpenChange", change, "width", 376));
  Value children = zx_get(zx_get(menu, "children"), 0);
  Value trigger = zx_get(zx_get(children, 0), "props");
  Value popup = zx_get(zx_get(children, 1), "props");
  if (!zxv_equal(zx_get(popup, "popoverAnchor"), zx_get(trigger, "id")) ||
      zx_number(zx_call(zx_get(popup, "width"))) != 376)
    return 1;
  opened = 1;
  if (!zx_truth(zx_call(zx_get(popup, "popoverOpen"))))
    return 2;
  zx_call(zx_get(popup, "onDismiss"));
  if (opened)
    return 3;
  Value theme = zx_call(zx_import("../system.c", "systemTheme"), zx_object());
  if (zx_number(zx_call(zx_get(theme, "due"))) != 0)
    return 4;
  zx_call(zx_get(theme, "frame"), 100);
  if (!(zx_number(zx_call(zx_get(theme, "due"))) > 100))
    return 5;
  zx_call(zx_get(theme, "frame"), 150);
  if (zx_number(zx_call(zx_get(theme, "due"))) != 350)
    return 6;
  zxv_print(zx("menu and system theme passed"));
  return 0;
}
