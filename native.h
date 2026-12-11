#ifndef ZIRAN_MUI_NATIVE_H
#define ZIRAN_MUI_NATIVE_H

#include "../ui/native.h"
#include "zx/json.h"

static inline ZxValue m_argument(const ZxValue *args, size_t count, size_t index) {
  if (index >= count) {
    zx_error("mui: missing required argument");
  }
  return args[index];
}

/* MUI uses the UI module's rooted values and element builder on every host. */
static inline ZxValue m_native(UiScope *s, const char *name, const ZxValue *args,
                               size_t count) {
  ZxValue fn = u_keep(s, zx_native(s->runtime, u_text(s, name)));
  return u_call(s, fn, args, count);
}

static inline ZxValue m_text(UiScope *s, ZxValue value) {
  return u_keep(s, zx_text(s->runtime, value));
}

static inline ZxValue m_join(UiScope *s, ZxValue left, ZxValue right) {
  left = m_text(s, left);
  right = m_text(s, right);
  size_t a = u_length(left), b = u_length(right);
  if (b >= SIZE_MAX / sizeof(uint16_t) || a >= SIZE_MAX / sizeof(uint16_t) - b) {
    zx_error("mui: string too long");
  }
  uint16_t *text = malloc((a + b + 1) * sizeof *text);
  if (!text) {
    zx_error("mui: out of memory");
  }
  memcpy(text, left.heap->text, a * sizeof *text);
  memcpy(text + a, right.heap->text, b * sizeof *text);
  ZxValue value = u_keep(s, zx_string(s->runtime, text, a + b));
  free(text);
  return value;
}

static inline ZxValue m_add(UiScope *s, ZxValue left, const char *right) {
  return m_join(s, left, u_text(s, right));
}

static inline ZxValue m_default(ZxValue value, ZxValue otherwise) {
  return value.type == ZX_VOID ? otherwise : value;
}

static inline ZxValue m_optional(UiScope *s, ZxValue object, const char *key,
                                 ZxValue otherwise) {
  ZxValue value = u_get(s, object, key);
  return value.type == ZX_VOID || value.type == ZX_NULL ? otherwise : value;
}

static inline int m_equal(ZxValue left, ZxValue right) {
  return zx_lua_raw_equal(left, right);
}

static inline ZxValue m_id(UiScope *s, ZxValue props, const char *middle,
                           ZxValue suffix) {
  return m_join(s, m_add(s, u_get(s, props, "id"), middle), suffix);
}

static inline void m_copy(UiScope *s, ZxValue node, ZxValue props, const char *key) {
  u_attr(s, node, key, u_get(s, props, key));
}

static inline void m_token(UiScope *s, ZxValue *style, const char *name,
                           ZxValue value) {
  *style = m_add(s,
                 m_join(s, m_add(s, m_add(s, *style, "--mui-"), name),
                        m_join(s, u_text(s, ":"), value)),
                 ";");
}

static inline void m_pixels_token(UiScope *s, ZxValue *style, const char *name,
                                  double value) {
  m_token(s, style, name, m_add(s, m_text(s, zx_number(value)), "px"));
}

ZxValue mui_normalize(UiScope *s, ZxValue value);
ZxValue mui_mix(UiScope *s, ZxValue a, ZxValue b, double amount);
double mui_contrast(UiScope *s, ZxValue a, ZxValue b);
ZxValue mui_contrast_text(UiScope *s, ZxValue color);
ZxValue mui_palette(UiScope *s, ZxValue value, int dark);
ZxValue mui_theme(UiScope *s, ZxValue options);
ZxValue mui_menu(UiScope *s, ZxValue props, ZxValue render_popover);
ZxValue mui_progress(UiScope *s, double value, double min, double max);
ZxValue mui_buffered(UiScope *s, double value, double buffer, double min, double max);
ZxValue mui_arc(UiScope *s, double percent, double thickness, double rotation);
ZxValue mui_linear_frame(UiScope *s, double elapsed, int reverse);
ZxValue mui_circular_frame(UiScope *s, double elapsed);
void zx_mui_register(ZxRuntime *runtime, void *host);
#endif
