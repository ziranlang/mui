#include "mui.h"
#include <math.h>

static zx_value record(zx_value v) {
  return u_is_object(v) ? v : zxv_object();
}

static void overlay(zx_value result, zx_value input) {
  if (!u_is_object(input)) {
    return;
  }
  zx_value keys = zxv_keys(input);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value k = u_at(keys, i), v = zxv_get(input, k);
    if (u_is(k, "__proto__")) {
      continue;
    }
    if (u_is_object(v) && u_is_object(zxv_get(result, k))) {
      zx_value child = zxv_object();
      overlay(child, zxv_get(result, k));
      overlay(child, v);
      v = child;
    }
    zxv_set(result, k, v);
  }
}

static zx_value dimension(zx_value state, zx_value key, int max) {
  zx_value value = zxv_get(u_get(state, "values"), key);
  if (!zxv_is_number(value)) {
    value = key;
  }
  if (max) {
    value = zxv_number(zxv_as_number(value) - u_num(state, "step") / 100);
  } else if (zxv_is_string(value)) {
    for (size_t i = 0; i < u_length(value); ++i) {
      unsigned c = u_code(value, i);
      if ((c < '0' || c > '9') && c != '.' && c != '-') {
        return value;
      }
    }
  }
  return m_join(value, u_get(state, "unit"));
}

static zx_value media(zx_value state, zx_value key, int max) {
  return m_add(m_join(zxv_string(max ? "@media (max-width:" : "@media (min-width:"),
                      dimension(state, key, max)),
               ")");
}

static zx_value up(zx_value state, zx_value args) {
  return media(state, u_at(args, 0), 0);
}

static zx_value down(zx_value state, zx_value args) {
  return media(state, u_at(args, 0), 1);
}

static zx_value range_query(zx_value state, zx_value low, zx_value high, int invert) {
  zx_value text =
      zxv_string(invert ? "@media not all and (min-width:" : "@media (min-width:");
  text = m_add(m_join(text, dimension(state, low, 0)), ") and (max-width:");
  return m_add(m_join(text, dimension(state, high, 1)), ")");
}

static zx_value between(zx_value state, zx_value args) {
  return range_query(state, u_at(args, 0), u_at(args, 1), 0);
}

static zx_value single(zx_value state, zx_value key, int invert) {
  zx_value keys = u_get(state, "keys");
  int index = (int)zxv_as_number(zxv_method1(keys, "indexOf", key));
  if (invert && index == 0) {
    return media(state, u_at(keys, 1), 0);
  }
  if (index + 1 >= (int)u_length(keys)) {
    return media(state, key, invert);
  }
  return range_query(state, key, u_at(keys, index + 1), invert);
}

static zx_value only(zx_value state, zx_value args) {
  return single(state, u_at(args, 0), 0);
}

static zx_value except(zx_value state, zx_value args) {
  return single(state, u_at(args, 0), 1);
}

zx_value unstable_createBreakpoints(zx_value options) {
  zx_value defaults =
      zxv_record("xs", zxv_number(0), "sm", zxv_number(600), "md", zxv_number(900),
                 "lg", zxv_number(1200), "xl", zxv_number(1536));
  zx_value input = m_optional(options, "values", defaults), keys = zxv_keys(input),
           values = zxv_object();
  for (size_t i = 1; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i);
    size_t j = i;
    while (j && zxv_as_number(zxv_get(input, u_at(keys, j - 1))) >
                    zxv_as_number(zxv_get(input, key))) {
      zxv_set(keys, zxv_number(j), u_at(keys, j - 1));
      --j;
    }
    zxv_set(keys, zxv_number(j), key);
  }
  zx_value unit = m_optional(options, "unit", zxv_string("px")), queries = zxv_array();
  zx_value state = zxv_record("values", values, "keys", keys, "unit", unit, "step",
                              m_optional(options, "step", zxv_number(5)));
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i);
    zxv_set(values, key, zxv_get(input, key));
    u_push(queries, media(state, key, 0));
  }
  zx_value result =
      zxv_record("keys", keys, "values", values, "up", zxv_bind(up, state), "down",
                 zxv_bind(down, state), "between", zxv_bind(between, state));
  u_set(result, "only", zxv_bind(only, state));
  u_set(result, "not", zxv_bind(except, state));
  u_set(result, "unit", unit);
  u_set(result, "internal_mediaKeys", queries);
  zx_value other = zxv_keys(options);
  for (size_t i = 0; i < u_length(other); ++i) {
    zx_value k = u_at(other, i);
    if (!u_is(k, "unit") && !u_is(k, "step") && !u_is(k, "values")) {
      zxv_set(result, k, zxv_get(options, k));
    }
  }
  return result;
}

