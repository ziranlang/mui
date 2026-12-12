#include "material.h"

static zx_value progress(zx_value props, int circular) {
  int determinate = u_is(u_get(props, "variant"), "determinate");
  double value = u_max(0, u_min(100, u_num(props, "value")));
  zx_value node =
      part(props, "span", circular ? "mui-progress-ring" : "mui-progress-line");
  u_attr(node, "role", zxv_string("progressbar"));
  if (determinate) {
    u_attr(node, "aria-valuenow", zxv_number(value));
    u_attr(node, "aria-valuemin", zxv_number(0));
    u_attr(node, "aria-valuemax", zxv_number(100));
  }
  if (circular) {
    double size = u_value_number(m_optional(props, "size", zxv_number(40)));
    double thickness = u_value_number(m_optional(props, "thickness", zxv_number(3.6)));
    zx_value circle = u_node("circle", "", zxv_undefined());
    u_attr(circle, "cx", zxv_number(22));
    u_attr(circle, "cy", zxv_number(22));
    u_attr(circle, "r", zxv_number((44 - thickness) / 2));
    u_attr(circle, "pathLength", zxv_number(100));
    u_attr(circle, "stroke-width", zxv_number(thickness));
    u_attr(circle, "stroke", zxv_string("currentColor"));
    u_attr(circle, "fill", zxv_string("none"));
    u_attr(circle, "stroke-dasharray", zxv_string("100 100"));
    u_attr(circle, "stroke-dashoffset", zxv_number(determinate ? 100 - value : 36));
    zx_value svg =
        u_node("svg", determinate ? "mui-ring-static" : "mui-ring-spin", circle);
    u_attr(svg, "viewBox", zxv_string("0 0 44 44"));
    u_attr(svg, "height", zxv_number(size));
    u_attr(svg, "width", zxv_number(size));
    u_set(node, "children", u_children(svg));
  } else {
    zx_value line = u_node("span", determinate ? "mui-bar" : "mui-bar mui-bar-slide",
                           zxv_undefined());
    if (determinate) {
      u_attr(line, "style", u_pixels("width:", value, "%"));
    }
    u_set(node, "children", u_children(line));
  }
  return node;
}

zx_value mat_circular_progress(zx_value props) {
  return progress(props, 1);
}

zx_value mat_linear_progress(zx_value props) {
  return progress(props, 0);
}

/* Keep the same child and its handlers mounted while animating visibility. */
static zx_value transition(zx_value props, const char *kind) {
  int entering = zxv_truth(u_get(props, "in"));
  if (!entering && zxv_truth(u_get(props, "unmountOnExit"))) {
    return zxv_null();
  }
  zx_value child = u_at(u_get(props, "children"), 0);
  if (!u_is_object(child)) {
    mui_error("A transition requires a single element child");
    return zxv_undefined();
  }
  zx_value attrs = u_get(child, "props"),
           classes = m_optional(attrs, "className", zxv_string(""));
  classes = m_add(m_add(classes, " mui-transition "), kind);
  if (!entering) {
    classes = m_add(classes, " mui-exit");
  }
  u_attr(child, "className", classes);
  double timeout = u_value_number(m_optional(props, "timeout", zxv_number(225)));
  zx_value style = m_optional(attrs, "style", zxv_string(""));
  u_attr(child, "style",
         u_number_suffix(m_add(style, ";--mui-transition-duration:"), timeout, "ms"));
  return child;
}

zx_value mat_fade(zx_value props) {
  return transition(props, "mui-fade");
}

zx_value mat_grow(zx_value props) {
  return transition(props, "mui-grow-transition");
}

zx_value mat_zoom(zx_value props) {
  return transition(props, "mui-zoom");
}

zx_value mat_slide(zx_value props) {
  zx_value direction = u_get(props, "direction");
  return transition(props, u_is(direction, "up")      ? "mui-slide-up"
                           : u_is(direction, "left")  ? "mui-slide-left"
                           : u_is(direction, "right") ? "mui-slide-right"
                                                      : "mui-slide-down");
}

zx_value mat_tooltip(zx_value props) {
  zx_value child = u_at(u_get(props, "children"), 0), title = u_get(props, "title");
  if (zxv_is_string(title)) {
    u_attr(child, "aria-label", title);
  }
  zx_value node = u_node("span", "mui-tip-anchor", child);
  zx_value open = u_get(props, "open");
  if (!u_is_undefined(open) && !zxv_truth(open)) {
    return node;
  }
  zx_value tip =
      u_node("span", zxv_truth(open) ? "mui-tip mui-tip-visible" : "mui-tip", title);
  u_attr(tip, "role", zxv_string("tooltip"));
  u_push(u_get(node, "children"), tip);
  return node;
}

zx_value mat_popover(zx_value props) {
  if (!zxv_truth(u_get(props, "open"))) {
    return zxv_null();
  }
  zx_value node = part(props, "div", "mui-positioned-paper");
  zx_value position = u_get(props, "anchorPosition");
  if (u_is(u_get(props, "anchorReference"), "anchorPosition") &&
      u_is_object(position)) {
    zx_value style = u_pixels("top:", u_num(position, "top"), "px;left:");
    u_attr(node, "style", u_number_suffix(style, u_num(position, "left"), "px"));
  }
  return node;
}

zx_value mat_menu_item(zx_value props) {
  zx_value node = part(props, "li", "mui-menu-entry");
  u_attr(node, "role", zxv_string("menuitem"));
  u_attr(node, "tabIndex", zxv_number(-1));
  u_set(node, "itemValue", u_get(props, "value"));
  if (zxv_truth(u_get(props, "disabled"))) {
    u_attr(node, "aria-disabled", zxv_string("true"));
    u_attr(node, "onClick", zxv_undefined());
  }
  return node;
}

zx_value mat_menu_list(zx_value props) {
  zx_value node = part(props, "ul", "mui-list mui-menu-list");
  u_attr(node, "role", zxv_string("menu"));
  zx_value entries = u_get(node, "children");
  for (size_t i = 0; i < u_length(entries); i++) {
    zx_value entry = u_at(entries, i);
    if (!u_is_object(entry) ||
        zxv_truth(u_get(u_get(entry, "props"), "aria-disabled"))) {
      continue;
    }
    u_attr(entry, "tabIndex", zxv_number(0));
    if (zxv_truth(u_get(props, "autoFocusItem"))) {
      u_attr(entry, "autoFocus", zxv_boolean(1));
    }
    break;
  }
  return node;
}

zx_value mat_menu(zx_value props) {
  zx_value node = mat_popover(props);
  if (u_is_null(node)) {
    return node;
  }
  zx_value list = zxv_object();
  u_set(list, "children", u_get(props, "children"));
  u_set(list, "autoFocusItem", m_optional(props, "autoFocus", zxv_boolean(1)));
  u_set(node, "children", u_children(mat_menu_list(list)));
  return node;
}
