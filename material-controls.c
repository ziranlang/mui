#include "material.h"

/* Disclosures and page selectors share the controlled/uncontrolled contract. */
static zx_value activate(zx_value context, zx_value args) {
  zx_value event = u_at(args, 0), next = u_get(context, "next");
  zx_value click = u_get(context, "click"), change = u_get(context, "change");
  if (u_is_function(click)) {
    zxv_call1(click, event);
  }
  change_value(u_get(context, "state"), next);
  if (u_is_function(change)) {
    zxv_call2(change, event, next);
  }
  return zxv_undefined();
}

static void bind_change(zx_value node, zx_value state, zx_value next, zx_value props) {
  zx_value context = zxv_object();
  u_set(context, "state", state);
  u_set(context, "next", next);
  u_set(context, "click", u_get(u_get(node, "props"), "onClick"));
  u_set(context, "change", u_get(props, "onChange"));
  u_attr(node, "onClick", zxv_bind(activate, context));
}

zx_value mat_accordion_summary(zx_value props) {
  zx_value node = action(props, zxv_string("mui-summary"));
  add_part(node, "span", "mui-summary-icon", u_get(props, "expandIcon"));
  return node;
}

MATERIAL_CONTROL(mat_accordion) {
  zx_value children = u_get(props, "children"), summary = u_at(children, 0);
  if (!u_is_object(summary)) {
    mui_error("Accordion requires a summary as its first child");
    return zxv_undefined();
  }
  zx_value state = local_value(hooks, u_get(props, "expanded"),
                               m_optional(props, "defaultExpanded", zxv_boolean(0)));
  int expanded = zxv_truth(u_at(state, 0));
  zx_value prefix = zxv_call0(u_get(hooks, "id")), attrs = u_get(summary, "props");
  zx_value id = m_optional(attrs, "id", m_add(prefix, "-summary"));
  zx_value body_id = m_optional(attrs, "aria-controls", m_add(prefix, "-panel"));
  u_attr(summary, "id", id);
  u_attr(summary, "aria-controls", body_id);
  u_attr(summary, "aria-expanded", flag_text(expanded));
  if (zxv_truth(u_get(props, "disabled"))) {
    u_attr(summary, "disabled", zxv_boolean(1));
    u_attr(summary, "tabIndex", zxv_number(-1));
  } else {
    bind_change(summary, state, zxv_boolean(!expanded), props);
  }
  zx_value region = u_node("div", "mui-panel-content", zxv_undefined());
  u_attr(region, "role", zxv_string("region"));
  u_attr(region, "id", body_id);
  u_attr(region, "aria-labelledby", id);
  u_attr(region, "hidden", zxv_boolean(!expanded));
  for (size_t i = 1; i < u_length(children); i++) {
    u_push(u_get(region, "children"), u_at(children, i));
  }
  zx_value node = part(props, "div", "mui-paper mui-disclosure");
  zx_value parts = u_children(u_node("h3", "mui-summary-heading", summary));
  u_push(parts, region);
  u_set(node, "children", parts);
  return node;
}

/* Direction -2 and 2 are the first and last page buttons, -1 and 1 the
 * previous and next ones, and 0 a numbered page. */
static void page_button(zx_value list, zx_value state, zx_value props, int page,
                        int direction, int count) {
  static const char *const labels[] = {"Go to first page", "Go to previous page", "",
                                       "Go to next page", "Go to last page"};
  static const char *const texts[] = {"«", "‹", "", "›", "»"};
  int active = page == u_at_number(state, 0);
  zx_value label = direction ? zxv_string(labels[direction + 2])
                             : u_pixels(active ? "page " : "Go to page ", page, "");
  zx_value button =
      u_node("button", "mui-page-number",
             direction ? zxv_string(texts[direction + 2]) : zxv_number(page));
  u_attr(button, "type", zxv_string("button"));
  u_attr(button, "aria-label", label);
  if (!direction && active) {
    u_attr(button, "aria-current", zxv_string("page"));
  }
  if (page < 1 || page > count || (direction && active) ||
      zxv_truth(u_get(props, "disabled"))) {
    u_attr(button, "disabled", zxv_boolean(1));
  } else {
    bind_change(button, state, zxv_number(page), props);
  }
  u_push(u_get(list, "children"), u_node("li", "", button));
}