static zx_value rem(zx_value state, zx_value args) {
  return u_pixels("",
                  u_at_number(args, 0) / u_num(state, "htmlFontSize") *
                      (u_num(state, "fontSize") / 14),
                  "rem");
}

static void variant(zx_value out, zx_value options, const char *key, const char *weight,
                    double size, double line, double spacing) {
  zx_value family = u_get(out, "fontFamily");
  zx_value font =
      zxv_record("fontFamily", family, "fontWeight", u_get(out, weight), "fontSize",
                 zxv_call1(u_get(out, "pxToRem"), zxv_number(size)), "lineHeight",
                 zxv_number(line));
  if (u_is(family, "\"Roboto\", \"Helvetica\", \"Arial\", sans-serif")) {
    u_set(font, "letterSpacing",
          u_pixels("", floor(spacing / size * 100000 + 0.5) / 100000, "em"));
  }
  if (u_is(zxv_string(key), "button") || u_is(zxv_string(key), "overline")) {
    u_set(font, "textTransform", zxv_string("uppercase"));
  }
  overlay(font, u_get(options, "allVariants"));
  overlay(font, u_get(options, key));
  u_set(out, key, font);
}

zx_value private_createTypography(zx_value palette, zx_value input) {
  zx_value options = record(u_is_function(input) ? zxv_call1(input, palette) : input);
  zx_value out =
      zxv_record("htmlFontSize", zxv_number(16), "fontFamily",
                 zxv_string("\"Roboto\", \"Helvetica\", \"Arial\", sans-serif"),
                 "fontSize", zxv_number(14));
  u_number(out, "fontWeightLight", 300);
  u_number(out, "fontWeightRegular", 400);
  u_number(out, "fontWeightMedium", 500);
  u_number(out, "fontWeightBold", 700);
  zx_value keys = zxv_keys(options);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value k = u_at(keys, i);
    if (!u_is(k, "allVariants")) {
      zxv_set(out, k, zxv_get(options, k));
    }
  }
  if (!u_is_function(u_get(out, "pxToRem"))) {
    u_set(out, "pxToRem",
          zxv_bind(rem, zxv_record("fontSize", u_get(out, "fontSize"), "htmlFontSize",
                                   u_get(out, "htmlFontSize"))));
  }
  variant(out, options, "h1", "fontWeightLight", 96, 1.167, -1.5);
  variant(out, options, "h2", "fontWeightLight", 60, 1.2, -0.5);
  variant(out, options, "h3", "fontWeightRegular", 48, 1.167, 0);
  variant(out, options, "h4", "fontWeightRegular", 34, 1.235, 0.25);
  variant(out, options, "h5", "fontWeightRegular", 24, 1.334, 0);
  variant(out, options, "h6", "fontWeightMedium", 20, 1.6, 0.15);
  variant(out, options, "subtitle1", "fontWeightRegular", 16, 1.75, 0.15);
  variant(out, options, "subtitle2", "fontWeightMedium", 14, 1.57, 0.1);
  variant(out, options, "body1", "fontWeightRegular", 16, 1.5, 0.15);
  variant(out, options, "body2", "fontWeightRegular", 14, 1.43, 0.15);
  variant(out, options, "button", "fontWeightMedium", 14, 1.75, 0.4);
  variant(out, options, "caption", "fontWeightRegular", 12, 1.66, 0.4);
  variant(out, options, "overline", "fontWeightRegular", 12, 2.66, 1);
  zx_value inherit = zxv_string("inherit"),
           font = zxv_record("fontFamily", inherit, "fontWeight", inherit, "fontSize",
                             inherit, "lineHeight", inherit, "letterSpacing", inherit);
  overlay(font, u_get(options, "inherit"));
  u_set(out, "inherit", font);
  return out;
}

