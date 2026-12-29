#include "mui.h"

/* State slots are shared by all components, including custom components. */
static int state_slot(zx_value slot) {
  return u_is(slot, "active") || u_is(slot, "checked") || u_is(slot, "completed") ||
         u_is(slot, "disabled") || u_is(slot, "error") || u_is(slot, "expanded") ||
         u_is(slot, "focused") || u_is(slot, "focusVisible") || u_is(slot, "open") ||
         u_is(slot, "readOnly") || u_is(slot, "required") || u_is(slot, "selected");
}

static zx_value class_generator;

zx_value mui_configure_classes(zx_value generator) {
  class_generator = generator;
  return zxv_undefined();
}

zx_value mui_class(zx_value component, zx_value slot, zx_value prefix) {
  zx_value name = state_slot(slot) ? m_default(prefix, zxv_string("Mui")) : component;
  if (!state_slot(slot) && u_is_function(class_generator)) {
    name = zxv_call1(class_generator, component);
  }
  return m_join(m_add(name, "-"), slot);
}

zx_value mui_classes(zx_value component, zx_value slots, zx_value prefix) {
  zx_value result = zxv_object();
  for (size_t i = 0; i < u_length(slots); ++i) {
    zx_value slot = u_at(slots, i);
    zxv_set(result, slot, mui_class(component, slot, prefix));
  }
  return result;
}
