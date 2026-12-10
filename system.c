#include "native.h"

static ZxValue font_family(UiScope *s, ZxValue value) {
  if (value.type != ZX_STRING) {
    zx_error("mui: fontFamily must be a string");
  }
  uint16_t *text = malloc((u_length(value) + 1) * sizeof *text);
  if (!text) {
    zx_error("mui: out of memory");
  }
  size_t length = 0;
  for (size_t i = 0; i < u_length(value); i++) {
    unsigned c = value.heap->text[i];
    if (c != ';' && c != '{' && c != '}') {
      text[length++] = c;
    }
  }
  ZxValue result = u_keep(s, zx_string(s->runtime, text, length));
  free(text);
  return result;
}

static ZxValue from_system(UiScope *s, ZxValue system, ZxValue options) {
  ZxValue base_options = u_object(s);
  const char *keys[] = {"palette",      "spacing", "radius",
                        "buttonRadius", "density", "typography"};
  for (size_t i = 0; i < 6; i++) {
    u_set(s, base_options, keys[i], u_get(s, options, keys[i]));
  }
  ZxValue mode = u_get(s, options, "mode");
  u_set(s, base_options, "mode",
        mode.type == ZX_VOID ? u_get(s, system, "mode") : mode);
  ZxValue base = mui_theme(s, base_options);
  if (base.type == ZX_VOID || mode.type != ZX_VOID) {
    return base;
  }
  ZxValue c = u_get(s, system, "colors"), m = u_get(s, system, "metrics"),
          style = u_text(s, "");
  int contrast = zx_truth(u_get(s, system, "highContrast"));
  int gtk = u_is(u_get(s, system, "source"), "gtk");
  ZxValue text = u_get(s, c, "text"), surface = u_get(s, c, "surface");
  ZxValue container =
      gtk ? mui_mix(s, text, surface, 0.94) : u_get(s, c, "surfaceContainer");
  ZxValue divider =
      gtk ? mui_mix(s, text, surface, contrast ? 0 : 0.75) : u_get(s, c, "border");
  ZxValue outline = u_get(s, c, "border");
  if (gtk) {
    double amount = contrast ? 0 : 0.5;
    for (;;) {
      outline = mui_mix(s, text, surface, amount);
      if (amount <= 0 || (mui_contrast(s, outline, surface) >= 3 &&
                          mui_contrast(s, outline, container) >= 3)) {
        break;
      }
      amount = fmax(0, amount - 0.05);
    }
  }
  const char *background_keys[] = {"window", "surface", "surfaceContainer",
                                   "surfaceRaised"};
  const char *background_tokens[] = {"background", "surface", "surface-container",
                                     "surface-raised"};
  for (size_t i = 0; i < 4; i++) {
    m_token(s, &style, background_tokens[i],
            i == 2 ? container : u_get(s, c, background_keys[i]));
  }
  m_pixels_token(s, &style, "platform-button-height", u_num(s, m, "buttonHeight"));
  m_pixels_token(s, &style, "platform-field-height", u_num(s, m, "fieldHeight"));
  const char *padding_keys[] = {"buttonPaddingY", "buttonPaddingX", "fieldPaddingY",
                                "fieldPaddingX"};
  const char *padding_tokens[] = {"platform-button-padding", "platform-field-padding"};
  for (size_t i = 0; i < 2; i++) {
    ZxValue padding = m_add(s, m_text(s, u_get(s, m, padding_keys[i * 2])), "px ");
    padding = m_add(s, m_join(s, padding, u_get(s, m, padding_keys[i * 2 + 1])), "px");
    m_token(s, &style, padding_tokens[i], padding);
  }
  m_token(s, &style, "text", u_get(s, c, "text"));
  m_token(s, &style, "text-secondary",
          contrast ? u_get(s, c, "text")
                   : mui_mix(s, u_get(s, c, "text"), u_get(s, c, "window"), 0.25));
  m_token(s, &style, "text-disabled", u_get(s, c, "disabledText"));
  const char *semantic_keys[] = {"field",  "fieldText", "surfaceText",  "border",
                                 "border", "selection", "selectionText"};
  const char *semantic_tokens[] = {"field",   "field-text", "surface-text", "divider",
                                   "outline", "selected",   "on-selected"};
  for (size_t i = 0; i < 7; i++) {
    m_token(s, &style, semantic_tokens[i],
            i == 3   ? divider
            : i == 4 ? outline
                     : u_get(s, c, semantic_keys[i]));
  }
  m_token(s, &style, "hover",
          mui_mix(s, u_get(s, c, "text"), u_get(s, c, "surface"), 0.92));
  m_token(s, &style, "pressed",
          mui_mix(s, u_get(s, c, "text"), u_get(s, c, "surface"), 0.84));
  m_token(s, &style, "disabled", u_get(s, c, "surface"));
  m_token(s, &style, "on-disabled", u_get(s, c, "disabledText"));
  m_token(s, &style, "font-family", font_family(s, u_get(s, system, "fontFamily")));
  m_pixels_token(s, &style, "font-size", u_num(s, system, "fontSize"));
  m_token(s, &style, "font-weight", m_text(s, u_get(s, system, "fontWeight")));
  m_token(s, &style, "focus-width", u_text(s, contrast ? "3px" : "2px"));
  int reduced_motion = zx_truth(u_get(s, system, "reducedMotion"));
  m_token(s, &style, "motion-duration", u_text(s, reduced_motion ? "0ms" : "150ms"));
  double font_size = u_num(s, system, "fontSize");
  const int font_sizes[] = {11, 12, 13, 14, 15, 16, 18, 20, 22, 24, 28, 48};
  for (size_t i = 0; i < 12; i++) {
    char name[32];
    snprintf(name, sizeof name, "font-%d", font_sizes[i]);
    m_pixels_token(s, &style, name, (font_sizes[i] * font_size) / 14);
  }
  const char *names[] = {"h1",     "h2",        "h3",        "h4",    "h5",
                         "h6",     "subtitle1", "subtitle2", "body1", "body2",
                         "button", "caption",   "overline"};
  const int sizes[] = {96, 60, 48, 34, 24, 20, 16, 14, 16, 14, 14, 12, 12};
  for (size_t i = 0; i < 13; i++) {
    char name[32];
    snprintf(name, sizeof name, "%s-size", names[i]);
    m_pixels_token(s, &style, name, (sizes[i] * font_size) / 14);
  }
  ZxValue palette = u_get(s, options, "palette");
  if (!zx_truth(palette) || u_get(s, palette, "primary").type == ZX_VOID) {
    ZxValue accent = u_get(s, c, "accent"), text = u_get(s, c, "accentText");
    ZxValue on_accent =
        mui_contrast(s, accent, text) >= 4.5 ? text : mui_contrast_text(s, accent);
    m_token(s, &style, "primary-main", accent);
    m_token(s, &style, "primary-light", mui_mix(s, accent, text, 0.15));
    m_token(s, &style, "primary-dark", mui_mix(s, accent, text, 0.08));
    m_token(s, &style, "primary-contrast", on_accent);
    m_token(s, &style, "primary-hover", mui_mix(s, accent, text, 0.08));
    m_token(s, &style, "primary-pressed", mui_mix(s, accent, text, 0.16));
    m_token(s, &style, "primary-container", u_get(s, c, "selection"));
    m_token(s, &style, "primary-on-container", u_get(s, c, "selectionText"));
  }
  ZxValue result = u_object(s);
  ZxValue class_name =
      m_join(s, m_add(s, u_get(s, base, "className"), " mui-platform-"),
             u_get(s, system, "source"));
  if (contrast) {
    class_name = m_add(s, class_name, " mui-high-contrast");
  }
  if (reduced_motion) {
    class_name = m_add(s, class_name, " mui-reduced-motion");
  }
  u_set(s, result, "className", class_name);
  u_set(s, result, "style", m_join(s, style, u_get(s, base, "style")));
  u_set(s, result, "spacing", u_get(s, base, "spacing"));
  return result;
}