static zx_value spacing(zx_value scale, zx_value args) {
  if (!u_length(args)) {
    args = zxv_list(zxv_number(1));
  }
  zx_value out = zxv_string("");
  for (size_t i = 0; i < u_length(args); ++i) {
    zx_value factor = u_at(args, i), value = factor;
    if (u_is_function(scale)) {
      value = zxv_call1(scale, factor);
    } else if (zxv_is_number(factor)) {
      double n = zxv_as_number(factor);
      if (zxv_is_array(scale)) {
        value = zxv_get(scale, zxv_number(fabs(n)));
        if (n < 0) {
          value = zxv_is_number(value) ? zxv_number(-zxv_as_number(value))
                                       : m_join(zxv_string("-"), value);
        }
      } else {
        value = zxv_number(n * zxv_as_number(scale));
      }
    }
    if (i) {
      out = m_add(out, " ");
    }
    out = m_join(out, value);
    if (zxv_is_number(value)) {
      out = m_add(out, "px");
    }
  }
  return out;
}

static zx_value gutters(zx_value state, zx_value args) {
  zx_value styles = record(u_at(args, 0)), query = u_get(state, "sm"),
           space = u_get(state, "spacing");
  zx_value small = zxv_call1(space, zxv_number(2)),
           large = zxv_call1(space, zxv_number(3));
  zx_value base = zxv_record("paddingLeft", small, "paddingRight", small),
           wide = zxv_record("paddingLeft", large, "paddingRight", large);
  overlay(base, styles);
  overlay(wide, zxv_get(styles, query));
  zxv_set(base, query, wide);
  return base;
}

static void migrate(zx_value components, zx_value source, const char *field) {
  if (!u_is_object(source)) {
    return;
  }
  zx_value keys = zxv_keys(source);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value k = u_at(keys, i), component = record(zxv_get(components, k));
    u_set(component, field, zxv_get(source, k));
    zxv_set(components, k, component);
  }
}

zx_value adaptV4Theme(zx_value input) {
  zx_value components = zxv_object(), result = zxv_object(), keys = zxv_keys(input);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i);
    if (!u_is(key, "defaultProps") && !u_is(key, "mixins") && !u_is(key, "overrides") &&
        !u_is(key, "palette") && !u_is(key, "props") && !u_is(key, "styleOverrides")) {
      zxv_set(result, key, zxv_get(input, key));
    }
  }
  migrate(components, u_get(input, "defaultProps"), "defaultProps");
  migrate(components, u_get(input, "props"), "defaultProps");
  migrate(components, u_get(input, "styleOverrides"), "styleOverrides");
  migrate(components, u_get(input, "overrides"), "styleOverrides");
  u_set(result, "components", components);
  zx_value space = zxv_bind(spacing, m_optional(input, "spacing", zxv_number(8))),
           bp = unstable_createBreakpoints(record(u_get(input, "breakpoints")));
  u_set(result, "spacing", space);
  zx_value ctx =
      zxv_record("spacing", space, "sm", zxv_call1(u_get(bp, "up"), zxv_string("sm")));
  zx_value mixins = zxv_record("gutters", zxv_bind(gutters, ctx));
  overlay(mixins, u_get(input, "mixins"));
  u_set(result, "mixins", mixins);
  zx_value old = record(u_get(input, "palette")),
           mode = m_optional(old, "mode", m_optional(old, "type", zxv_string("light")));
  zx_value hint = zxv_string(u_is(mode, "dark") ? "rgba(255, 255, 255, 0.5)"
                                                : "rgba(0, 0, 0, 0.38)");
  zx_value palette =
      zxv_record("text", zxv_record("hint", hint), "mode", mode, "type", mode);
  keys = zxv_keys(old);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i);
    if (!u_is(key, "type") && !u_is(key, "mode")) {
      zxv_set(palette, key, zxv_get(old, key));
    }
  }
  u_set(result, "palette", palette);
  return result;
}

static zx_value background(zx_value color) {
  return zxv_record("backgroundColor", color);
}

