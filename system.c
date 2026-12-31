#include "mui.h"
#include <math.h>

static zx_value font_family(zx_value value) {
  if (!zxv_is_string(value)) {
    mui_error("mui: fontFamily must be a string");
  }
  zx_value result = zxv_string("");
  for (size_t i = 0; i < u_length(value); i++) {
    unsigned c = u_code(value, i);
    if (c != ';' && c != '{' && c != '}') {
      result = zxv_concat(result, zxv_char(c));
    }
  }
  return result;
}

static zx_value from_system(zx_value system, zx_value options) {
  zx_value base_options = zxv_object();
  const char *keys[] = {"palette",      "spacing", "radius",
                        "buttonRadius", "density", "typography"};
  for (size_t i = 0; i < 6; i++) {
    u_set(base_options, keys[i], u_get(options, keys[i]));
  }
  zx_value mode = u_get(options, "mode");
  u_set(base_options, "mode", u_is_undefined(mode) ? u_get(system, "mode") : mode);
  zx_value base = mui_theme(base_options);
  if (u_is_undefined(base) || !u_is_undefined(mode)) {
    return base;
  }
  zx_value c = u_get(system, "colors"), m = u_get(system, "metrics"),
           style = zxv_string("");
  int contrast = zxv_truth(u_get(system, "highContrast"));
  // Browser system colors often collapse the entire palette to black, white
  // and ButtonFace. Keep the Material surface hierarchy in normal contrast.
  int platform_colors = contrast || !u_is(u_get(system, "source"), "browser");
  int gtk = u_is(u_get(system, "source"), "gtk");
  zx_value text = u_get(c, "text"), surface = u_get(c, "surface");
  zx_value container =
      gtk ? mui_mix_color(text, surface, 0.94) : u_get(c, "surfaceContainer");
  zx_value divider =
      gtk ? mui_mix_color(text, surface, contrast ? 0 : 0.75) : u_get(c, "border");
  zx_value outline = u_get(c, "border");
  if (gtk) {
    double amount = contrast ? 0 : 0.5;
    for (;;) {
      outline = mui_mix_color(text, surface, amount);
      if (amount <= 0 || (mui_contrast_ratio(outline, surface) >= 3 &&
                          mui_contrast_ratio(outline, container) >= 3)) {
        break;
      }
      amount = u_max(0, amount - 0.05);
    }
  }
  if (platform_colors) {
    const char *background_keys[] = {"window", "surface", "surfaceContainer",
                                     "surfaceRaised"};
    const char *background_tokens[] = {"background", "surface", "surface-container",
                                       "surface-raised"};
    for (size_t i = 0; i < 4; i++) {
      m_token(&style, background_tokens[i],
              i == 2 ? container : u_get(c, background_keys[i]));
    }
  }
  m_pixels_token(&style, "platform-button-height", u_num(m, "buttonHeight"));
  m_pixels_token(&style, "platform-field-height", u_num(m, "fieldHeight"));
  if (!u_is_undefined(u_get(m, "switchWidth"))) {
    m_pixels_token(&style, "platform-switch-width", u_num(m, "switchWidth"));
    m_pixels_token(&style, "platform-switch-height", u_num(m, "switchHeight"));
  }
  const char *padding_keys[] = {"buttonPaddingY", "buttonPaddingX", "fieldPaddingY",
                                "fieldPaddingX"};
  const char *padding_tokens[] = {"platform-button-padding", "platform-field-padding"};
  for (size_t i = 0; i < 2; i++) {
    /* The theme's own padding reaches to the edge, over the 1px border. */
    double vertical = u_num(m, padding_keys[i * 2]) - 1,
           horizontal = u_num(m, padding_keys[i * 2 + 1]) - 1;
    zx_value padding =
        m_add(zxv_to_string(zxv_number(vertical > 0 ? vertical : 0)), "px ");
    padding = m_add(m_join(padding, zxv_number(horizontal > 0 ? horizontal : 0)), "px");
    m_token(&style, padding_tokens[i], padding);
  }
  if (platform_colors) {
    m_token(&style, "text", u_get(c, "text"));
    m_token(&style, "text-secondary",
            contrast ? u_get(c, "text")
                     : mui_mix_color(u_get(c, "text"), u_get(c, "window"), 0.25));
    m_token(&style, "text-disabled", u_get(c, "disabledText"));
    if (!u_is_undefined(u_get(c, "placeholder"))) {
      m_token(&style, "placeholder", u_get(c, "placeholder"));
    }
    const char *semantic_keys[] = {"field",  "fieldText", "surfaceText",  "border",
                                   "border", "selection", "selectionText"};
    const char *semantic_tokens[] = {"field",   "field-text", "surface-text", "divider",
                                     "outline", "selected",   "on-selected"};
    for (size_t i = 0; i < 7; i++) {
      m_token(&style, semantic_tokens[i],
              i == 3   ? divider
              : i == 4 ? outline
                       : u_get(c, semantic_keys[i]));
    }
    m_token(&style, "hover",
            mui_mix_color(u_get(c, "text"), u_get(c, "surface"), 0.92));
    m_token(&style, "pressed",
            mui_mix_color(u_get(c, "text"), u_get(c, "surface"), 0.84));
    m_token(&style, "disabled", u_get(c, "surface"));
    m_token(&style, "on-disabled", u_get(c, "disabledText"));
  }
  m_token(&style, "font-family", font_family(u_get(system, "fontFamily")));
  m_pixels_token(&style, "font-size", u_num(system, "fontSize"));
  m_token(&style, "font-weight", zxv_to_string(u_get(system, "fontWeight")));
  m_token(&style, "focus-width", zxv_string(contrast ? "3px" : "2px"));
  int reduced_motion = zxv_truth(u_get(system, "reducedMotion"));
  m_token(&style, "motion-duration", zxv_string(reduced_motion ? "0ms" : "150ms"));
  double font_size = u_num(system, "fontSize");
  const int font_sizes[] = {11, 12, 13, 14, 15, 16, 18, 20, 22, 24, 28, 48};
  for (size_t i = 0; i < 12; i++) {
    zx_value name = m_join(zxv_string("font-"), zxv_number(font_sizes[i]));
    m_named_token(&style, name, m_pixels((font_sizes[i] * font_size) / 14));
  }
  const char *names[] = {"h1",     "h2",        "h3",        "h4",    "h5",
                         "h6",     "subtitle1", "subtitle2", "body1", "body2",
                         "button", "caption",   "overline"};
  const int sizes[] = {96, 60, 48, 34, 24, 20, 16, 14, 16, 14, 14, 12, 12};
  for (size_t i = 0; i < 13; i++) {
    zx_value name = m_add(zxv_string(names[i]), "-size");
    m_named_token(&style, name, m_pixels((sizes[i] * font_size) / 14));
  }
  zx_value palette = u_get(options, "palette");
  if (platform_colors &&
      (!zxv_truth(palette) || u_is_undefined(u_get(palette, "primary")))) {
    zx_value accent = u_get(c, "accent"), text = u_get(c, "accentText");
    zx_value on_accent =
        mui_contrast_ratio(accent, text) >= 3 ? text : mui_text_on(accent);
    m_token(&style, "primary-main", accent);
    m_token(&style, "primary-light", mui_mix_color(accent, text, 0.15));
    m_token(&style, "primary-dark", mui_mix_color(accent, text, 0.08));
    m_token(&style, "primary-contrast", on_accent);
    zx_value ink = u_get(c, "accentInk");
    m_token(&style, "primary-ink", u_is_undefined(ink) ? accent : ink);
    m_token(&style, "primary-hover", mui_mix_color(accent, text, 0.08));
    m_token(&style, "primary-pressed", mui_mix_color(accent, text, 0.16));
    m_token(&style, "primary-container", u_get(c, "selection"));
    m_token(&style, "primary-on-container", u_get(c, "selectionText"));
  }
  zx_value result = zxv_object();
  zx_value class_name = m_join(m_add(u_get(base, "className"), " mui-platform-"),
                               u_get(system, "source"));
  if (zxv_truth(palette) && !u_is_undefined(u_get(palette, "primary"))) {
    class_name = m_add(class_name, " mui-own-primary");
  }
  if (zxv_truth(palette) && !u_is_undefined(u_get(palette, "error"))) {
    class_name = m_add(class_name, " mui-own-error");
  }
  if (contrast) {
    class_name = m_add(class_name, " mui-high-contrast");
  }
  if (reduced_motion) {
    class_name = m_add(class_name, " mui-reduced-motion");
  }
  u_set(result, "className", class_name);
  u_set(result, "style", m_join(style, u_get(base, "style")));
  u_set(result, "spacing", u_get(base, "spacing"));
  return result;
}

