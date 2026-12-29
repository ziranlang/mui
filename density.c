#include "mui.h"

static zx_value copy(zx_value source) {
  zx_value out = zxv_object();
  if (u_is_object(source)) {
    zx_value keys = zxv_keys(source);
    for (size_t i = 0; i < u_length(keys); ++i) {
      zx_value key = u_at(keys, i);
      zxv_set(out, key, zxv_get(source, key));
    }
  }
  return out;
}

static zx_value keyed_spacing(zx_value state, zx_value args) {
  zx_value base = u_at(state, 0), steps = u_at(state, 1);
  if (!u_length(args)) {
    return zxv_call0(base);
  }
  zx_value result = zxv_string("");
  for (size_t i = 0; i < u_length(args); ++i) {
    zx_value arg = u_at(args, i), value = zxv_get(steps, arg);
    if (i) {
      result = m_add(result, " ");
    }
    result = m_join(result, zxv_is_string(value) ? value : zxv_call1(base, arg));
  }
  return result;
}

static zx_value token(zx_value theme, zx_value key, zx_value px) {
  if (!u_is_object(u_get(theme, "vars"))) {
    return px;
  }
  zx_value prefix = m_optional(theme, "cssVarPrefix", zxv_string("mui"));
  if (u_length(prefix)) {
    prefix = m_add(prefix, "-");
  }
  return m_add(
      m_join(m_add(m_join(m_join(zxv_string("var(--"), prefix), key), ", "), px), ")");
}

static void add_step(zx_value theme, zx_value sizes, zx_value steps, const char *key,
                     double value) {
  zx_value n = m_optional(sizes, key, zxv_number(value));
  u_set(sizes, key, n);
  zx_value positive = token(theme, m_add(zxv_string("spacing-"), key), m_add(n, "px"));
  u_set(steps, key, positive);
  zxv_set(steps, m_add(zxv_string("-"), key),
          u_is_object(u_get(theme, "vars"))
              ? m_add(m_join(zxv_string("calc("), positive), " * -1)")
              : u_pixels("", -zxv_as_number(n), "px"));
}

static void sizing(zx_value theme, zx_value scale, zx_value options, const char *key,
                   double fallback) {
  zx_value n = m_optional(options, key, zxv_number(fallback)), px = m_add(n, "px");
  u_set(scale, key, n);
  u_set(theme, key, px);
  zx_value vars = u_get(theme, "vars");
  if (u_is_object(vars)) {
    u_set(vars, key, token(theme, zxv_string(key), px));
  }
}

zx_value mui_density(zx_value input, zx_value options, zx_value emit) {
  if (zxv_truth(u_get(input, "unstable_densityScale"))) {
    return input;
  }
  zx_value theme = copy(input), overrides = copy(options),
           sizes = copy(u_get(overrides, "spacing")), steps = zxv_object();
  u_set(theme, "components", copy(u_get(input, "components")));
  if (u_is_object(u_get(input, "vars"))) {
    u_set(theme, "vars", copy(u_get(input, "vars")));
  }
  add_step(theme, sizes, steps, "xxSmall", 4);
  add_step(theme, sizes, steps, "xSmall", 8);
  add_step(theme, sizes, steps, "small", 12);
  add_step(theme, sizes, steps, "medium", 16);
  add_step(theme, sizes, steps, "large", 24);
  add_step(theme, sizes, steps, "xLarge", 32);
  add_step(theme, sizes, steps, "xxLarge", 48);
  zx_value scale = zxv_record("spacing", sizes);
  sizing(theme, scale, overrides, "touchTarget", 32);
  sizing(theme, scale, overrides, "iconSize", 16);
  u_set(theme, "unstable_densityScale", scale);
  u_set(theme, "spacing",
        zxv_bind(keyed_spacing, zxv_list(u_get(input, "spacing"), steps)));
  zxv_call1(emit, theme);
  return theme;
}

zx_value mui_density_slot(zx_value components, zx_value name, zx_value key,
                          zx_value value) {
  zx_value component = copy(zxv_get(components, name)),
           styles = copy(u_get(component, "styleOverrides")),
           prev = zxv_get(styles, key);
  zxv_set(styles, key, u_is_undefined(prev) ? zxv_list(value) : zxv_list(value, prev));
  u_set(component, "styleOverrides", styles);
  zxv_set(components, name, component);
  return zxv_undefined();
}

zx_value mui_density_defaults(zx_value components, zx_value name, zx_value values) {
  zx_value component = copy(zxv_get(components, name)),
           props = copy(u_get(component, "defaultProps")), keys = zxv_keys(values);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value k = u_at(keys, i);
    if (u_is_undefined(zxv_get(props, k))) {
      zxv_set(props, k, zxv_get(values, k));
    }
  }
  u_set(component, "defaultProps", props);
  zxv_set(components, name, component);
  return zxv_undefined();
}
