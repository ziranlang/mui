#include "mui.h"
#include <stdlib.h>
#include <string.h>

/* Evaluate viewport features against the ZX surface in CSS pixels. */
static int condition(const char *start, size_t length, double width, double height) {
  char compact[128];
  size_t n = 0;
  for (size_t i = 0; i < length && n + 1 < sizeof compact; ++i) {
    char ch = start[i];
    if (ch > ' ' && ch != '(' && ch != ')') {
      compact[n++] = ch;
    }
  }
  compact[n] = 0;
  if (!strcmp(compact, "screen") || !strcmp(compact, "all")) {
    return 1;
  }
  if (!strcmp(compact, "orientation:landscape")) {
    return width > height;
  }
  if (!strcmp(compact, "orientation:portrait")) {
    return width <= height;
  }
  char *feature = compact;
  int min = !strncmp(feature, "min-", 4), max = !strncmp(feature, "max-", 4);
  if (min || max) {
    feature += 4;
  }
  int horizontal = !strncmp(feature, "width:", 6);
  if (!horizontal && strncmp(feature, "height:", 7)) {
    return 0;
  }
  char *end, *num = feature + (horizontal ? 6 : 7);
  double value = strtod(num, &end);
  if (end == num) {
    return 0;
  }
  if (!strcmp(end, "em") || !strcmp(end, "rem")) {
    value *= 16;
  } else if (strcmp(end, "px") && (*end || value)) {
    return 0;
  }
  double actual = horizontal ? width : height;
  return min ? actual >= value : max ? actual <= value : actual == value;
}

zx_value mui_viewport_query(zx_value query) {
  zx_value viewport = zxv_viewport();
  double width = u_num(viewport, "width"), height = u_num(viewport, "height");
  char *text = zxv_utf8(query);
  const char *part = text;
  int result = 0;
  while (*part) {
    while (*part == ' ') {
      ++part;
    }
    int negate = !strncmp(part, "not ", 4);
    if (negate) {
      part += 4;
    }
    int matches = 1;
    while (*part) {
      const char *end = part;
      while (*end && *end != ',' && strncmp(end, " and ", 5)) {
        ++end;
      }
      matches = matches && condition(part, end - part, width, height);
      part = end;
      if (!*end || *end == ',') {
        break;
      }
      part += 5;
    }
    if (negate ? !matches : matches) {
      result = 1;
      break;
    }
    if (*part == ',') {
      ++part;
    }
  }
  free(text);
  return zxv_boolean(result);
}

zx_value mui_scroll_threshold(zx_value store, zx_value options) {
  zx_value prev = u_get(store, "current"), target = u_get(options, "target");
  if (zxv_truth(target)) {
    u_set(store, "current",
          m_optional(target, "pageYOffset", u_get(target, "scrollTop")));
  }
  zx_value y = u_get(store, "current");
  if (!zxv_is_number(y)) {
    return zxv_boolean(0);
  }
  if (!zxv_truth(u_get(options, "disableHysteresis")) && zxv_is_number(prev) &&
      zxv_as_number(y) < zxv_as_number(prev)) {
    return zxv_boolean(0);
  }
  return zxv_boolean(zxv_as_number(y) >
                     zxv_as_number(m_optional(options, "threshold", zxv_number(100))));
}
