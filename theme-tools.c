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