zx_value mui_scrollbar(zx_value options) {
  zx_value track, thumb, active;
  if (u_is_undefined(options)) {
    track = zxv_string("#2b2b2b");
    thumb = zxv_string("#6b6b6b");
    active = zxv_string("#959595");
  } else {
    track = u_get(options, "track");
    thumb = u_get(options, "thumb");
    active = u_get(options, "active");
  }
  zx_value result = zxv_record("scrollbarColor", m_join(m_add(thumb, " "), track));
  u_set(result, "&::-webkit-scrollbar, & *::-webkit-scrollbar", background(track));
  u_set(result, "&::-webkit-scrollbar-thumb, & *::-webkit-scrollbar-thumb",
        zxv_record("borderRadius", zxv_number(8), "backgroundColor", thumb, "minHeight",
                   zxv_number(24), "border", m_join(zxv_string("3px solid "), track)));
  u_set(result, "&::-webkit-scrollbar-thumb:focus, & *::-webkit-scrollbar-thumb:focus",
        background(active));
  u_set(result,
        "&::-webkit-scrollbar-thumb:active, & *::-webkit-scrollbar-thumb:active",
        background(active));
  u_set(result, "&::-webkit-scrollbar-thumb:hover, & *::-webkit-scrollbar-thumb:hover",
        background(active));
  u_set(result, "&::-webkit-scrollbar-corner, & *::-webkit-scrollbar-corner",
        background(track));
  return result;
}

static zx_value contrast(zx_value state, zx_value args) {
  zx_value white = zxv_string("#fff");
  double ratio = zxv_as_number(zxv_call2(u_get(state, "ratio"), u_at(args, 0), white));
  return ratio >= u_num(state, "threshold") ? white : zxv_string("rgba(0, 0, 0, 0.87)");
}

static zx_value augment(zx_value state, zx_value args) {
  zx_value config = u_at(args, 0), color = zxv_object();
  overlay(color, u_get(config, "color"));
  zx_value main = m_optional(
      color, "main", zxv_get(color, m_optional(config, "mainShade", zxv_number(500))));
  if (!zxv_is_string(main)) {
    mui_error("A palette color requires a main shade");
  }
  u_set(color, "main", main);
  zx_value offset = u_get(state, "offset");
  for (int i = 0; i < 2; ++i) {
    const char *key = i ? "dark" : "light";
    if (zxv_truth(u_get(color, key))) {
      continue;
    }
    zx_value shade =
        m_optional(config, i ? "darkShade" : "lightShade", zxv_number(i ? 700 : 300));
    zx_value value = zxv_get(color, shade);
    if (!zxv_truth(value)) {
      double amount = u_is_object(offset) ? u_num(offset, key)
                                          : zxv_as_number(offset) * (i ? 1.5 : 1);
      value = zxv_call2(u_get(state, key), main, zxv_number(amount));
    }
    u_set(color, key, value);
  }
  if (!zxv_truth(u_get(color, "contrastText"))) {
    u_set(color, "contrastText", contrast(state, zxv_list(main)));
  }
  return color;
}

static void palette_color(zx_value palette, zx_value state, zx_value colors,
                          const char *name, const char *swatch, int main, int light,
                          int dark) {
  zx_value input = u_get(palette, name);
  if (!u_is_object(input)) {
    zx_value shades = u_get(colors, swatch);
    input = zxv_record("main",
                       main ? zxv_get(shades, zxv_number(main)) : zxv_string("#ed6c02"),
                       "light", zxv_get(shades, zxv_number(light)), "dark",
                       zxv_get(shades, zxv_number(dark)));
  }
  zx_value config = zxv_record("color", input);
  if (u_is(zxv_string(name), "secondary")) {
    u_set(config, "mainShade", zxv_string("A400"));
    u_set(config, "lightShade", zxv_string("A200"));
    u_set(config, "darkShade", zxv_string("A700"));
  }
  u_set(palette, name, augment(state, zxv_list(config)));
}

