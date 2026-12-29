#include "mui.h"

static void copy_props(zx_value target, zx_value source) {
  if (!u_is_object(source)) {
    return;
  }
  zx_value keys = zxv_keys(source);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i), v = zxv_get(source, key);
    if (!u_is_undefined(v)) {
      zxv_set(target, key, v);
    }
  }
}

zx_value mui_theme_context(zx_value parent, zx_value input) {
  if (u_is_function(input)) {
    return zxv_call1(input, parent);
  }
  zx_value scoped = m_optional(input, "$$material", input);
  zx_value theme = zxv_object();
  copy_props(theme, parent);
  copy_props(theme, scoped);
  return theme;
}

zx_value mui_theme_props(zx_value theme, zx_value options) {
  zx_value props = u_get(options, "props"), components = u_get(theme, "components");
  if (!u_is_object(components)) {
    return props;
  }
  zx_value entry = zxv_get(components, u_get(options, "name"));
  if (!u_is_object(entry) || !u_is_object(u_get(entry, "defaultProps"))) {
    return props;
  }
  zx_value defaults = u_get(entry, "defaultProps"), result = zxv_object();
  copy_props(result, defaults);
  copy_props(result, props);
  zx_value keys = zxv_keys(defaults);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i);
    if (!u_is(key, "slots") && !u_is(key, "slotProps") && !u_is(key, "components") &&
        !u_is(key, "componentsProps")) {
      continue;
    }
    zx_value merged = zxv_object();
    copy_props(merged, zxv_get(defaults, key));
    copy_props(merged, zxv_get(props, key));
    zxv_set(result, key, merged);
  }
  return result;
}

zx_value mui_color_context(zx_value theme, zx_value mode, zx_value set_mode) {
  zx_value schemes = u_get(theme, "colorSchemes");
  zx_value result = zxv_record("theme", theme, "mode", mode, "setMode", set_mode,
                               "colorScheme", mode, "setColorScheme", set_mode);
  u_set(result, "allColorSchemes", zxv_keys(schemes));
  return result;
}
