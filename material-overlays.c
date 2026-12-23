#include "material.h"

static zx_value press_beside(zx_value props, zx_value args) {
  return zxv_call2(u_get(props, "onClose"), u_at(args, 0), zxv_string("backdropClick"));
}

static zx_value cancel(zx_value props, zx_value args) {
  if (zxv_truth(u_get(props, "disableEscapeKeyDown"))) {
    return zxv_undefined();
  }
  return zxv_call2(u_get(props, "onClose"), u_at(args, 0), zxv_string("escapeKeyDown"));
}

/* A closed modal that keeps its children mounted stays hidden in place. */
static zx_value modal(zx_value props, const char *classes, const char *role) {
  if (!zxv_truth(u_get(props, "open"))) {
    if (!zxv_truth(u_get(props, "keepMounted"))) {
      return zxv_null();
    }
    zx_value hidden = part(props, "div", classes);
    u_attr(hidden, "aria-hidden", zxv_string("true"));
    u_attr(hidden, "style", zxv_string("visibility:hidden"));
    return hidden;
  }
  zx_value node = part(props, "dialog", classes);
  u_attr(node, "open", u_get(props, "open"));
  u_attr(node, "role", m_optional(props, "role", zxv_string(role)));
  u_attr(node, "aria-modal", zxv_string("true"));
  u_attr(node, "closedby", zxv_string("any"));
  u_attr(node, "initialFocus", zxv_string("dialog"));
  if (u_is_function(u_get(props, "onClose"))) {
    u_attr(node, "onCancel", zxv_bind(cancel, props));
    u_attr(node, "onDismiss", zxv_bind(press_beside, props));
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

static zx_value mount_children(zx_value state, zx_value args) {
  (void)args;
  change_value(state, zxv_boolean(1));
  return zxv_boolean(1);
}

MATERIAL_CONTROL(mat_no_ssr) {
  zx_value ready = local_value(hooks, zxv_undefined(), zxv_boolean(0));
  if (!zxv_truth(u_get(props, "defer")) || zxv_truth(u_at(ready, 0))) {
    return u_get(props, "children");
  }
  zx_value node = u_node("span", "", u_get(props, "fallback"));
  u_attr(node, "onFrame", zxv_bind(mount_children, ready));
  return node;
}

zx_value mat_click_away_listener(zx_value props) {
  zx_value children = u_get(props, "children"), child = u_at(children, 0);
  if (u_length(children) != 1 || !u_is_object(child)) {
    mui_error("ClickAwayListener requires one element child");
    return zxv_undefined();
  }
  /* mouseEvent={false} turns off pointer clicks, the only ones a ZX host reports. */
  if (!zxv_equal(u_get(props, "mouseEvent"), zxv_boolean(0))) {
    u_attr(child, "onClickOutside", u_get(props, "onClickAway"));
  }
  return child;
}

zx_value mat_portal(zx_value props) {
  zx_value children = u_get(props, "children");
  if (zxv_truth(u_get(props, "disablePortal"))) {
    return children;
  }
  zx_value node = u_node("div", "", children);
  u_attr(node, "portal", zxv_string("body"));
  return node;
}

/* A touch gesture starts on the open panel or the closed edge. Keep its
 * origin across refreshes, and let scrolls on the other axis pass through. */
static zx_value swipe_start(zx_value model, zx_value args) {
  zx_value event = u_at(args, 0);
  if (u_is(u_get(event, "pointerType"), "mouse")) {
    return zxv_boolean(0);
  }
  u_set(u_get(model, "drag"), "origin", event);
  return zxv_boolean(1);
}

static zx_value swipe_cancel(zx_value model, zx_value args) {
  (void)args;
  u_set(u_get(model, "drag"), "origin", zxv_undefined());
  return zxv_boolean(0);
}

static zx_value swipe_end(zx_value model, zx_value args) {
  zx_value event = u_at(args, 0), origin = u_get(u_get(model, "drag"), "origin");
  if (!u_is_object(origin)) {
    return zxv_boolean(0);
  }
  swipe_cancel(model, args);
  zx_value props = u_get(model, "props"), anchor = u_get(model, "anchor");
  int open = zxv_truth(u_get(props, "open"));
  double dx = u_num(event, "clientX") - u_num(origin, "clientX");
  double dy = u_num(event, "clientY") - u_num(origin, "clientY");
  int horizontal = u_is(anchor, "left") || u_is(anchor, "right");
  double along = horizontal ? dx : dy, across = horizontal ? dy : dx;
  if (u_is(anchor, "right") || u_is(anchor, "bottom")) {
    along = -along;
  }
  if (open) {
    along = -along;
  }
  if (along < 40 || along < across || along < -across) {
    return zxv_boolean(0);
  }
  zxv_call1(u_get(props, open ? "onClose" : "onOpen"), event);
  return zxv_boolean(1);
}

/* A temporary swipeable drawer keeps its closed panel mounted, as in Material
 * UI, next to the edge area that opens it. */
MATERIAL_CONTROL(mat_swipeable_drawer) {
  zx_value drag = zxv_call1(u_get(hooks, "state"), zxv_object());
  zx_value anchor = m_optional(props, "anchor", zxv_string("left"));
  zx_value options = zxv_object(), keys = zxv_keys(props);
  for (size_t i = 0; i < u_length(keys); i++) {
    zxv_set(options, u_at(keys, i), zxv_get(props, u_at(keys, i)));
  }
  if (u_is_undefined(u_get(props, "keepMounted"))) {
    u_set(options, "keepMounted", zxv_boolean(1));
  }
  zx_value root = mat_drawer(options), surface;
  if (!zxv_truth(u_get(props, "open"))) {
    if (zxv_truth(u_get(props, "disableSwipeToOpen"))) {
      return root;
    }
    surface = u_node("div", "mui-swipe-edge", zxv_undefined());
    u_attr(surface, "aria-hidden", zxv_string("true"));
    root = u_is_null(root) ? surface : zxv_list(root, surface);
  } else {
    surface = u_at(u_get(root, "children"), 0);
  }
  zx_value model = zxv_object();
  u_set(model, "props", props);
  u_set(model, "drag", u_at(drag, 0));
  u_set(model, "anchor", anchor);
  u_attr(surface, "data-swipe-edge", anchor);
  u_attr(surface, "style",
         u_pixels("--mui-edge-width:",
                  u_value_number(m_optional(props, "swipeAreaWidth", zxv_number(20))),
                  "px"));
  u_attr(surface, "onPointerDown", zxv_bind(swipe_start, model));
  u_attr(surface, "onPointerUp", zxv_bind(swipe_end, model));
  u_attr(surface, "onPointerCancel", zxv_bind(swipe_cancel, model));
  return root;
}
