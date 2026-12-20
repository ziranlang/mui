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
  if (!entering && timeout == 0) {
    style = m_add(style, ";visibility: hidden");
  }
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

/* The title names its child, or describes it with describeChild. */
MATERIAL_CONTROL(mat_tooltip) {
  zx_value child = u_at(u_get(props, "children"), 0), title = u_get(props, "title");
  zx_value id = m_optional(props, "id", zxv_call0(u_get(hooks, "id")));
  int shown = zxv_truth(u_get(props, "open"));
  if (zxv_truth(u_get(props, "describeChild"))) {
    if (shown) {
      u_attr(child, "aria-describedby", id);
    } else if (zxv_is_string(title)) {
      u_attr(child, "title", title);
    }
  } else if (zxv_is_string(title)) {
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
  u_attr(tip, "id", id);
  u_push(u_get(node, "children"), tip);
  return node;
}

/* Escape closes a popover. A menu also closes when Tab moves focus away. */
static zx_value popover_key(zx_value binding, zx_value args) {
  zx_value event = u_at(args, 0), key = u_get(event, "key");
  zx_value close = u_get(u_get(binding, "props"), "onClose");
  const char *reason = u_is(key, "Escape") ? "escapeKeyDown"
                       : u_is(key, "Tab") && zxv_truth(u_get(binding, "menu"))
                           ? "tabKeyDown"
                           : NULL;
  if (!reason || !u_is_function(close)) {
    return zxv_boolean(0);
  }
  zxv_call2(close, event, zxv_string(reason));
  return zxv_boolean(1);
}

static zx_value popover(zx_value props, int menu) {
  if (!zxv_truth(u_get(props, "open"))) {
    return zxv_null();
  }
  zx_value node = part(props, "div", "mui-positioned-paper");
  zx_value binding = zxv_object();
  u_set(binding, "props", props);
  u_set(binding, "menu", zxv_boolean(menu));
  u_attr(node, "onKeyDown", zxv_bind(popover_key, binding));
  zx_value position = u_get(props, "anchorPosition");
  if (u_is(u_get(props, "anchorReference"), "anchorPosition") &&
      u_is_object(position)) {
    zx_value style = u_pixels("top:", u_num(position, "top"), "px;left:");
    u_attr(node, "style", u_number_suffix(style, u_num(position, "left"), "px"));
  }
  return node;
}

zx_value mat_popover(zx_value props) {
  return popover(props, 0);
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

static zx_value item_text(zx_value node) {
  node = u_eval(node);
  if (zxv_is_string(node) || zxv_is_number(node)) {
    return zxv_to_string(node);
  }
  zx_value text = zxv_string("");
  zx_value children = zxv_is_array(node)  ? node
                      : u_is_object(node) ? u_get(node, "children")
                                          : zxv_array();
  for (size_t i = 0; i < u_length(children); i++) {
    text = zxv_concat(text, item_text(u_at(children, i)));
  }
  return text;
}

static int menu_entry(zx_value item) {
  if (!u_is_object(item)) {
    return 0;
  }
  zx_value attrs = u_get(item, "props");
  return u_is(u_get(attrs, "role"), "menuitem") &&
         !u_is(u_get(attrs, "aria-disabled"), "true");
}

/* A printable key moves to the next item whose text starts with it. */
static int menu_typeahead(zx_value items, int current, zx_value key) {
  int count = (int)u_length(items);
  zx_value letter = zxv_method0(key, "toLowerCase");
  for (int i = 1; i <= count; ++i) {
    zx_value item = u_at(items, (current + i) % count);
    if (!menu_entry(item)) {
      continue;
    }
    zx_value text = zxv_method0(zxv_method0(item_text(item), "trim"), "toLowerCase");
    if (zxv_truth(zxv_method1(text, "startsWith", letter))) {
      zxv_focus(u_get(u_get(item, "props"), "id"));
      return 1;
    }
  }
  return 0;
}

static zx_value menu_key(zx_value context, zx_value args) {
  zx_value event = u_at(args, 0), key = u_get(event, "key");
  zx_value items = u_get(context, "entries");
  int count = (int)u_length(items), current = (int)u_num(context, "index");
  int up = u_is(key, "ArrowUp"), down = u_is(key, "ArrowDown");
  int home = u_is(key, "Home"), end = u_is(key, "End");
  if (u_is(key, "Enter") || u_is(key, " ")) {
    zx_value click = u_get(u_get(u_at(items, current), "props"), "onClick");
    if (u_is_function(click)) {
      zxv_call1(click, event);
    }
    return zxv_boolean(1);
  }
  if (zxv_truth(u_get(event, "altKey")) || zxv_truth(u_get(event, "ctrlKey"))) {
    return zxv_boolean(0);
  }
  if (!(up || down || home || end)) {
    return zxv_boolean(u_length(key) == 1 && !u_is(key, " ") &&
                       menu_typeahead(items, current, key));
  }
  if (home || end) {
    current = home ? -1 : count;
  }
  for (int i = 1; i <= count; ++i) {
    int index = (current + (up || end ? -i : i) + count) % count;
    zx_value item = u_at(items, index);
    if (!u_is_object(item)) {
      continue;
    }
    zx_value attrs = u_get(item, "props");
    if (u_is(u_get(attrs, "role"), "menuitem") &&
        !u_is(u_get(attrs, "aria-disabled"), "true")) {
      zxv_focus(u_get(attrs, "id"));
      break;
    }
  }
  return zxv_boolean(1);
}

static zx_value menu_list(zx_value props, zx_value prefix) {
  zx_value node = part(props, "ul", "mui-list mui-menu-list");
  u_attr(node, "role", zxv_string("menu"));
  zx_value entries = u_get(node, "children");
  int first = 1;
  for (size_t i = 0; i < u_length(entries); i++) {
    zx_value entry = u_at(entries, i);
    if (!u_is_object(entry)) {
      continue;
    }
    zx_value attrs = u_get(entry, "props");
    if (!u_is(u_get(attrs, "role"), "menuitem") ||
        u_is(u_get(attrs, "aria-disabled"), "true")) {
      continue;
    }
    if (u_is_undefined(u_get(attrs, "id"))) {
      u_attr(entry, "id", u_number_suffix(m_add(prefix, "-item-"), i, ""));
    }
    zx_value context = zxv_object();
    u_set(context, "entries", entries);
    u_number(context, "index", i);
    u_attr(entry, "onKeyDown", zxv_bind(menu_key, context));
    if (first) {
      u_attr(entry, "tabIndex", zxv_number(0));
      if (zxv_truth(u_get(props, "autoFocusItem"))) {
        u_attr(entry, "autoFocus", zxv_boolean(1));
      }
      first = 0;
    }
  }
  return node;
}

MATERIAL_CONTROL(mat_menu_list) {
  return menu_list(props, zxv_call0(u_get(hooks, "id")));
}

MATERIAL_CONTROL(mat_menu) {
  zx_value id = zxv_call0(u_get(hooks, "id"));
  zx_value node = popover(props, 1);
  if (u_is_null(node)) {
    return node;
  }
  zx_value list = zxv_object();
  u_set(list, "children", u_get(props, "children"));
  u_set(list, "autoFocusItem", m_optional(props, "autoFocus", zxv_boolean(1)));
  u_set(node, "children", u_children(menu_list(list, id)));
  return node;
}

/* Anchor geometry is read through the shared ZX layout interface. The host
 * settles sibling measurements after patching and invalidates them on scroll. */
static zx_value popper_visible(zx_value context, zx_value args) {
  (void)args;
  zx_value anchor = u_read(context, "anchorEl");
  if (u_is_null(anchor) || u_is_undefined(anchor)) {
    return zxv_boolean(0);
  }
  zx_value id = zxv_is_string(anchor) ? anchor : u_get(anchor, "id");
  if (!zxv_is_string(id) || !u_length(id)) {
    mui_error("Popper requires an anchor with an element ID");
    return zxv_undefined();
  }
  zx_value box = zxv_bounds(id);
  u_set(context, "box", box);
  return zxv_boolean(u_is_object(box));
}

static zx_value popper_style(zx_value context, zx_value args) {
  (void)args;
  zx_value box = u_get(context, "box");
  zx_value placement = u_get(context, "placement");
  int top = u_is(placement, "top") || u_is(placement, "top-start") ||
            u_is(placement, "top-end");
  int bottom = u_is(placement, "bottom") || u_is(placement, "bottom-start") ||
               u_is(placement, "bottom-end");
  int left = u_is(placement, "left") || u_is(placement, "left-start") ||
             u_is(placement, "left-end");
  int right = u_is(placement, "right") || u_is(placement, "right-start") ||
              u_is(placement, "right-end");
  if (!top && !bottom && !left && !right) {
    mui_error("Popper placement must identify a side of the anchor");
    return zxv_undefined();
  }
  int start = u_is(placement, "top-start") || u_is(placement, "bottom-start") ||
              u_is(placement, "left-start") || u_is(placement, "right-start");
  int end = u_is(placement, "top-end") || u_is(placement, "bottom-end") ||
            u_is(placement, "left-end") || u_is(placement, "right-end");
  double alignment = start ? 0 : end ? 1 : 0.5;
  double x = u_num(box, "x") + u_num(box, "width") * (left ? 0 : right ? 1 : alignment);
  double y = u_num(box, "y") + u_num(box, "height") * (top      ? 0
                                                       : bottom ? 1
                                                                : alignment);
  double tx = left ? -100 : right ? 0 : -100 * alignment;
  double ty = top ? -100 : bottom ? 0 : -100 * alignment;
  zx_value style = u_pixels("position:fixed;left:", x, "px;top:");
  style = u_number_suffix(style, y, "px;transform:translate(");
  style = u_number_suffix(style, tx, "%,");
  style = u_number_suffix(style, ty, "%)");
  return style;
}

zx_value mat_popper(zx_value props) {
  if (!zxv_truth(u_get(props, "open"))) {
    if (!zxv_truth(u_get(props, "keepMounted"))) {
      return zxv_null();
    }
    zx_value hidden = part(props, "div", "mui-popper");
    u_attr(hidden, "role", m_optional(props, "role", zxv_string("tooltip")));
    u_attr(hidden, "style", zxv_string("display:none"));
    return hidden;
  }
  zx_value placement = m_optional(props, "placement", zxv_string("bottom"));
  /* A render can precede the anchor mount. Resolve it in the UI walk so
   * the bounds read participates in layout invalidation. */
  zx_value context =
      zxv_record("anchorEl", u_get(props, "anchorEl"), "placement", placement);
  zx_value tip = part(props, "div", "mui-popper");
  u_attr(tip, "role", m_optional(props, "role", zxv_string("tooltip")));
  u_attr(tip, "data-popper-placement", placement);
  u_attr(tip, "when", zxv_bind(popper_visible, context));
  u_attr(tip, "style", zxv_bind(popper_style, context));
  if (zxv_truth(u_get(props, "disablePortal"))) {
    return tip;
  }
  zx_value portal = u_node("div", "", tip);
  u_attr(portal, "portal", zxv_string("body"));
  return portal;
}