static zx_value make_palette(zx_value input, zx_value lib) {
  zx_value mode = m_optional(input, "mode", zxv_string("light")),
           colors = u_get(lib, "colors");
  int dark = u_is(mode, "dark");
  zx_value bg = zxv_string(dark ? "#121212" : "#fff"),
           text = zxv_record(
               "primary", zxv_string(dark ? "#fff" : "rgba(0, 0, 0, 0.87)"),
               "secondary",
               zxv_string(dark ? "rgba(255, 255, 255, 0.7)" : "rgba(0, 0, 0, 0.6)"),
               "disabled",
               zxv_string(dark ? "rgba(255, 255, 255, 0.5)" : "rgba(0, 0, 0, 0.38)"));
  if (dark) {
    u_set(text, "icon", u_get(text, "disabled"));
  }
  zx_value palette = zxv_record("mode", mode, "text", text, "background",
                                zxv_record("paper", bg, "default", bg), "common",
                                u_get(colors, "common"), "grey", u_get(colors, "grey"));
  u_set(palette, "divider",
        zxv_string(dark ? "rgba(255, 255, 255, 0.12)" : "rgba(0, 0, 0, 0.12)"));
  u_number(palette, "contrastThreshold", 3);
  u_number(palette, "tonalOffset", 0.2);
  overlay(palette, input);
  zx_value state =
      zxv_record("ratio", u_get(lib, "ratio"), "light", u_get(lib, "lighten"), "dark",
                 u_get(lib, "darken"), "offset", u_get(palette, "tonalOffset"),
                 "threshold", u_get(palette, "contrastThreshold"));
  u_set(palette, "getContrastText", zxv_bind(contrast, state));
  u_set(palette, "augmentColor", zxv_bind(augment, state));
  palette_color(palette, state, colors, "primary", "blue", dark ? 200 : 700,
                dark ? 50 : 400, dark ? 400 : 800);
  palette_color(palette, state, colors, "secondary", "purple", dark ? 200 : 500,
                dark ? 50 : 300, dark ? 400 : 700);
  palette_color(palette, state, colors, "error", "red", dark ? 500 : 700,
                dark ? 300 : 400, dark ? 700 : 800);
  palette_color(palette, state, colors, "info", "lightBlue", dark ? 400 : 700,
                dark ? 300 : 500, dark ? 700 : 900);
  palette_color(palette, state, colors, "success", "green", dark ? 400 : 800,
                dark ? 300 : 500, dark ? 700 : 900);
  palette_color(palette, state, colors, "warning", "orange", dark ? 400 : 0,
                dark ? 300 : 500, dark ? 700 : 900);
  return palette;
}

zx_value mui_scheme(zx_value input, zx_value lib) {
  zx_value palette = make_palette(record(u_get(input, "palette")), lib);
  int dark = u_is(u_get(palette, "mode"), "dark");
  zx_value opacity = zxv_record("inputPlaceholder", zxv_number(dark ? 0.5 : 0.42),
                                "inputUnderline", zxv_number(dark ? 0.7 : 0.42),
                                "switchTrackDisabled", zxv_number(dark ? 0.2 : 0.12),
                                "switchTrack", zxv_number(dark ? 0.3 : 0.38));
  overlay(opacity, u_get(input, "opacity"));
  zx_value overlays = u_get(input, "overlays");
  if (!zxv_truth(overlays)) {
    overlays = zxv_array();
    if (dark) {
      u_push(overlays, zxv_string("none"));
      for (int i = 1; i <= 24; ++i) {
        zx_value alpha = zxv_call1(u_get(lib, "overlay"), zxv_number(i));
        zx_value stop = m_add(m_join(zxv_string("rgba(255 255 255 / "), alpha), ")");
        u_push(overlays,
               m_add(m_join(m_add(m_join(zxv_string("linear-gradient("), stop), ", "),
                            stop),
                     ")"));
      }
    }
  }
  zx_value result = zxv_object();
  overlay(result, input);
  u_set(result, "palette", palette);
  u_set(result, "opacity", opacity);
  u_set(result, "overlays", overlays);
  return result;
}

static zx_value variable(zx_value prefix, zx_value key, zx_value value) {
  zx_value text = m_join(zxv_string("var(--"), prefix);
  if (u_length(prefix)) {
    text = m_add(text, "-");
  }
  text = m_join(text, key);
  if (!u_is_undefined(value)) {
    text = m_join(m_add(text, ", "), value);
  }
  return m_add(text, ")");
}

static zx_value get_var(zx_value prefix, zx_value args) {
  zx_value value = zxv_undefined();
  for (size_t i = u_length(args); i > 0; --i) {
    zx_value name = u_at(args, i - 1);
    if (i > 1 && (!zxv_is_string(name) || u_code(name, 0) == '#' ||
                  (u_code(name, 0) >= '0' && u_code(name, 0) <= '9'))) {
      value = name;
    } else {
      value = variable(prefix, name, value);
    }
  }
  return value;
}

static zx_value css_spacing(zx_value token, zx_value args) {
  if (!u_length(args)) {
    return token;
  }
  zx_value result = zxv_string("");
  for (size_t i = 0; i < u_length(args); ++i) {
    zx_value n = u_at(args, i);
    if (i) {
      result = m_add(result, " ");
    }
    if (zxv_is_string(n)) {
      result = m_join(result, n);
    } else if (!zxv_truth(n)) {
      result = m_add(result, "0px");
    } else if (zxv_as_number(n) == 1) {
      result = m_join(result, token);
    } else {
      result =
          m_add(m_join(m_add(m_join(m_add(result, "calc("), n), " * "), token), ")");
    }
  }
  return result;
}

