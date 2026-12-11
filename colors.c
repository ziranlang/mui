#include "native.h"
#include "../color/ziran_color.h"

ZxValue mui_normalize(UiScope *s, ZxValue value) {
  char text[8] = "#";
  size_t length = u_length(value);
  if (value.type != ZX_STRING || (length != 4 && length != 7) ||
      value.heap->text[0] != '#') {
    return u_text(s, "");
  }
  for (size_t i = 1; i < length; i++) {
    unsigned c = value.heap->text[i];
    if (c >= 'A' && c <= 'F') {
      c += 'a' - 'A';
    }
    if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) {
      return u_text(s, "");
    }
    if (length == 4) {
      text[i * 2 - 1] = text[i * 2] = (char)c;
    } else {
      text[i] = (char)c;
    }
  }
  text[7] = 0;
  return u_text(s, text);
}

static double channel(ZxValue color, size_t at) {
  const char *digits = "0123456789abcdef";
  return (strchr(digits, color.heap->text[at]) - digits) * 16 +
         (strchr(digits, color.heap->text[at + 1]) - digits);
}

ZxValue mui_mix(UiScope *s, ZxValue a, ZxValue b, double amount) {
  a = mui_normalize(s, a);
  b = mui_normalize(s, b);
  if (!u_length(a) || !u_length(b) || !isfinite(amount)) {
    return u_text(s, "");
  }
  double n = fmax(0, fmin(1, amount));
  ZxValue channels[3];
  for (size_t i = 0; i < 3; i++) {
    channels[i] = zx_number(
        floor(channel(a, 1 + i * 2) * (1 - n) + channel(b, 1 + i * 2) * n + 0.5));
  }
  char text[8];
  if (!zx_color_rgb_format(text, channels[0].number, channels[1].number,
                           channels[2].number)) {
    zx_error("invalid array index");
  }
  return u_text(s, text);
}

static double linear(double value) {
  double n = value / 255;
  return n <= 0.04045 ? n / 12.92 : pow((n + 0.055) / 1.055, 2.4);
}

static double luminance(UiScope *s, ZxValue value) {
  ZxValue color = mui_normalize(s, value);
  return u_length(color)
             ? 0.2126 * linear(channel(color, 1)) + 0.7152 * linear(channel(color, 3)) +
                   0.0722 * linear(channel(color, 5))
             : NAN;
}

double mui_contrast(UiScope *s, ZxValue a, ZxValue b) {
  double first = luminance(s, a), second = luminance(s, b);
  if (isnan(first) || isnan(second)) {
    return NAN;
  }
  return (fmax(first, second) + 0.05) / (fmin(first, second) + 0.05);
}

ZxValue mui_contrast_text(UiScope *s, ZxValue color) {
  if (!u_length(mui_normalize(s, color))) {
    return u_text(s, "");
  }
  ZxValue black = u_text(s, "#000000"), white = u_text(s, "#ffffff");
  return mui_contrast(s, color, black) >= mui_contrast(s, color, white) ? black : white;
}

ZxValue mui_palette(UiScope *s, ZxValue value, int dark) {
  ZxValue main = mui_normalize(s, value);
  if (!u_length(main)) {
    return zx_void();
  }
  ZxValue contrast = mui_contrast_text(s, main);
  ZxValue away = u_text(s, u_is(contrast, "#ffffff") ? "#000000" : "#ffffff");
  ZxValue container =
      mui_mix(s, main, u_text(s, dark ? "#121212" : "#ffffff"), dark ? 0.75 : 0.88);
  ZxValue result = u_object(s);
  u_set(s, result, "main", main);
  u_set(s, result, "light", mui_mix(s, main, u_text(s, "#ffffff"), 0.3));
  u_set(s, result, "dark", mui_mix(s, main, u_text(s, "#000000"), 0.3));
  u_set(s, result, "contrast", contrast);
  u_set(s, result, "container", container);
  u_set(s, result, "onContainer", mui_contrast_text(s, container));
  u_set(s, result, "hover", mui_mix(s, main, away, 0.12));
  u_set(s, result, "pressed", mui_mix(s, main, away, 0.24));
  return result;
}

static UI_NATIVE(normalize_color) {
  UI_SCOPE;
  UI_RETURN(mui_normalize(s, args[0]));
}

static UI_NATIVE(mix_color) {
  UI_SCOPE;
  UI_RETURN(mui_mix(s, args[0], args[1], args[2].number));
}

static UI_NATIVE(color_luminance) {
  UI_SCOPE;
  UI_RETURN(zx_number(luminance(s, args[0])));
}

static UI_NATIVE(contrast_ratio) {
  UI_SCOPE;
  UI_RETURN(zx_number(mui_contrast(s, args[0], args[1])));
}

static UI_NATIVE(contrast_text) {
  UI_SCOPE;
  UI_RETURN(mui_contrast_text(s, args[0]));
}

static UI_NATIVE(create_palette) {
  UI_SCOPE;
  UI_RETURN(mui_palette(s, args[0], count > 1 && zx_truth(args[1])));
}

void mui_colors_register(ZxRuntime *r) {
  zx_register_native(r, "mui.normalizeColor", normalize_color);
  zx_register_native(r, "mui.mixColor", mix_color);
  zx_register_native(r, "mui.luminance", color_luminance);
  zx_register_native(r, "mui.contrastRatio", contrast_ratio);
  zx_register_native(r, "mui.contrastText", contrast_text);
  zx_register_native(r, "mui.createPalette", create_palette);
}
