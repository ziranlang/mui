#include "native.h"

static int finite_range(double value, double min, double max) {
  return isfinite(value) && value >= min && value <= max;
}

ZxValue mui_theme(UiScope *s, ZxValue options) {
  static const char *palettes[] = {"primary", "secondary", "error",
                                   "warning", "info",      "success"};
  static const char *variants[] = {"h1",     "h2",        "h3",        "h4",    "h5",
                                   "h6",     "subtitle1", "subtitle2", "body1", "body2",
                                   "button", "caption",   "overline"};
  int dark = u_is(u_get(s, options, "mode"), "dark");
  ZxValue style = u_text(s, ""), palette = u_get(s, options, "palette");
  for (size_t i = 0; i < 6; i++) {
    ZxValue value = zx_truth(palette) ? u_get(s, palette, palettes[i]) : zx_void();
    if (value.type == ZX_VOID) {
      continue;
    }
    ZxValue p = mui_palette(s, value, dark);
    if (p.type == ZX_VOID) {
      return zx_void();
    }
    const char *keys[] = {"main",      "light",       "dark",  "contrast",
                          "container", "onContainer", "hover", "pressed"};
    const char *tokens[] = {"main",      "light",        "dark",  "contrast",
                            "container", "on-container", "hover", "pressed"};
    for (size_t j = 0; j < 8; j++) {
      char name[64];
      snprintf(name, sizeof name, "%s-%s", palettes[i], tokens[j]);
      m_token(s, &style, name, u_get(s, p, keys[j]));
    }
  }
  ZxValue spacing = m_optional(s, options, "spacing", zx_number(8));
  if (!finite_range(spacing.number, 0, 128)) {
    return zx_void();
  }
  if (u_get(s, options, "spacing").type != ZX_VOID) {
    for (int i = 0; i <= 12; i++) {
      char name[32];
      snprintf(name, sizeof name, "space-%d", i);
      m_pixels_token(s, &style, name, spacing.number * i);
    }
  }
  ZxValue radius = u_get(s, options, "radius");
  if (radius.type != ZX_VOID) {
    if (!finite_range(radius.number, 0, 63)) {
      return zx_void();
    }
    m_pixels_token(s, &style, "radius", radius.number);
    m_pixels_token(s, &style, "radius-card", radius.number * 3);
    m_pixels_token(s, &style, "radius-dialog", radius.number * 4);
  }
  ZxValue button = u_get(s, options, "buttonRadius");
  if (button.type != ZX_VOID) {
    if (!finite_range(button.number, 0, 255)) {
      return zx_void();
    }
    m_pixels_token(s, &style, "radius-button", button.number);
  }
  ZxValue typography = u_get(s, options, "typography");
  for (size_t i = 0; i < 13; i++) {
    ZxValue type = zx_truth(typography) ? u_get(s, typography, variants[i]) : zx_void();
    if (!zx_truth(type)) {
      continue;
    }
    const char *keys[] = {"size", "weight", "lineHeight", "letterSpacing"};
    const char *tokens[] = {"size", "weight", "line-height", "letter-spacing"};
    double min[] = {1, 100, 0, -32}, max[] = {255, 900, 20, 64};
    for (size_t j = 0; j < 4; j++) {
      ZxValue n = u_get(s, type, keys[j]);
      if (n.type == ZX_VOID) {
        continue;
      }
      if (!finite_range(n.number, min[j], max[j]) ||
          (j == 1 && fmod(n.number, 10) != 0)) {
        return zx_void();
      }
      char name[64];
      snprintf(name, sizeof name, "%s-%s", variants[i], tokens[j]);
      if (j == 0 || j == 3) {
        m_pixels_token(s, &style, name, n.number);
      } else {
        m_token(s, &style, name, m_text(s, n));
      }
    }
  }
  ZxValue result = u_object(s);
  const char *density = u_is(u_get(s, options, "density"), "compact") ? " mui-compact"
                        : u_is(u_get(s, options, "density"), "comfortable")
                            ? " mui-comfortable"
                            : "";
  u_set(s, result, "className",
        m_add(s, u_text(s, dark ? "mui mui-dark" : "mui mui-light"), density));
  u_set(s, result, "style", style);
  u_set(s, result, "spacing", spacing);
  return result;
}

static UI_NATIVE(create_theme) {
  UI_SCOPE;
  UI_RETURN(mui_theme(s, count && args[0].type != ZX_VOID ? args[0] : u_object(s)));
}

static UI_NATIVE(theme_spacing) {
  UI_SCOPE;
  ZxValue result = u_text(s, "");
  double unit = u_num(s, m_argument(args, count, 0), "spacing");
  for (size_t i = 1; i < count && i <= 4; i++) {
    if (args[i].type == ZX_VOID) {
      break;
    }
    if (!finite_range(args[i].number, -128, 128)) {
      UI_RETURN(u_text(s, ""));
    }
    result = m_add(s,
                   m_join(s, i > 1 ? m_add(s, result, " ") : result,
                          m_text(s, zx_number(args[i].number * unit))),
                   "px");
  }
  UI_RETURN(result);
}

void mui_theme_register(ZxRuntime *r) {
  zx_register_native(r, "mui.createTheme", create_theme);
  zx_register_native(r, "mui.spacing", theme_spacing);
}
