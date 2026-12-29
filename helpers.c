#include "mui.h"
#include <math.h>

zx_value getOffsetTop(zx_value rect, zx_value vertical) {
  if (zxv_is_number(vertical)) {
    return vertical;
  }
  double height = u_num(rect, "height");
  return zxv_number(u_is(vertical, "center")   ? height / 2
                    : u_is(vertical, "bottom") ? height
                                               : 0);
}

zx_value getOffsetLeft(zx_value rect, zx_value horizontal) {
  if (zxv_is_number(horizontal)) {
    return horizontal;
  }
  double width = u_num(rect, "width");
  return zxv_number(u_is(horizontal, "center")  ? width / 2
                    : u_is(horizontal, "right") ? width
                                                : 0);
}

double getOverlayAlpha(double elevation) {
  double percent =
      elevation < 1 ? 5.11916 * elevation * elevation : 4.5 * log(elevation + 1) + 2;
  return floor(percent * 10 + 0.5) / 1000;
}

zx_value areEqualValues(zx_value a, zx_value b) {
  if (u_is_object(b) || zxv_is_array(b)) {
    return zxv_boolean(zxv_equal(a, b));
  }
  return zxv_boolean(zxv_equal(zxv_to_string(a), zxv_to_string(b)));
}

static int whitespace(unsigned c) {
  return (c >= 9 && c <= 13) || c == 32 || c == 160 || c == 0x1680 ||
         (c >= 0x2000 && c <= 0x200a) || c == 0x2028 || c == 0x2029 || c == 0x202f ||
         c == 0x205f || c == 0x3000 || c == 0xfeff;
}

zx_value isEmpty(zx_value value) {
  if (!zxv_is_string(value)) {
    return zxv_boolean(u_is_null(value) || u_is_undefined(value));
  }
  for (size_t i = 0; i < u_length(value); ++i) {
    if (!whitespace(u_code(value, i))) {
      return zxv_boolean(0);
    }
  }
  return zxv_boolean(1);
}

zx_value unstable_getUnit(zx_value value) {
  zx_value text = zxv_to_string(value), unit = zxv_string("");
  size_t i = 0;
  while (i < u_length(text)) {
    unsigned c = u_code(text, i);
    if ((c < '0' || c > '9') && c != '.' && c != '-' && c != '+') {
      break;
    }
    ++i;
  }
  while (i < u_length(text) && whitespace(u_code(text, i))) {
    ++i;
  }
  for (; i < u_length(text); ++i) {
    unit = zxv_concat(unit, zxv_char(u_code(text, i)));
  }
  return unit;
}

zx_value createStyles(zx_value styles) {
  return styles;
}

zx_value mui_compose_classes(zx_value slots, zx_value resolve, zx_value overrides) {
  zx_value result = zxv_object(), names = zxv_keys(slots);
  for (size_t i = 0; i < u_length(names); ++i) {
    zx_value name = u_at(names, i), values = zxv_get(slots, name),
             text = zxv_string("");
    int started = 0;
    for (size_t j = 0; j < u_length(values); ++j) {
      zx_value key = u_at(values, j);
      if (!zxv_truth(key)) {
        continue;
      }
      if (started) {
        text = m_add(text, " ");
      }
      text = m_join(text, zxv_call1(resolve, key));
      started = 1;
      if (zxv_truth(overrides) && zxv_truth(zxv_get(overrides, key))) {
        text = m_join(m_add(text, " "), zxv_get(overrides, key));
      }
    }
    zxv_set(result, name, text);
  }
  return result;
}