static void report_error(UiScope *s, ZxValue result) {
  if (u_is(u_get(s, result, "state"), "error") && s->runtime->write) {
    ZxValue message =
        m_add(s, m_join(s, u_text(s, "System appearance: "), u_get(s, result, "error")),
              "\n");
    size_t length;
    char *text = zx_to_utf8_bytes(s->runtime, message, &length);
    s->runtime->write(s->runtime->host, text, length);
    free(text);
  }
}

static ZxValue result_theme(UiScope *s, ZxValue result, ZxValue options) {
  return u_is(u_get(s, result, "state"), "ready")
             ? from_system(s, u_get(s, result, "theme"), options)
             : zx_void();
}

enum { SYSTEM_FRAME, SYSTEM_READY, SYSTEM_CLASS, SYSTEM_STYLE };

static UI_NATIVE(system_binding) {
  UI_SCOPE;
  UI_CONTEXT;
  ZxValue theme = u_get(s, u_get(s, context, "theme"), "value");
  if (op == SYSTEM_READY) {
    UI_RETURN(zx_boolean(theme.type != ZX_VOID));
  }
  if (op == SYSTEM_CLASS || op == SYSTEM_STYLE) {
    UI_RETURN(theme.type == ZX_VOID
                  ? u_text(s, op == SYSTEM_CLASS ? "mui" : "visibility:hidden")
                  : u_get(s, theme, op == SYSTEM_CLASS ? "className" : "style"));
  }
  double time = args[0].number, last = u_num(s, context, "last");
  if (last >= 0 && time - last < 250 && time >= last) {
    UI_RETURN(zx_boolean(0));
  }
  u_number(s, context, "last", time);
  ZxValue next = u_call(s, u_get(s, context, "read"), NULL, 0);
  ZxValue serialized = u_keep(s, zx_json_stringify(r, next));
  if (m_equal(serialized, u_get(s, context, "previous"))) {
    UI_RETURN(zx_boolean(0));
  }
  u_set(s, context, "previous", serialized);
  u_set(s, u_get(s, context, "result"), "value", next);
  u_set(s, u_get(s, context, "theme"), "value",
        result_theme(s, next, u_get(s, context, "options")));
  report_error(s, next);
  UI_RETURN(zx_boolean(1));
}

