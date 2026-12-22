#include "mui.h"
#include "../color/ziran_color.h"

zx_value mui_normalize_color(zx_value value) {
  char text[8] = "#";
  size_t length = u_length(value);
  if (!zxv_is_string(value) || (length != 4 && length != 7) ||
      u_code(value, 0) != '#') {
    return zxv_string("");
  }
  for (size_t i = 1; i < length; i++) {
    unsigned c = u_code(value, i);
    if (c >= 'A' && c <= 'F') {
      c += 'a' - 'A';
    }
    if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) {
      return zxv_string("");
    }
    if (length == 4) {
      text[i * 2 - 1] = text[i * 2] = (char)c;
    } else {
      text[i] = (char)c;
    }
  }
  text[7] = 0;
  return zxv_string(text);
}

static unsigned hex_digit(unsigned code) {
  return code <= '9' ? code - '0' : code - 'a' + 10;
}

static double channel(zx_value color, size_t at) {
  return hex_digit(u_code(color, at)) * 16 + hex_digit(u_code(color, at + 1));
}

zx_value mui_mix_color(zx_value a, zx_value b, double amount) {
  a = mui_normalize_color(a);
  b = mui_normalize_color(b);
  if (!u_length(a) || !u_length(b) || !u_is_finite(amount)) {
    return zxv_string("");
  }
  double n = u_max(0, u_min(1, amount));
  double channels[3];
  for (size_t i = 0; i < 3; i++) {
    channels[i] =
        floor(channel(a, 1 + i * 2) * (1 - n) + channel(b, 1 + i * 2) * n + 0.5);
  }
  char text[8];
  if (!zx_color_rgb_format(text, channels[0], channels[1], channels[2])) {
    mui_error("invalid array index");
  }
  return zxv_string(text);
}

static double linear(double value) {
  double n = value / 255;
  return n <= 0.04045 ? n / 12.92 : pow((n + 0.055) / 1.055, 2.4);
}

double mui_luminance(zx_value value) {
  zx_value color = mui_normalize_color(value);
  return u_length(color)
             ? 0.2126 * linear(channel(color, 1)) + 0.7152 * linear(channel(color, 3)) +
                   0.0722 * linear(channel(color, 5))
             : (0.0 / 0.0);
}

double mui_contrast_ratio(zx_value a, zx_value b) {
  double first = mui_luminance(a), second = mui_luminance(b);
  if (first != first || second != second) {
    return (0.0 / 0.0);
  }
  return (u_max(first, second) + 0.05) / (u_min(first, second) + 0.05);
}

zx_value mui_contrast_text(zx_value color) {
  if (!u_length(mui_normalize_color(color))) {
    return zxv_string("");
  }
  /* Material UI's getContrastText with its contrastThreshold of 3. */
  zx_value white = zxv_string("#ffffff");
  return mui_contrast_ratio(color, white) >= 3 ? white
                                               : zxv_string("rgba(0, 0, 0, 0.87)");
}

/* The contrast text as it looks on its color. Native text has no transparency. */
zx_value mui_text_on(zx_value color) {
  zx_value text = mui_contrast_text(color);
  return u_is(text, "rgba(0, 0, 0, 0.87)")
             ? mui_mix_color(color, zxv_string("#000000"), 0.87)
             : text;
}

zx_value mui_palette(zx_value value, int dark) {
  zx_value main = mui_normalize_color(value);
  if (!u_length(main)) {
    return zxv_undefined();
  }
  zx_value contrast = mui_text_on(main);
  zx_value away = zxv_string(u_is(contrast, "#ffffff") ? "#000000" : "#ffffff");
  zx_value container =
      mui_mix_color(main, zxv_string(dark ? "#121212" : "#ffffff"), dark ? 0.75 : 0.88);
  zx_value result = zxv_object();
  u_set(result, "main", main);
  u_set(result, "light", mui_mix_color(main, zxv_string("#ffffff"), 0.3));
  u_set(result, "dark", mui_mix_color(main, zxv_string("#000000"), 0.3));
  u_set(result, "contrast", contrast);
  u_set(result, "container", container);
  u_set(result, "onContainer", mui_text_on(container));
  u_set(result, "hover", mui_mix_color(main, away, 0.12));
  u_set(result, "pressed", mui_mix_color(main, away, 0.24));
  return result;
}

zx_value mui_create_palette(zx_value color, zx_value dark) {
  return mui_palette(color, zxv_truth(dark));
}
