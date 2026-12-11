#include "mui.h"

enum {
  LANGUAGE_OPEN,
  LANGUAGE_SET_OPEN,
  LANGUAGE_SELECT,
  LANGUAGE_ITEMS,
  LANGUAGE_TRIGGER,
  LANGUAGE_ICON_ID,
  LANGUAGE_ICON_LABEL,
  LANGUAGE_WIDTH,
  LANGUAGE_HEIGHT
};

static zx_value language_binding(zx_value capture, zx_value arguments) {
  zx_value context = u_at(capture, 0);
  int op = u_int(capture, 1);
  zx_value props = u_get(context, "props"), providers = u_get(context, "providers");
  if (op == LANGUAGE_OPEN) {
    return u_get(context, "open");
  }
  if (op == LANGUAGE_SET_OPEN) {
    u_set(context, "open", u_at(arguments, 0));
    return zxv_undefined();
  }
  if (op == LANGUAGE_ICON_ID) {
    return zxv_number(13);
  }
  if (op == LANGUAGE_ICON_LABEL) {
    return zxv_string("");
  }
  if (op == LANGUAGE_TRIGGER) {
    zx_value icon = zxv_object();
    u_set(icon, "id", u_bind(language_binding, context, LANGUAGE_ICON_ID, 0));
    u_number(icon, "size", 22);
    u_set(icon, "label", u_bind(language_binding, context, LANGUAGE_ICON_LABEL, 0));
    return u_call(u_get(providers, "Icon"), &icon, 1);
  }
  if (op == LANGUAGE_WIDTH) {
    return zxv_number(u_max(1, u_min(304, u_num(zxv_viewport(), "width") - 16)));
  }
  if (op == LANGUAGE_HEIGHT) {
    zx_value view = zxv_viewport();
    zx_value anchor = zxv_bounds(m_add(u_get(props, "id"), "-trigger"));
    double height = u_num(view, "height");
    double room = zxv_truth(anchor)
                      ? u_max(u_num(anchor, "y"),
                              height - u_num(anchor, "y") - u_num(anchor, "height"))
                      : height;
    return zxv_number(u_max(1, u_min(384, room - 24)));
  }
  zx_value codes = u_get(providers, "codes");
  if (op == LANGUAGE_SELECT) {
    for (size_t i = 0; i < u_length(codes); i++) {
      if (zxv_equal(u_at(codes, i), u_at(arguments, 0))) {
        zx_value index = zxv_number(i);
        u_call(u_get(props, "onChange"), &index, 1);
        break;
      }
    }
    return zxv_undefined();
  }
  zx_value names = u_get(providers, "names"),
           directions = u_get(providers, "directions");
  zx_value items = zxv_array();
  for (size_t i = 0; i < u_length(names); i++) {
    zx_value item = zxv_object(), code = u_at(codes, i);
    u_set(item, "id", code);
    u_set(item, "label", u_at(names, i));
    u_set(item, "lang", code);
    u_set(item, "dir", u_at(directions, i));
    u_set(item, "kind", zxv_string("radio"));
    u_set(item, "checked", zxv_boolean(u_num(props, "value") == (double)i));
    u_push(items, item);
  }
  return items;
}

zx_value mui_language_menu(zx_value props, zx_value providers) {
  zx_value context = zxv_object(), menu = zxv_object();
  u_set(context, "props", props);
  u_set(context, "providers", providers);
  u_set(context, "open", zxv_boolean(0));
  const char *keys[] = {"id", "label", "disabled"};
  for (size_t i = 0; i < 3; i++) {
    u_set(menu, keys[i], u_get(props, keys[i]));
  }
  u_set(menu, "className", zxv_string("mui-language-menu"));
  u_set(menu, "triggerClassName", zxv_string("mui-icon-button"));
  u_set(menu, "placement", zxv_string("bottom-end"));
  const char *bindings[] = {"open", "onOpenChange", "onSelect", "items", "trigger"};
  for (int i = 0; i < 5; i++) {
    u_set(menu, bindings[i], u_bind(language_binding, context, LANGUAGE_OPEN + i, 0));
  }
  u_set(menu, "width", u_bind(language_binding, context, LANGUAGE_WIDTH, 0));
  u_set(menu, "maxHeight", u_bind(language_binding, context, LANGUAGE_HEIGHT, 0));
  return mui_menu(menu, u_get(providers, "Popover"));
}
