#include "material.h"

static zx_value cancel(zx_value props, zx_value args) {
  if (zxv_truth(u_get(props, "disableEscapeKeyDown"))) {
    return zxv_undefined();
  }
  return zxv_call2(u_get(props, "onClose"), u_at(args, 0), zxv_string("escapeKeyDown"));
}

static zx_value modal(zx_value props, const char *classes, const char *role) {
  if (!zxv_truth(u_get(props, "open")) && !zxv_truth(u_get(props, "keepMounted"))) {
    return zxv_null();
  }
  zx_value node = part(props, "dialog", classes);
  u_attr(node, "open", u_get(props, "open"));
  u_attr(node, "role", m_optional(props, "role", zxv_string(role)));
  u_attr(node, "aria-modal", zxv_string("true"));
  if (u_is_function(u_get(props, "onClose"))) {
    u_attr(node, "onCancel", zxv_bind(cancel, props));
  }
  return node;
}

zx_value mat_dialog(zx_value props) {
  return modal(props, "mui-dialog mui-modal-dialog", "dialog");
}

zx_value mat_modal(zx_value props) {
  return modal(props, "mui-modal", "presentation");
}

zx_value mat_drawer(zx_value props) {
  zx_value variant = m_optional(props, "variant", zxv_string("temporary"));
  zx_value node = u_is(variant, "temporary") ? modal(props, "mui-modal", "presentation")
                                             : part(props, "div", "");
  if (u_is_null(node)) {
    return node;
  }
  zx_value panel = u_node("div", "", u_get(node, "children"));
  zx_value classes = m_join(zxv_string("mui-drawer-panel mui-drawer-"),
                            m_optional(props, "anchor", zxv_string("left")));
  u_attr(panel, "className", classes);
  if (u_is(variant, "persistent") && !zxv_truth(u_get(props, "open"))) {
    u_attr(panel, "hidden", zxv_boolean(1));
  }
  u_set(node, "children", u_children(panel));
  return node;
}

zx_value mat_backdrop(zx_value props) {
  zx_value node =
      part(props, "div",
           zxv_truth(u_get(props, "invisible")) ? "mui-screen mui-clear-screen"
                                                : "mui-screen");
  u_attr(node, "aria-hidden", zxv_string("true"));
  if (!zxv_truth(u_get(props, "open"))) {
    u_attr(node, "style", zxv_string("visibility:hidden;opacity:0"));
  }
  return node;
}

zx_value mat_collapse(zx_value props) {
  int open = zxv_truth(u_get(props, "in"));
  if (!open && zxv_truth(u_get(props, "unmountOnExit"))) {
    return zxv_null();
  }
  zx_value node = part(props, "div", "mui-collapse");
  zx_value size = m_optional(props, "collapsedSize", zxv_string("0px"));
  if (zxv_is_number(size)) {
    size = m_add(size, "px");
  }
  int horizontal = u_is(u_get(props, "orientation"), "horizontal");
  if (!open) {
    u_attr(node, "style",
           m_join(zxv_string(horizontal ? "overflow:hidden;width:"
                                        : "overflow:hidden;height:"),
                  size));
  }
  return node;
}
