#include "native.h"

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

static UI_NATIVE(language_binding) {
  UI_SCOPE;
  UI_CONTEXT;
  ZxValue props = u_get(s, context, "props"),
          providers = u_get(s, context, "providers");
  if (op == LANGUAGE_OPEN) {
    UI_RETURN(u_get(s, context, "open"));
  }
  if (op == LANGUAGE_SET_OPEN) {
    u_set(s, context, "open", args[0]);
    UI_RETURN(zx_void());
  }
  if (op == LANGUAGE_ICON_ID) {
    UI_RETURN(zx_number(13));
  }
  if (op == LANGUAGE_ICON_LABEL) {
    UI_RETURN(u_text(s, ""));
  }
  if (op == LANGUAGE_TRIGGER) {
    ZxValue icon = u_object(s);
    u_set(s, icon, "id", u_bind(s, language_binding, context, LANGUAGE_ICON_ID, 0));
    u_number(s, icon, "size", 22);
    u_set(s, icon, "label",
          u_bind(s, language_binding, context, LANGUAGE_ICON_LABEL, 0));
    UI_RETURN(u_call(s, u_get(s, providers, "Icon"), &icon, 1));
  }
  if (op == LANGUAGE_WIDTH) {
    UI_RETURN(zx_number(fmax(1, fmin(304, u_num(s, u_viewport(s), "width") - 16))));
  }
  if (op == LANGUAGE_HEIGHT) {
    ZxValue view = u_viewport(s);
    ZxValue anchor = u_bounds(s, m_add(s, u_get(s, props, "id"), "-trigger"));
    double height = u_num(s, view, "height");
    double room = zx_truth(anchor)
                      ? fmax(u_num(s, anchor, "y"), height - u_num(s, anchor, "y") -
                                                        u_num(s, anchor, "height"))
                      : height;
    UI_RETURN(zx_number(fmax(1, fmin(384, room - 24))));
  }
  ZxValue codes = u_get(s, providers, "codes");
  if (op == LANGUAGE_SELECT) {
    for (size_t i = 0; i < u_length(codes); i++) {
      if (m_equal(u_at(s, codes, i), args[0])) {
        ZxValue index = zx_number(i);
        u_call(s, u_get(s, props, "onChange"), &index, 1);
        break;
      }
    }
    UI_RETURN(zx_void());
  }
  ZxValue names = u_get(s, providers, "names"),
          directions = u_get(s, providers, "directions");
  ZxValue items = u_array(s);
  for (size_t i = 0; i < u_length(names); i++) {
    ZxValue item = u_object(s), code = u_at(s, codes, i);
    u_set(s, item, "id", code);
    u_set(s, item, "label", u_at(s, names, i));
    u_set(s, item, "lang", code);
    u_set(s, item, "dir", u_at(s, directions, i));
    u_set(s, item, "kind", u_text(s, "radio"));
    u_set(s, item, "checked", zx_boolean(u_num(s, props, "value") == (double)i));
    u_push(s, items, item);
  }
  UI_RETURN(items);
}

static UI_NATIVE(language_menu) {
  UI_SCOPE;
  ZxValue props = m_argument(args, count, 0), context = u_object(s), menu = u_object(s);
  u_set(s, context, "props", props);
  ZxValue providers = m_argument(args, count, 1);
  u_set(s, context, "providers", providers);
  u_set(s, context, "open", zx_boolean(0));
  const char *keys[] = {"id", "label", "disabled"};
  for (size_t i = 0; i < 3; i++) {
    u_set(s, menu, keys[i], u_get(s, props, keys[i]));
  }
  u_set(s, menu, "className", u_text(s, "mui-language-menu"));
  u_set(s, menu, "triggerClassName", u_text(s, "mui-icon-button"));
  u_set(s, menu, "placement", u_text(s, "bottom-end"));
  const char *bindings[] = {"open", "onOpenChange", "onSelect", "items", "trigger"};
  for (int i = 0; i < 5; i++) {
    u_set(s, menu, bindings[i],
          u_bind(s, language_binding, context, LANGUAGE_OPEN + i, 0));
  }
  u_set(s, menu, "width", u_bind(s, language_binding, context, LANGUAGE_WIDTH, 0));
  u_set(s, menu, "maxHeight", u_bind(s, language_binding, context, LANGUAGE_HEIGHT, 0));
  UI_RETURN(mui_menu(s, menu, u_get(s, providers, "Popover")));
}

void mui_language_register(ZxRuntime *r) {
  zx_register_native(r, "mui.LanguageMenu", language_menu);
}
