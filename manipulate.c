#include "mui.h"
#include "../color/ziran_color.h"
#include <stdlib.h>

/* CSS numbers can end with a percent sign or a length unit. */
double unstable_toUnitless(zx_value input) {
  char *text = zxv_utf8(zxv_to_string(input)), *end;
  double n = strtod(text, &end);
  if (end == text) {
    n = NAN;
  }
  free(text);
  return n;
}

static int digit(unsigned c) {
  if (c >= '0' && c <= '9') {
    return c - '0';
  }
  if (c >= 'a' && c <= 'f') {
    return c - 'a' + 10;
  }
  if (c >= 'A' && c <= 'F') {
    return c - 'A' + 10;
  }
  mui_error("Invalid hexadecimal color");
  return 0;
}

static zx_value hex_parts(zx_value text) {
  size_t length = u_length(text) - 1;
  if (length != 3 && length != 4 && length != 6 && length != 8) {
    mui_error("Invalid hexadecimal color length");
  }
  size_t step = length > 4 ? 2 : 1;
  zx_value values = zxv_array();
  for (size_t i = 1; i <= length; i += step) {
    double n = 16 * digit(u_code(text, i)) + digit(u_code(text, i + step - 1));
    u_push(values, zxv_number(i > step * 3 ? floor(n / 255 * 1000 + 0.5) / 1000 : n));
  }
  return zxv_record("type", zxv_string(u_length(values) == 4 ? "rgba" : "rgb"),
                    "values", values, "colorSpace", zxv_undefined());
}

static int hsl(zx_value type) {
  return u_is(type, "hsl") || u_is(type, "hsla");
}

static zx_value slice(zx_value text, size_t start, size_t end) {
  return zxv_method2(text, "slice", zxv_number(start), zxv_number(end));
}

zx_value decomposeColor(zx_value text) {
  if (u_is_object(text) && zxv_truth(u_get(text, "type"))) {
    return text;
  }
  if (u_code(text, 0) == '#') {
    return hex_parts(text);
  }
  size_t i = 0, n = u_length(text);
  while (i < n && u_code(text, i) != '(') {
    ++i;
  }
  zx_value type = slice(text, 0, i), space = zxv_undefined(), values = zxv_array();
  int wide = u_is(type, "color");
  if (!wide && !hsl(type) && !u_is(type, "rgb") && !u_is(type, "rgba")) {
    mui_error("Unsupported Material color");
  }
  size_t start = ++i;
  for (; i < n; ++i) {
    unsigned c = u_code(text, i);
    if (c == ')' || (wide ? (c <= 32 || c == '/') : c == ',')) {
      if (i > start) {
        zx_value token = slice(text, start, i);
        if (wide && u_is_undefined(space)) {
          space = token;
          if (!u_is(space, "srgb") && !u_is(space, "display-p3") &&
              !u_is(space, "a98-rgb") && !u_is(space, "prophoto-rgb") &&
              !u_is(space, "rec-2020")) {
            mui_error("Unsupported Material color space");
          }
        } else {
          u_push(values, zxv_number(unstable_toUnitless(token)));
        }
      }
      start = i + 1;
    }
  }
  return zxv_record("type", type, "values", values, "colorSpace", space);
}

zx_value recomposeColor(zx_value color) {
  zx_value type = u_get(color, "type"), values = u_get(color, "values"),
           text = m_add(type, "(");
  int wide = u_is(type, "color");
  if (wide) {
    text = m_join(text, u_get(color, "colorSpace"));
  }
  for (size_t i = 0; i < u_length(values); ++i) {
    if (wide) {
      text = m_add(text, i == 3 ? " /" : " ");
    } else if (i) {
      text = m_add(text, ", ");
    }
    zx_value v = u_at(values, i);
    if (!wide && !hsl(type) && i < 3) {
      v = zxv_number(trunc(zxv_as_number(v)));
    }
    text = m_join(text, v);
    if (hsl(type) && (i == 1 || i == 2)) {
      text = m_add(text, "%");
    }
  }
  return m_add(text, ")");
}