static void report_error(zx_value result) {
  if (u_is(u_get(result, "state"), "error")) {
    zxv_print(m_join(zxv_string("System appearance: "), u_get(result, "error")));
  }
}

static zx_value result_theme(zx_value result, zx_value options) {
  return u_is(u_get(result, "state"), "ready")
             ? from_system(u_get(result, "theme"), options)
             : zxv_undefined();
}

enum { SYSTEM_FRAME, SYSTEM_READY, SYSTEM_CLASS, SYSTEM_STYLE, SYSTEM_DUE };

static zx_value system_binding(zx_value capture, zx_value arguments) {
  zx_value context = u_at(capture, 0);
  int op = u_int(capture, 1);
  zx_value theme = u_get(u_get(context, "theme"), "value");
  if (op == SYSTEM_READY) {
    return zxv_boolean(!u_is_undefined(theme));
  }
  if (op == SYSTEM_CLASS || op == SYSTEM_STYLE) {
    return u_is_undefined(theme)
               ? zxv_string(op == SYSTEM_CLASS ? "mui" : "visibility:hidden")
               : u_get(theme, op == SYSTEM_CLASS ? "className" : "style");
  }
  double last = u_num(context, "last");
  if (op == SYSTEM_DUE) {
    if (last < 0 || u_num(context, "seen") != last) {
      return zxv_number(last < 0 ? 0
                                 : last + 250); /* That frame came too soon to look. */
    }
    return zxv_number(zxv_truth(zxv_call0(u_get(context, "wakes"))) ? INFINITY
                                                                    : last + 1000);
  }
  double time = u_at_number(arguments, 0);
  u_number(context, "seen", time);
  if (last >= 0 && time - last < 250 && time >= last) {
    return zxv_boolean(0);
  }
  u_number(context, "last", time);
  zx_value next = zxv_call0(u_get(context, "read"));
  if (zxv_equal(next, u_get(u_get(context, "result"), "value"))) {
    return zxv_boolean(0);
  }
  zx_value serialized = zxv_json_stringify(next);
  if (zxv_equal(serialized, u_get(context, "previous"))) {
    return zxv_boolean(0);
  }
  u_set(context, "previous", serialized);
  u_set(u_get(context, "result"), "value", next);
  u_set(u_get(context, "theme"), "value",
        result_theme(next, u_get(context, "options")));
  report_error(next);
  return zxv_boolean(1);
}

