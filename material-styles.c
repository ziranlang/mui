#include "material.h"

/* Convert a flat CSS-in-JS declaration block to browser/native style syntax.
 * Preserve case in custom properties. Reject invalid nested declarations. */
static zx_value css_name(zx_value name) {
  if (u_length(name) > 1 && u_code(name, 0) == '-' && u_code(name, 1) == '-') {
    return name;
  }
  zx_value result = zxv_string("");
  for (size_t i = 0; i < u_length(name); ++i) {
    unsigned c = u_code(name, i);
    if (c >= 'A' && c <= 'Z') {
      result = m_add(result, "-");
      c += 'a' - 'A';
    }
    result = zxv_concat(result, zxv_char(c));
  }
  return result;
}

static int unitless(zx_value key) {
  return u_is(key, "opacity") || u_is(key, "flex") || u_is(key, "flex-shrink") ||
         u_is(key, "flex-grow") || u_is(key, "font-weight") || u_is(key, "order") ||
         u_is(key, "line-height") || u_is(key, "z-index") || u_is(key, "scale") ||
         u_is(key, "aspect-ratio") ||
         (u_length(key) > 1 && u_code(key, 0) == '-' && u_code(key, 1) == '-');
}

zx_value mui_declarations(zx_value style) {
  if (zxv_is_string(style)) {
    return style;
  }
  zx_value css = zxv_string("");
  if (!u_is_object(style)) {
    return css;
  }
  zx_value keys = zxv_keys(style);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value name = u_at(keys, i), value = zxv_get(style, name);
    if (u_is_null(value) || u_is_undefined(value)) {
      continue;
    }
    if (!zxv_is_number(value) && !zxv_is_string(value)) {
      mui_error("Styles require string or numeric property values");
    }
    zx_value key = css_name(name);
    css = m_join(m_add(m_join(css, key), ":"), value);
    if (zxv_is_number(value) && zxv_truth(value) && !unitless(key)) {
      css = m_add(css, "px");
    }
    css = m_add(css, ";");
  }
  return css;
}

zx_value mat_global_styles(zx_value props) {
  zx_value rules = u_get(props, "styles"), css = zxv_string("");
  if (zxv_is_string(rules)) {
    css = rules;
  } else if (u_is_object(rules)) {
    zx_value selectors = zxv_keys(rules);
    for (size_t i = 0; i < u_length(selectors); ++i) {
      zx_value selector = u_at(selectors, i);
      zx_value rule = mui_declarations(zxv_get(rules, selector));
      css = m_add(m_join(m_add(m_join(css, selector), "{"), rule), "}");
    }
  } else {
    mui_error("GlobalStyles requires a stylesheet or selector map");
  }
  return u_node("style", "", css);
}

zx_value mat_css_baseline(zx_value props) {
  (void)props;
  zx_value node = u_node("span", "mui-css-baseline", zxv_undefined());
  u_attr(node, "hidden", zxv_boolean(1));
  return node;
}

/* MUI emits its pre-hydration script only while rendering server HTML. ZX
 * views are mounted on a running client, where creating a script or writing
 * the default theme would overwrite the user's already initialized choice. */
zx_value mat_init_color_scheme_script(zx_value props) {
  (void)props;
  return zxv_null();
}