static UI_NATIVE(from_system_theme) {
  UI_SCOPE;
  UI_RETURN(from_system(s, m_argument(args, count, 0),
                        count > 1 && args[1].type != ZX_VOID ? args[1] : u_object(s)));
}

static UI_NATIVE(system_theme) {
  if (count < 2 || args[1].type != ZX_FUNCTION) {
    zx_error("mui.systemTheme requires options and a theme provider");
  }
  UI_SCOPE;
  ZxValue options = args[0].type == ZX_VOID ? u_object(s) : args[0];
  ZxValue context = u_object(s), result = u_object(s), theme = u_object(s),
          output = u_object(s);
  ZxValue initial = u_call(s, args[1], NULL, 0);
  u_set(s, result, "value", initial);
  u_set(s, theme, "value", result_theme(s, initial, options));
  u_set(s, context, "options", options);
  u_set(s, context, "read", args[1]);
  u_set(s, context, "result", result);
  u_set(s, context, "theme", theme);
  u_set(s, context, "previous", u_keep(s, zx_json_stringify(r, initial)));
  u_number(s, context, "last", -1);
  report_error(s, initial);
  u_set(s, output, "result", result);
  u_set(s, output, "theme", theme);
  const char *keys[] = {"frame", "ready", "className", "style"};
  for (int i = 0; i < 4; i++) {
    u_set(s, output, keys[i], u_bind(s, system_binding, context, SYSTEM_FRAME + i, 0));
  }
  UI_RETURN(output);
}

void mui_system_register(ZxRuntime *r) {
  zx_register_native(r, "mui.fromSystemTheme", from_system_theme);
  zx_register_native(r, "mui.systemTheme", system_theme);
}