MATERIAL_CONTROL(mat_pagination) {
  int count = (int)u_value_number(m_optional(props, "count", zxv_number(1)));
  zx_value state = local_value(hooks, u_get(props, "page"),
                               m_optional(props, "defaultPage", zxv_number(1)));
  int page = u_at_number(state, 0);
  zx_value node = part(props, "nav", "mui-pages");
  u_attr(node, "aria-label",
         m_optional(props, "aria-label", zxv_string("pagination navigation")));
  zx_value list = u_node("ul", "mui-page-list", zxv_undefined());
  if (zxv_truth(u_get(props, "showFirstButton"))) {
    page_button(list, state, props, 1, -2, count);
  }
  page_button(list, state, props, page - 1, -1, count);
  /* Keep one boundary and one sibling on each side for long lists. */
  int start = u_max(2, u_min(page - 1, count - 4));
  int end = u_min(count - 1, u_max(page + 1, 5));
  for (int i = 1; i <= count; i++) {
    if (count > 7 && ((i == 2 && start > 3) || (i == end + 1 && end < count - 2))) {
      u_push(u_get(list, "children"), u_node("li", "mui-ellipsis", zxv_string("…")));
      i = i == 2 ? start - 1 : count - 1;
    } else {
      page_button(list, state, props, i, 0, count);
    }
  }
  page_button(list, state, props, page + 1, 1, count);
  if (zxv_truth(u_get(props, "showLastButton"))) {
    page_button(list, state, props, count, 2, count);
  }
  u_set(node, "children", u_children(list));
  return node;
}

zx_value mat_tab_scroll_button(zx_value props) {
  int previous = u_is(u_get(props, "direction"), "left");
  int vertical = u_is(u_get(props, "orientation"), "vertical");
  zx_value button =
      action(props, zxv_string(vertical ? "mui-scroll-control mui-scroll-vertical"
                                        : "mui-scroll-control"));
  zx_value path = u_node("path", "", zxv_undefined());
  u_attr(path, "d", zxv_string(previous ? "M15 6l-6 6 6 6" : "M9 6l6 6-6 6"));
  u_attr(path, "stroke", zxv_string("currentColor"));
  u_attr(path, "stroke-width", zxv_number(2));
  u_attr(path, "fill", zxv_string("none"));
  zx_value svg = u_node("svg", "", path);
  u_attr(svg, "viewBox", zxv_string("0 0 24 24"));
  u_attr(svg, "width", zxv_number(20));
  u_attr(svg, "height", zxv_number(20));
  u_attr(svg, "aria-hidden", zxv_string("true"));
  if (vertical) {
    u_attr(svg, "style", zxv_string("transform:rotate(90deg)"));
  }
  u_attr(button, "aria-label",
         m_optional(props, "aria-label",
                    zxv_string(previous ? "Scroll back" : "Scroll forward")));
  u_set(button, "children", u_children(svg));
  return button;
}

static zx_value star(int selected) {
  zx_value path = u_node("path", "", zxv_undefined());
  u_attr(path, "d",
         zxv_string(
             "M12 2L15 8.6L22 9.3L16.8 14L18.3 21L12 17.4L5.7 21L7.2 14L2 9.3L9 8.6Z"));
  u_attr(path, "stroke", zxv_string("currentColor"));
  u_attr(path, "fill", zxv_string(selected ? "currentColor" : "none"));
  zx_value icon = u_node("svg", "", path);
  u_attr(icon, "aria-hidden", zxv_string("true"));
  u_attr(icon, "width", zxv_number(24));
  u_attr(icon, "height", zxv_number(24));
  u_attr(icon, "viewBox", zxv_string("0 0 24 24"));
  return icon;
}

static zx_value star_label(int count) {
  return u_pixels("", count, count == 1 ? " Star" : " Stars");
}

MATERIAL_CONTROL(mat_rating) {
  zx_value state = local_value(hooks, u_get(props, "value"),
                               m_optional(props, "defaultValue", zxv_number(0)));
  int value = u_at_number(state, 0),
      max = u_value_number(m_optional(props, "max", zxv_number(5)));
  zx_value name = m_optional(props, "name", zxv_call0(u_get(hooks, "id")));
  zx_value node = part(props, "span", "mui-stars");
  int read_only = zxv_truth(u_get(props, "readOnly"));
  if (read_only) {
    u_attr(node, "role", zxv_string("img"));
    u_attr(node, "aria-label", m_optional(props, "aria-label", star_label(value)));
  } else {
    u_attr(node, "role", zxv_string("radiogroup"));
  }
  zx_value items = zxv_array();
  for (int i = 1; i <= max; i++) {
    zx_value icon = star(i <= value);
    if (read_only) {
      u_push(items, icon);
      continue;
    }
    /* Choosing the current value again clears the rating. */
    zx_value input = u_node("input", "mui-rating-choice", zxv_undefined());
    u_attr(input, "type", zxv_string("radio"));
    u_attr(input, "name", name);
    u_attr(input, "value", zxv_number(i));
    u_attr(input, "checked", zxv_boolean(value == i));
    u_attr(input, "disabled", u_get(props, "disabled"));
    bind_change(input, state, value == i ? zxv_null() : zxv_number(i), props);
    zx_value label = u_node("label", "mui-star", input);
    u_push(u_get(label, "children"),
           u_node("span", "mui-visually-hidden", star_label(i)));
    u_push(u_get(label, "children"), icon);
    u_push(items, label);
  }
  if (!read_only && !zxv_truth(u_get(props, "disabled"))) {
    zx_value empty = u_node("input", "mui-rating-choice", zxv_undefined());
    u_attr(empty, "type", zxv_string("radio"));
    u_attr(empty, "name", name);
    u_attr(empty, "value", zxv_string(""));
    u_attr(empty, "checked", zxv_boolean(value == 0));
    bind_change(empty, state, zxv_null(), props);
    zx_value label = u_node("label", "mui-rating-empty", empty);
    u_push(u_get(label, "children"),
           u_node("span", "mui-visually-hidden",
                  m_optional(props, "emptyLabelText", zxv_string("Empty"))));
    u_push(items, label);
  }
  u_set(node, "children", items);
  return node;
}

