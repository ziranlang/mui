#include "material.h"
#include <stdint.h>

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

/* Emotion uses MurmurHash2 on the low byte of each UTF-16 code unit. */
static zx_value style_id(zx_value text) {
  const uint32_t m = 0x5bd1e995;
  uint32_t h = 0, word = 0;
  size_t length = u_length(text);
  for (size_t i = 0; i < length; ++i) {
    word |= ((uint32_t)u_code(text, i) & 255) << (8 * (i % 4));
    if (i % 4 == 3) {
      word *= m;
      word ^= word >> 24;
      h = h * m ^ word * m;
      word = 0;
    }
  }
  if (length % 4) {
    h = (h ^ word) * m;
  }
  h = (h ^ (h >> 13)) * m;
  h ^= h >> 15;
  char id[9] = {0};
  int pos = 8;
  do {
    id[--pos] = "0123456789abcdefghijklmnopqrstuvwxyz"[h % 36];
    h /= 36;
  } while (h);
  return zxv_string(id + pos);
}

static zx_value style_text(zx_value input) {
  if (zxv_is_string(input)) {
    return input;
  }
  zx_value out = zxv_string("");
  if (zxv_is_array(input)) {
    for (size_t i = 0; i < u_length(input); ++i) {
      out = m_add(m_join(out, style_text(u_at(input, i))), ";");
    }
    return out;
  }
  if (!u_is_object(input)) {
    return out;
  }
  if (zxv_is_string(u_get(input, "styles"))) {
    return m_add(u_get(input, "styles"), ";");
  }
  zx_value keys = zxv_keys(input);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i), v = zxv_get(input, key);
    if (u_is_object(v)) {
      out = m_add(m_join(m_add(m_join(out, key), "{"), style_text(v)), "}");
    } else if (zxv_is_string(v) || zxv_is_number(v)) {
      zx_value one = zxv_object();
      zxv_set(one, key, v);
      out = m_join(out, mui_declarations(one));
    }
  }
  return out;
}

static zx_value animation_string(zx_value text, zx_value args) {
  (void)args;
  return text;
}

zx_value mui_serialize(zx_value args, int animation) {
  zx_value styles = zxv_string("");
  for (size_t i = 0; i < u_length(args); ++i) {
    styles = m_join(styles, style_text(u_at(args, i)));
  }
  zx_value name = style_id(styles);
  if (!animation) {
    return zxv_record("name", name, "styles", styles, "next", zxv_undefined());
  }
  name = m_join(zxv_string("animation-"), name);
  styles =
      m_add(m_join(m_add(m_join(zxv_string("@keyframes "), name), "{"), styles), "}");
  zx_value text =
      m_add(m_join(m_add(m_join(zxv_string("_EMO_"), name), "_"), styles), "_EMO_");
  return zxv_record("name", name, "styles", styles, "anim", zxv_number(1), "toString",
                    zxv_bind(animation_string, text));
}

static zx_value memo_styles(zx_value state, zx_value args) {
  zx_value theme = u_get(u_at(args, 0), "theme"), last = u_get(state, "result");
  if (!u_is_undefined(last) && zxv_equal(theme, u_get(state, "theme"))) {
    return last;
  }
  zx_value input = zxv_call1(u_get(state, "style"), zxv_record("theme", theme)),
           style = zxv_object(), keys = zxv_keys(input);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i);
    if (!u_is(key, "variants")) {
      zxv_set(style, key, zxv_get(input, key));
    }
  }
  zx_value variants = u_get(input, "variants");
  if (zxv_is_array(variants)) {
    for (size_t i = 0; i < u_length(variants); ++i) {
      zx_value v = u_at(variants, i), item = u_get(v, "style");
      if (!u_is_function(item)) {
        u_set(v, "style", mui_serialize(zxv_list(item), 0));
      }
    }
  }
  zx_value result =
      zxv_record("variants", variants, "style", mui_serialize(zxv_list(style), 0),
                 "isProcessed", zxv_boolean(1));
  u_set(state, "theme", theme);
  u_set(state, "result", result);
  return result;
}

zx_value unstable_memoTheme(zx_value style) {
  return zxv_bind(memo_styles, zxv_record("style", style));
}

static void assign_style(zx_value out, zx_value source) {
  if (!u_is_object(source)) {
    return;
  }
  zx_value keys = zxv_keys(source);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i);
    zxv_set(out, key, zxv_get(source, key));
  }
}

zx_value mui_styled_node(zx_value target, zx_value options, zx_value rules,
                         zx_value props, zx_value theme, zx_value engine) {
  zx_value input = zxv_object(), attrs = zxv_object(), keys = zxv_keys(props),
           filter = u_get(options, "shouldForwardProp");
  assign_style(input, props);
  u_set(input, "theme", m_optional(props, "theme", theme));
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i);
    if (u_is(key, "as") || u_is(key, "sx") || u_is(key, "ownerState") ||
        u_is(key, "theme")) {
      continue;
    }
    if (u_is_function(filter) && !zxv_truth(zxv_call1(filter, key))) {
      continue;
    }
    zxv_set(attrs, key, zxv_get(props, key));
  }
  zx_value text = zxv_string("");
  for (size_t i = 0; i < u_length(rules); ++i) {
    zx_value rule = u_at(rules, i);
    if (u_is_function(rule)) {
      rule = zxv_call1(rule, input);
    }
    if (u_is_object(rule) && zxv_truth(u_get(rule, "isProcessed"))) {
      rule = u_get(rule, "style");
    }
    text = m_join(text, style_text(rule));
  }
  zx_value sx = u_get(props, "sx");
  if (u_is_function(sx)) {
    sx = zxv_call1(sx, theme);
  }
  if (!zxv_truth(u_get(options, "skipSx"))) {
    text = m_join(text, style_text(sx));
  }
  zx_value cls =
      m_join(zxv_string(zxv_truth(u_get(engine, "enableCssLayer")) ? "mui-" : "css-"),
             style_id(text));
  zx_value sheet = m_add(m_join(m_add(m_join(zxv_string("."), cls), "{"), text), "}");
  if (zxv_truth(u_get(engine, "enableCssLayer"))) {
    sheet = m_add(m_join(zxv_string("@layer mui {"), sheet), "}");
  }
  zx_value extra = u_get(props, "className");
  if (zxv_truth(extra)) {
    cls = m_join(m_add(extra, " "), cls);
  }
  u_set(attrs, "className", cls);
  zx_value tag = m_optional(props, "as", target);
  zx_value child = u_is_function(tag) ? zxv_call1(tag, attrs)
                                      : u_element(tag, attrs, material_children(props));
  return zxv_list(u_node("style", "", sheet), child);
}
