#include "mui.h"

static int finite_range(double value, double min, double max) {
  return u_is_finite(value) && value >= min && value <= max;
}

zx_value mui_theme(zx_value options) {
  static const char *palettes[] = {"primary", "secondary", "error",
                                   "warning", "info",      "success"};
  static const char *variants[] = {"h1",     "h2",        "h3",        "h4",    "h5",
                                   "h6",     "subtitle1", "subtitle2", "body1", "body2",
                                   "button", "caption",   "overline"};
  int dark = u_is(u_get(options, "mode"), "dark");
  zx_value style = zxv_string(""), palette = u_get(options, "palette");
  for (size_t i = 0; i < 6; i++) {
    zx_value value = zxv_truth(palette) ? u_get(palette, palettes[i]) : zxv_undefined();
    if (u_is_undefined(value)) {
      continue;
    }
    zx_value p = mui_palette(value, dark);
    if (u_is_undefined(p)) {
      return zxv_undefined();
    }
    const char *keys[] = {"main",      "light",       "dark",  "contrast",
                          "container", "onContainer", "hover", "pressed"};
    const char *tokens[] = {"main",      "light",        "dark",  "contrast",
                            "container", "on-container", "hover", "pressed"};
    for (size_t j = 0; j < 8; j++) {
      zx_value name = m_add(m_add(zxv_string(palettes[i]), "-"), tokens[j]);
      m_named_token(&style, name, u_get(p, keys[j]));
    }
  }
  zx_value spacing = m_optional(options, "spacing", zxv_number(8));
  if (!finite_range(u_value_number(spacing), 0, 128)) {
    return zxv_undefined();
  }
  if (!u_is_undefined(u_get(options, "spacing"))) {
    for (int i = 0; i <= 12; i++) {
      zx_value name = m_join(zxv_string("space-"), zxv_number(i));
      m_named_token(&style, name, m_pixels(u_value_number(spacing) * i));
    }
  }
  zx_value radius = u_get(options, "radius");
  if (!u_is_undefined(radius)) {
    if (!finite_range(u_value_number(radius), 0, 63)) {
      return zxv_undefined();
    }
    m_pixels_token(&style, "radius", u_value_number(radius));
    m_pixels_token(&style, "radius-card", u_value_number(radius) * 3);
    m_pixels_token(&style, "radius-dialog", u_value_number(radius) * 4);
  }
  zx_value button = u_get(options, "buttonRadius");
  if (!u_is_undefined(button)) {
    if (!finite_range(u_value_number(button), 0, 255)) {
      return zxv_undefined();
    }
    m_pixels_token(&style, "radius-button", u_value_number(button));
  }
  zx_value typography = u_get(options, "typography");
  for (size_t i = 0; i < 13; i++) {
    zx_value type =
        zxv_truth(typography) ? u_get(typography, variants[i]) : zxv_undefined();
    if (!zxv_truth(type)) {
      continue;
    }
    const char *keys[] = {"size", "weight", "lineHeight", "letterSpacing"};
    const char *tokens[] = {"size", "weight", "line-height", "letter-spacing"};
    double min[] = {1, 100, 0, -32}, max[] = {255, 900, 20, 64};
    for (size_t j = 0; j < 4; j++) {
      zx_value n = u_get(type, keys[j]);
      if (u_is_undefined(n)) {
        continue;
      }
      if (!finite_range(u_value_number(n), min[j], max[j]) ||
          (j == 1 && fmod(u_value_number(n), 10) != 0)) {
        return zxv_undefined();
      }
      zx_value name = m_add(m_add(zxv_string(variants[i]), "-"), tokens[j]);
      if (j == 0 || j == 3) {
        m_named_token(&style, name, m_pixels(u_value_number(n)));
      } else {
        m_named_token(&style, name, zxv_to_string(n));
      }
    }
    zx_value transform = u_get(type, "textTransform");
    if (i == 10 && !u_is_undefined(transform)) {
      if (!u_is(transform, "none") && !u_is(transform, "uppercase") &&
          !u_is(transform, "lowercase") && !u_is(transform, "capitalize")) {
        return zxv_undefined();
      }
      m_named_token(&style, zxv_string("button-transform"), transform);
    }
  }
  zx_value result = zxv_object();
  const char *density = u_is(u_get(options, "density"), "compact") ? " mui-compact"
                        : u_is(u_get(options, "density"), "comfortable")
                            ? " mui-comfortable"
                            : "";
  u_set(result, "className",
        m_add(zxv_string(dark ? "mui mui-dark" : "mui mui-light"), density));
  u_set(result, "style", style);
  u_set(result, "spacing", spacing);
  return result;
}

zx_value mui_create_theme(zx_value options) {
  return mui_theme(m_default(options, zxv_object()));
}

zx_value mui_spacing(zx_value theme, zx_value a, zx_value b, zx_value c, zx_value d) {
  zx_value result = zxv_string("");
  double unit = u_num(theme, "spacing");
  zx_value factors[] = {a, b, c, d};
  for (size_t i = 0; i < 4; i++) {
    if (u_is_undefined(factors[i])) {
      break;
    }
    double factor = u_value_number(factors[i]);
    if (!finite_range(factor, -128, 128)) {
      return zxv_string("");
    }
    if (i > 0) {
      result = m_add(result, " ");
    }
    result = m_join(result, m_pixels(factor * unit));
  }
  return result;
}