static zx_value variables(zx_value prefix, zx_value path, zx_value source) {
  zx_value result = zxv_object(), keys = zxv_keys(source);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i), v = zxv_get(source, key),
             name = m_join(m_add(path, "-"), key);
    if (u_is_object(v)) {
      zxv_set(result, key, variables(prefix, name, v));
    } else if (zxv_is_string(v) || zxv_is_number(v)) {
      if (zxv_is_number(v) && u_is(key, "borderRadius")) {
        v = m_add(v, "px");
      }
      zxv_set(result, key, variable(prefix, name, v));
    }
  }
  return result;
}

zx_value mui_material_theme(zx_value args, zx_value lib, int vars, int strict) {
  zx_value input = record(u_at(args, 0)), result = zxv_object();
  if (strict) {
    u_set(result, "unstable_strictMode", zxv_boolean(1));
  }
  u_set(result, "shape", zxv_record("borderRadius", zxv_number(4)));
  u_set(result, "components", zxv_object());
  u_set(result, "direction", zxv_string("ltr"));
  zx_value z = zxv_object();
  u_number(z, "mobileStepper", 1000);
  u_number(z, "fab", 1050);
  u_number(z, "speedDial", 1050);
  u_number(z, "appBar", 1100);
  u_number(z, "drawer", 1200);
  u_number(z, "modal", 1300);
  u_number(z, "snackbar", 1400);
  u_number(z, "tooltip", 1500);
  u_set(result, "zIndex", z);
  overlay(result, input);
  zx_value bp = unstable_createBreakpoints(record(u_get(input, "breakpoints")));
  u_set(result, "breakpoints", bp);
  u_set(result, "mixins",
        zxv_call2(u_get(lib, "mixins"), bp, record(u_get(input, "mixins"))));
  zx_value space = zxv_bind(spacing, m_optional(input, "spacing", zxv_number(8)));
  u_set(result, "spacing", space);
  zx_value palette = make_palette(record(u_get(input, "palette")), lib);
  zx_value css = u_get(input, "cssVariables");
  if (vars || zxv_truth(css)) {
    zx_value prefix = m_optional(record(css), "cssVarPrefix",
                                 m_optional(input, "cssVarPrefix", zxv_string("mui")));
    zx_value mode = m_optional(input, "defaultColorScheme", u_get(palette, "mode")),
             schemes = record(u_get(input, "colorSchemes")), built = zxv_object(),
             names = zxv_keys(schemes);
    if (!zxv_truth(zxv_get(schemes, mode))) {
      u_push(names, mode);
    }
    for (size_t i = 0; i < u_length(names); ++i) {
      zx_value key = u_at(names, i), config = zxv_get(schemes, key);
      if (zxv_equal(config, zxv_boolean(0))) {
        continue;
      }
      zx_value entry = zxv_record("palette", zxv_record("mode", key));
      overlay(entry, config);
      if (zxv_equal(mode, key) && u_is_object(u_get(input, "palette"))) {
        overlay(u_get(entry, "palette"), u_get(input, "palette"));
      }
      zxv_set(built, key, mui_scheme(entry, lib));
    }
    zx_value selected = zxv_get(built, mode);
    palette = u_get(selected, "palette");
    u_set(result, "colorSchemes", built);
    u_set(result, "defaultColorScheme", mode);
    u_set(result, "cssVarPrefix", prefix);
    u_set(result, "getCssVar", zxv_bind(get_var, prefix));
    u_set(result, "opacity", u_get(selected, "opacity"));
    u_set(result, "overlays", u_get(selected, "overlays"));
    zx_value token =
        variable(prefix, zxv_string("spacing"), zxv_call1(space, zxv_number(1)));
    u_set(result, "spacing", zxv_bind(css_spacing, token));
    u_set(result, "vars",
          zxv_record(
              "palette", variables(prefix, zxv_string("palette"), palette), "shape",
              variables(prefix, zxv_string("shape"), u_get(result, "shape")), "spacing",
              token, "zIndex", variables(prefix, zxv_string("zIndex"), z)));
  }
  u_set(result, "palette", palette);
  zx_value typography = zxv_object();
  overlay(typography, u_get(input, "typography"));
  overlay(typography, private_createTypography(palette, u_get(input, "typography")));
  u_set(result, "typography", typography);
  u_set(result, "transitions",
        zxv_call1(u_get(lib, "transitions"), record(u_get(input, "transitions"))));
  u_set(result, "alpha", u_get(lib, "alpha"));
  u_set(result, "darken", u_get(lib, "darken"));
  u_set(result, "lighten", u_get(lib, "lighten"));
  for (size_t i = 1; i < u_length(args); ++i) {
    overlay(result, u_at(args, i));
  }
  return result;
}

