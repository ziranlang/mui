#include "material.h"

static void icon_visibility(zx_value node, int open) {
  if (u_is_object(node) && zxv_truth(u_get(node, "dialIcon"))) {
    u_attr(node, "data-open", flag_text(open));
  }
}

zx_value mat_speed_dial_icon(zx_value props) {
  zx_value node = part(props, "span", "mui-dial-icon");
  zx_value normal =
      m_optional(props, "icon", path_icon("M19 13h-6v6h-2v-6H5v-2h6V5h2v6h6v2z"));
  zx_value alternate = u_get(props, "openIcon");
  zx_value children = u_children(u_node("span", "mui-dial-closed-icon", normal));
  if (!u_is_undefined(alternate)) {
    u_push(children, u_node("span", "mui-dial-open-icon", alternate));
    u_attr(node, "data-alternate", zxv_string("true"));
  }
  u_set(node, "children", children);
  u_set(node, "dialIcon", zxv_boolean(1));
  icon_visibility(node, zxv_truth(u_get(props, "open")));
  return node;
}

zx_value mat_speed_dial_action(zx_value props) {
  zx_value node = action(props, zxv_string("mui-dial-option"));
  zx_value title = u_get(props, "title"), slots = u_get(props, "slotProps");
  if (u_is_object(slots) && u_is_object(u_get(slots, "tooltip"))) {
    title = m_optional(u_get(slots, "tooltip"), "title", title);
  }
  u_attr(node, "role", zxv_string("menuitem"));
  u_attr(node, "aria-label", m_optional(props, "aria-label", title));
  u_attr(node, "title", title);
  u_set(node, "children", u_children(u_get(props, "icon")));
  return node;
}

enum { ENTER_DIAL, LEAVE_DIAL, CLICK_DIAL, KEY_DIAL };

static zx_value dial_event(zx_value capture, zx_value args) {
  zx_value model = u_at(capture, 0), state = u_get(model, "open"),
           event = u_at(args, 0);
  int operation = u_int(capture, 1), open = zxv_truth(u_at(state, 0));
  if (operation == KEY_DIAL && !u_is(u_get(event, "key"), "Escape")) {
    return zxv_boolean(0);
  }
  int next = operation == CLICK_DIAL ? !open : operation == ENTER_DIAL;
  if (next == open) {
    return zxv_boolean(0);
  }
  change_value(state, zxv_boolean(next));
  zx_value callback = u_get(u_get(model, "props"), next ? "onOpen" : "onClose");
  if (u_is_function(callback)) {
    const char *reason = operation == KEY_DIAL     ? "escapeKeyDown"
                         : operation == CLICK_DIAL ? "toggle"
                         : next                    ? "mouseEnter"
                                                   : "mouseLeave";
    zxv_call2(callback, event, zxv_string(reason));
  }
  return zxv_boolean(1);
}

MATERIAL_CONTROL(mat_speed_dial) {
  zx_value state = local_value(hooks, u_get(props, "open"), zxv_boolean(0));
  zx_value id = zxv_call0(u_get(hooks, "id"));
  int open = zxv_truth(u_at(state, 0));
  zx_value model = zxv_object();
  u_set(model, "open", state);
  u_set(model, "props", props);
  zx_value root = part(props, "div", "mui-dial");
  u_attr(root, "data-direction", m_optional(props, "direction", zxv_string("up")));
  u_attr(root, "onPointerEnter", u_bind(dial_event, model, ENTER_DIAL, 0));
  u_attr(root, "onPointerLeave", u_bind(dial_event, model, LEAVE_DIAL, 0));
  u_attr(root, "onKeyDown", u_bind(dial_event, model, KEY_DIAL, 0));
  zx_value icon = u_get(props, "icon");
  icon_visibility(icon, open);
  zx_value button = u_node("button", "mui-dial-trigger", icon);
  u_attr(button, "aria-label", u_get(props, "ariaLabel"));
  u_attr(button, "type", zxv_string("button"));
  u_attr(button, "aria-expanded", flag_text(open));
  u_attr(button, "aria-controls", id);
  u_attr(button, "aria-haspopup", zxv_string("menu"));
  u_attr(button, "onClick", u_bind(dial_event, model, CLICK_DIAL, 0));
  zx_value options = u_node("div", "mui-dial-options", u_get(props, "children"));
  u_attr(options, "id", id);
  u_attr(options, "role", zxv_string("menu"));
  u_attr(options, "aria-label", u_get(props, "ariaLabel"));
  u_attr(options, "hidden", zxv_boolean(!open));
  zx_value children = u_children(button);
  u_push(children, options);
  u_set(root, "children", children);
  return root;
}