static zx_value selection(zx_value ctx, zx_value args) {
  zx_value item = u_get(ctx, "item"), value = u_get(item, "itemValue"),
           props = u_get(ctx, "props");
  change_value(u_get(ctx, "state"), value);
  change_value(u_get(ctx, "open"), zxv_boolean(0));
  zx_value click = u_get(ctx, "click"), change = u_get(props, "onChange");
  if (u_is_function(click)) {
    zxv_call1(click, u_at(args, 0));
  }
  if (u_is_function(change)) {
    zx_value event = zxv_object(), target = zxv_object();
    u_set(target, "value", value);
    u_set(target, "name", u_get(props, "name"));
    u_set(event, "target", target);
    zxv_call2(change, event, item);
  }
  zxv_focus(u_get(ctx, "trigger"));
  return zxv_undefined();
}

static zx_value select_key(zx_value ctx, zx_value args) {
  zx_value key = u_get(u_at(args, 0), "key"), open = u_get(ctx, "open");
  if (u_is(key, "Escape") || u_is(key, "Tab")) {
    change_value(open, zxv_boolean(0));
    return zxv_boolean(u_is(key, "Escape"));
  }
  int step = u_is(key, "ArrowDown") ? 1 : u_is(key, "ArrowUp") ? -1 : 0;
  if (!step) {
    return zxv_boolean(0);
  }
  zx_value options = u_get(ctx, "options");
  int count = u_length(options), from = u_num(ctx, "index");
  for (int i = 1; i <= count; ++i) {
    zx_value option = u_at(options, (from + step * i + count) % count);
    zx_value attrs = u_get(option, "props");
    if (!u_is(u_get(attrs, "aria-disabled"), "true")) {
      zxv_call0(u_get(attrs, "onClick"));
      break;
    }
  }
  return zxv_boolean(1);
}

MATERIAL_CONTROL(mat_select) {
  zx_value state = local_value(hooks, u_get(props, "value"),
                               m_optional(props, "defaultValue", zxv_string("")));
  zx_value open = local_value(hooks, zxv_undefined(), zxv_boolean(0));
  zx_value id = m_optional(props, "id", zxv_call0(u_get(hooks, "id")));
  zx_value options = u_get(props, "children"), current = u_at(state, 0);
  zx_value button = action(props, zxv_string("mui-select-trigger"));
  int visible = zxv_truth(u_at(open, 0));
  u_attr(button, "role", zxv_string("combobox"));
  u_attr(button, "id", id);
  u_attr(button, "aria-haspopup", zxv_string("listbox"));
  u_attr(button, "aria-expanded", flag_text(visible));
  u_attr(button, "aria-controls", m_add(id, "-choices"));
  u_set(button, "children", zxv_array());
  bind_change(button, open, zxv_boolean(!visible), zxv_object());
  zx_value keyboard = zxv_object();
  u_set(keyboard, "open", open);
  u_set(keyboard, "options", options);
  u_number(keyboard, "index", -1);
  u_attr(button, "onKeyDown", zxv_bind(select_key, keyboard));
  zx_value input = u_node("input", "", zxv_undefined());
  u_attr(input, "type", zxv_string("hidden"));
  u_attr(input, "name", u_get(props, "name"));
  u_attr(input, "disabled", u_get(props, "disabled"));
  u_attr(input, "value", current);
  zx_value list = u_node("ul", "mui-list mui-select-choices", options);
  u_attr(list, "id", m_add(id, "-choices"));
  u_attr(list, "role", zxv_string("listbox"));
  u_attr(list, "hidden", zxv_boolean(!visible));
  for (size_t i = 0; i < u_length(options); i++) {
    zx_value item = u_at(options, i), attrs = u_get(item, "props");
    int selected = zxv_equal(u_get(item, "itemValue"), current);
    if (selected) {
      u_set(button, "children", u_get(item, "children"));
      u_number(keyboard, "index", i);
    }
    u_attr(item, "role", zxv_string("option"));
    u_attr(item, "aria-selected", flag_text(selected));
    if (u_is(u_get(attrs, "aria-disabled"), "true")) {
      continue;
    }
    zx_value ctx = zxv_object();
    u_set(ctx, "trigger", id);
    u_set(ctx, "item", item);
    u_set(ctx, "props", props);
    u_set(ctx, "click", u_get(attrs, "onClick"));
    u_set(ctx, "state", state);
    u_set(ctx, "open", open);
    u_attr(item, "onClick", zxv_bind(selection, ctx));
  }
  zx_value node = u_node("div", "mui-select-field", button);
  u_push(u_get(node, "children"), input);
  u_push(u_get(node, "children"), list);
  return node;
}