zx_value mui_responsive_fonts(zx_value theme, zx_value input, zx_value number,
                              zx_value unit) {
  zx_value opts = record(input), result = zxv_object(), typography = zxv_object();
  overlay(result, theme);
  overlay(typography, u_get(theme, "typography"));
  u_set(result, "typography", typography);
  zx_value widths = u_get(u_get(theme, "breakpoints"), "values");
  zx_value keys =
      m_optional(opts, "breakpoints",
                 zxv_list(zxv_string("sm"), zxv_string("md"), zxv_string("lg")));
  zx_value variants = m_optional(
      opts, "variants",
      zxv_list(zxv_string("h1"), zxv_string("h2"), zxv_string("h3"), zxv_string("h4"),
               zxv_string("h5"), zxv_string("h6"), zxv_string("subtitle1"),
               zxv_string("subtitle2"), zxv_string("body1"), zxv_string("body2"),
               zxv_string("caption"), zxv_string("button"), zxv_string("overline")));
  double html = u_num(typography, "htmlFontSize"),
         factor = zxv_as_number(m_optional(opts, "factor", zxv_number(2)));
  size_t count = u_length(keys);
  double max_width = count ? zxv_as_number(zxv_get(widths, u_at(keys, count - 1))) : 0;
  for (size_t i = 0; i < u_length(variants); ++i) {
    zx_value name = u_at(variants, i), style = zxv_get(typography, name);
    if (!u_is_object(style)) {
      continue;
    }
    zx_value size = u_get(style, "fontSize"), suffix = zxv_call1(unit, size);
    double max = zxv_as_number(zxv_call1(number, size));
    if (!u_is(suffix, "rem") && !u_is(suffix, "em")) {
      max = round(max / html * 100000) / 100000;
    }
    if (max <= 1) {
      continue;
    }
    double min = 1 + (max - 1) / factor;
    zx_value line = u_get(style, "lineHeight");
    int align = !zxv_truth(u_get(opts, "disableAlign"));
    if (align && zxv_truth(zxv_call1(unit, line))) {
      mui_error("Minified MUI error #6; visit https://mui.com/production-error/?code=6 "
                "for the full message.");
    }
    zx_value out = zxv_object();
    overlay(out, style);
    u_set(out, "fontSize", u_pixels("", min, "rem"));
    zxv_set(typography, name, out);
    for (size_t j = 0; j < count; ++j) {
      double width = zxv_as_number(zxv_get(widths, u_at(keys, j)));
      double value = max;
      if (j + 1 < count) {
        value = min + (max - min) / max_width * width;
        if (align) {
          double grid = 4 / (zxv_as_number(zxv_call1(number, line)) * html);
          value = round(value / grid) * grid;
        }
      }
      zxv_set(
          out, u_pixels("@media (min-width:", width, "px)"),
          zxv_record("fontSize", u_pixels("", round(value * 10000) / 10000, "rem")));
    }
  }
  return result;
}

zx_value private_applyChildrenFocusVisible(zx_value color) {
  return zxv_record("--_focusVisible-shadow", color);
}

static zx_value shallow(zx_value input) {
  zx_value out = zxv_object();
  overlay(out, input);
  return out;
}

zx_value mui_contrast_rules(zx_value input, zx_value rules) {
  zx_value theme = shallow(input), components = shallow(u_get(input, "components"));
  u_set(theme, "components", components);
  for (size_t i = 0; i < u_length(rules); ++i) {
    zx_value rule = u_at(rules, i), name = u_at(rule, 0), slot = u_at(rule, 1),
             component = shallow(zxv_get(components, name)),
             styles = shallow(u_get(component, "styleOverrides"));
    zxv_set(styles, slot, zxv_list(zxv_get(styles, slot), u_at(rule, 2)));
    u_set(component, "styleOverrides", styles);
    zxv_set(components, name, component);
  }
  return theme;
}