zx_value mui_from_system_theme(zx_value system, zx_value options) {
  return from_system(system, m_default(options, zxv_object()));
}

zx_value mui_system_theme(zx_value options, zx_value read, zx_value wakes) {
  if (!u_is_function(read)) {
    mui_error("mui.systemTheme requires options and a theme provider");
  }
  options = m_default(options, zxv_object());
  zx_value context = zxv_object(), result = zxv_object(), theme = zxv_object(),
           output = zxv_object();
  zx_value initial = zxv_call0(read);
  u_set(result, "value", initial);
  u_set(theme, "value", result_theme(initial, options));
  u_set(context, "options", options);
  u_set(context, "read", read);
  u_set(context, "wakes", wakes);
  u_set(context, "result", result);
  u_set(context, "theme", theme);
  u_set(context, "previous", zxv_json_stringify(initial));
  u_number(context, "last", -1);
  report_error(initial);
  u_set(output, "result", result);
  u_set(output, "theme", theme);
  const char *keys[] = {"frame", "ready", "className", "style", "due"};
  for (int i = 0; i < 5; i++) {
    u_set(output, keys[i], u_bind(system_binding, context, SYSTEM_FRAME + i, 0));
  }
  return output;
}

static zx_value read_theme(zx_value client, zx_value arguments) {
  (void)arguments;
  return zxv_call2(zxv_import("../theme/client.c", "read_system_theme"),
                   u_get(client, "provider"), client);
}

static zx_value theme_wakes(zx_value provider, zx_value arguments) {
  (void)arguments;
  return zxv_call1(zxv_import("../theme/client.c", "system_theme_wakes"), provider);
}

zx_value systemTheme(zx_value options) {
  zxv_load("./colors.c");
  zxv_load("./theme.c");
  zx_value provider = zxv_service("theme"), client = zxv_object();
  u_set(client, "provider", provider);
  return mui_system_theme(options, zxv_bind(read_theme, client),
                          zxv_bind(theme_wakes, provider));
}
