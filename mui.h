#ifndef ZIRAN_MUI_COMPONENTS_H
#define ZIRAN_MUI_COMPONENTS_H

#include "../ui/components.h"

static inline void mui_error(const char *message) {
  zxv_throw(zxv_string(message));
}

static inline zx_value m_join(zx_value left, zx_value right) {
  return zxv_concat(zxv_to_string(left), zxv_to_string(right));
}

static inline zx_value m_add(zx_value left, const char *right) {
  return u_suffix(left, right);
}

static inline zx_value m_default(zx_value value, zx_value otherwise) {
  return u_is_undefined(value) ? otherwise : value;
}

static inline zx_value m_optional(zx_value object, const char *key,
                                  zx_value otherwise) {
  zx_value value = u_get(object, key);
  return u_is_undefined(value) || u_is_null(value) ? otherwise : value;
}

static inline zx_value m_id(zx_value props, const char *middle, zx_value suffix) {
  return m_join(m_add(u_get(props, "id"), middle), suffix);
}

static inline void m_copy(zx_value node, zx_value props, const char *key) {
  u_attr(node, key, u_get(props, key));
}

/* The ZX frontend can intern literal keys directly. A C pointer table would
 * have to be constructed and decoded on every render. Keep absent props off
 * the element so the host only visits the attributes the caller supplied. */
#define M_FORWARD(attrs, props, key)                                                   \
  do {                                                                                 \
    zx_value forwarded = u_get(props, key);                                            \
    if (!zxv_equal(forwarded, zxv_undefined())) {                                      \
      u_set(attrs, key, forwarded);                                                    \
    }                                                                                  \
  } while (0)

static inline void m_named_token(zx_value *style, zx_value name, zx_value value) {
  *style = m_add(m_join(m_add(m_join(m_add(*style, "--mui-"), name), ":"), value), ";");
}

static inline void m_token(zx_value *style, const char *name, zx_value value) {
  m_named_token(style, zxv_string(name), value);
}

static inline zx_value m_pixels(double value) {
  return m_add(zxv_number(value), "px");
}

static inline void m_pixels_token(zx_value *style, const char *name, double value) {
  m_token(style, name, m_pixels(value));
}

zx_value mui_palette(zx_value value, int dark);
zx_value mui_mix_color(zx_value a, zx_value b, double amount);
double mui_contrast_ratio(zx_value a, zx_value b);
zx_value mui_contrast_text(zx_value color);
zx_value mui_theme(zx_value options);
zx_value mui_menu(zx_value props, zx_value render_popover);
zx_value mui_progress(double value, double min, double max);
zx_value mui_buffered(double value, double buffer, double min, double max);
zx_value mui_arc(double percent, double thickness, double rotation);
zx_value mui_linear_frame(double elapsed, int reverse);
zx_value mui_circular_frame(double elapsed);

#endif
