#include "material.h"

zx_value mat_table(zx_value props) {
  return part(props, "table", "mui-data-table");
}

zx_value mat_table_container(zx_value props) {
  return part(props, "div", "mui-table-container");
}

zx_value mat_table_body(zx_value props) {
  return part(props, "tbody", "");
}

zx_value mat_table_footer(zx_value props) {
  return part(props, "tfoot", "mui-table-footer");
}

zx_value mat_table_row(zx_value props) {
  return part(props, "tr", zxv_truth(u_get(props, "hover")) ? "mui-highlight-row" : "");
}

/* Components are built inside out. Only cells without an explicit override
 * inherit header semantics from their enclosing section. */
zx_value mat_table_head(zx_value props) {
  zx_value node = part(props, "thead", "mui-table-head"),
           rows = u_get(node, "children");
  for (size_t r = 0; r < u_length(rows); r++) {
    zx_value row = u_at(rows, r);
    if (!u_is_object(row)) {
      continue;
    }
    zx_value cells = u_get(row, "children");
    for (size_t c = 0; c < u_length(cells); c++) {
      zx_value cell = u_at(cells, c);
      if (!u_is_object(cell) || !zxv_truth(u_get(cell, "sectionCell"))) {
        continue;
      }
      u_set(cell, "tag", zxv_string("th"));
      if (u_is_undefined(u_get(u_get(cell, "props"), "scope"))) {
        u_attr(cell, "scope", zxv_string("col"));
      }
    }
  }
  return node;
}

zx_value mat_table_cell(zx_value props) {
  zx_value node = part(props, "td", "mui-table-cell");
  u_set(node, "sectionCell", zxv_boolean(u_is_undefined(u_get(props, "component"))));
  const char *keys[] = {"scope", "colSpan", "rowSpan", "headers"};
  u_copy_attrs(node, props, keys, u_count(keys));
  zx_value direction = u_get(props, "sortDirection");
  if (zxv_truth(direction)) {
    u_attr(node, "aria-sort",
           zxv_string(u_is(direction, "desc") ? "descending" : "ascending"));
  }
  if (zxv_truth(u_get(props, "align"))) {
    u_attr(node, "style", m_join(zxv_string("text-align:"), u_get(props, "align")));
  }
  return node;
}

zx_value mat_table_sort_label(zx_value props) {
  int active = zxv_truth(u_get(props, "active"));
  zx_value node = action(props, zxv_string("mui-sort-label"));
  u_attr(node, "role", zxv_string("button"));
  if (active || !zxv_truth(u_get(props, "hideSortIcon"))) {
    zx_value path = u_node("path", "", zxv_undefined());
    u_attr(path, "d", zxv_string("M12 3 L4 11 L6 13 L11 8 V21 H13 V8 L18 13 L20 11 Z"));
    zx_value icon = u_node("svg", "mui-svg-icon", path);
    u_attr(icon, "aria-hidden", zxv_string("true"));
    u_attr(icon, "viewBox", zxv_string("0 0 24 24"));
    if (u_is(u_get(props, "direction"), "desc")) {
      u_attr(icon, "style", zxv_string("transform:rotate(180deg)"));
    }
    u_push(u_get(node, "children"), icon);
  }
  return node;
}

static zx_value change_page(zx_value state, zx_value args) {
  return zxv_call2(u_at(state, 0), u_at(args, 0), u_at(state, 1));
}

static zx_value page_actions(zx_value props) {
  double page = u_num(props, "page"), count = u_num(props, "count"),
         rows = u_num(props, "rowsPerPage");
  zx_value result = zxv_array(), label = u_get(props, "getItemAriaLabel");
  for (int next = 0; next <= 1; next++) {
    int disabled =
        next ? (rows < 0 || (count >= 0 && (page + 1) * rows >= count)) : page <= 0;
    zx_value button = u_node("button", "mui-icon-button", zxv_string(next ? "›" : "‹"));
    zx_value type = zxv_string(next ? "next" : "previous");
    zx_value text = u_is_function(label)
                        ? zxv_call1(label, type)
                        : zxv_string(next ? "Go to next page" : "Go to previous page");
    u_attr(button, "aria-label", text);
    u_attr(button, "type", zxv_string("button"));
    u_attr(button, "disabled",
           zxv_boolean(disabled || zxv_truth(u_get(props, "disabled"))));
    zx_value state = u_children(u_get(props, "onPageChange"));
    u_push(state, zxv_number(page + (next ? 1 : -1)));
    u_attr(button, "onClick", zxv_bind(change_page, state));
    u_push(result, button);
  }
  return result;
}

zx_value mat_table_pagination_actions(zx_value props) {
  zx_value node = part(props, "div", "mui-page-actions");
  u_set(node, "children", page_actions(props));
  return node;
}

zx_value mat_table_pagination(zx_value props) {
  double page = u_num(props, "page"), count = u_num(props, "count"),
         rows = u_num(props, "rowsPerPage");
  double from = count == 0 ? 0 : rows < 0 ? 1 : page * rows + 1;
  double to = rows < 0    ? count
              : count < 0 ? (page + 1) * rows
                          : u_min((page + 1) * rows, count);
  zx_value range = u_number_suffix(m_add(zxv_number(from), "–"), to, " of ");
  range = count < 0 ? u_number_suffix(m_add(range, "more than "), to, "")
                    : u_number_suffix(range, count, "");
  zx_value node = part(props, "td", "");
  zx_value bar = u_node("div", "mui-actions mui-end-actions", range);
  u_push(u_get(bar, "children"),
         u_node("div", "mui-page-actions", page_actions(props)));
  u_set(node, "children", u_children(bar));
  return node;
}