zx_value hexToRgb(zx_value text) {
  return recomposeColor(hex_parts(text));
}

zx_value rgbToHex(zx_value text) {
  if (zxv_is_string(text) && u_code(text, 0) == '#') {
    return text;
  }
  zx_value values = u_get(decomposeColor(text), "values");
  char hex[10];
  if (!zx_color_rgb_format(hex, u_at_number(values, 0), u_at_number(values, 1),
                           u_at_number(values, 2))) {
    mui_error("Invalid RGB color");
  }
  if (u_length(values) == 4) {
    unsigned a = (unsigned)floor(zx_color_clamp(u_at_number(values, 3)) * 255 + 0.5);
    hex[7] = "0123456789abcdef"[a >> 4];
    hex[8] = "0123456789abcdef"[a & 15];
    hex[9] = 0;
  }
  return zxv_string(hex);
}

static zx_value hsl_parts(zx_value color) {
  zx_value values = u_get(color, "values"), rgb = zxv_array();
  double hls[3] = {u_at_number(values, 0) / 360, u_at_number(values, 2) / 100,
                   u_at_number(values, 1) / 100},
         channels[3];
  zx_color_convert(ZX_HLS_TO_RGB, hls, channels);
  for (int i = 0; i < 3; i++) {
    u_push(rgb, zxv_number(floor(channels[i] * 255 + 0.5)));
  }
  if (u_length(values) == 4) {
    u_push(rgb, u_at(values, 3));
  }
  return zxv_record("type", zxv_string(u_length(rgb) == 4 ? "rgba" : "rgb"), "values",
                    rgb);
}

zx_value hslToRgb(zx_value text) {
  return recomposeColor(hsl_parts(decomposeColor(text)));
}

double getLuminance(zx_value input) {
  zx_value color = decomposeColor(input), type = u_get(color, "type");
  if (hsl(type)) {
    color = hsl_parts(color);
  }
  zx_value values = u_get(color, "values");
  double channel[3];
  for (int i = 0; i < 3; ++i) {
    double v = u_at_number(values, i) / (u_is(type, "color") ? 1 : 255);
    channel[i] = v <= 0.03928 ? v / 12.92 : pow((v + 0.055) / 1.055, 2.4);
  }
  return floor((0.2126 * channel[0] + 0.7152 * channel[1] + 0.0722 * channel[2]) *
                   1000 +
               0.5) /
         1000;
}

double getContrastRatio(zx_value fg, zx_value bg) {
  double a = getLuminance(fg), b = getLuminance(bg);
  return (u_max(a, b) + 0.05) / (u_min(a, b) + 0.05);
}

zx_value alpha(zx_value input, double amount) {
  zx_value color = decomposeColor(input), type = u_get(color, "type");
  if (u_is(type, "rgb") || u_is(type, "hsl")) {
    u_set(color, "type", m_add(type, "a"));
  }
  zxv_set(u_get(color, "values"), zxv_number(3), zxv_number(zx_color_clamp(amount)));
  return recomposeColor(color);
}

static zx_value adjust(zx_value input, double amount, int lighter) {
  zx_value color = decomposeColor(input), type = u_get(color, "type"),
           values = u_get(color, "values");
  double max = hsl(type) ? 100 : u_is(type, "color") ? 1 : 255;
  amount = zx_color_clamp(amount);
  for (int i = hsl(type) ? 2 : 0; i < 3; ++i) {
    double v = u_at_number(values, i);
    zxv_set(values, zxv_number(i),
            zxv_number(lighter ? v + (max - v) * amount : v * (1 - amount)));
  }
  return recomposeColor(color);
}

zx_value lighten(zx_value color, double amount) {
  return adjust(color, amount, 1);
}

zx_value darken(zx_value color, double amount) {
  return adjust(color, amount, 0);
}

zx_value mui_emphasize(zx_value color, zx_value amount) {
  return adjust(color, u_is_undefined(amount) ? 0.15 : zxv_as_number(amount),
                getLuminance(color) <= 0.5);
}
