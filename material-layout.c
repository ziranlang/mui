#include "material.h"

static zx_value gutters(zx_value props, zx_value classes) {
  return zxv_truth(u_get(props, "disableGutters")) ? m_add(classes, " mui-no-gutters")
                                                   : classes;
}

zx_value mat_container(zx_value props) {
  zx_value width = m_optional(props, "maxWidth", zxv_string("lg"));
  zx_value classes =
      m_join(zxv_string("mui-container mui-content-container mui-container-"), width);
  return material_node(props, zxv_string("div"), gutters(props, classes));
}

zx_value mat_toolbar(zx_value props) {
  zx_value classes = zxv_string(u_is(u_get(props, "variant"), "dense")
                                    ? "mui-toolbar mui-dense-toolbar"
                                    : "mui-toolbar");
  return material_node(props, zxv_string("div"), gutters(props, classes));
}

zx_value mat_app_bar(zx_value props) {
  zx_value node = part(props, "header", "mui-appbar mui-header");
  u_attr(node, "style",
         m_join(zxv_string("position:"),
                m_optional(props, "position", zxv_string("fixed"))));
  return node;
}

zx_value mat_grid(zx_value props) {
  int container = zxv_truth(u_get(props, "container"));
  zx_value node =
      part(props, "div", container ? "mui-grid-container" : "mui-grid-item");
  zx_value style = zxv_string("");
  if (container) {
    double columns = u_value_number(m_optional(props, "columns", zxv_number(12)));
    style = u_pixels("--mui-columns:", columns, ";");
    double gap = u_max(0, u_num(props, "spacing")) * 8;
    style = u_number_suffix(m_add(style, "--mui-grid-gap:"), gap,
                            "px;gap:var(--mui-grid-gap);");
  }
  zx_value size = u_get(props, "size");
  if (zxv_is_number(size)) {
    /* A span includes its internal gaps. Two half-width items and the gap
     * between them must still fit on one row. */
    style = u_number_suffix(
        m_add(style, "width:calc((100% + var(--mui-grid-gap,0px)) * "),
        zxv_as_number(size), " / var(--mui-columns,12) - var(--mui-grid-gap,0px))");
  } else if (u_is(size, "grow")) {
    style = m_add(style, "flex:1 1 0");
  }
  u_attr(node, "style", style);
  return node;
}

zx_value mat_scoped_css_baseline(zx_value props) {
  return part(props, "div", "mui mui-baseline");
}

zx_value mat_button_base(zx_value props) {
  zx_value node = action(props, zxv_string("mui-base-button"));
  M_FORWARD(u_get(node, "props"), props, "name");
  return node;
}

zx_value mat_icon_button(zx_value props) {
  return action(props, zxv_string("mui-icon-button"));
}

zx_value mat_fab(zx_value props) {
  zx_value classes = m_join(zxv_string("mui-fab mui-fab-"),
                            m_optional(props, "size", zxv_string("large")));
  if (u_is(u_get(props, "variant"), "extended")) {
    classes = m_add(classes, " mui-fab-extended");
  }
  return action(props, classes);
}

zx_value mat_button_group(zx_value props) {
  zx_value node =
      part(props, "div",
           u_is(u_get(props, "orientation"), "vertical") ? "mui-button-group mui-column"
                                                         : "mui-button-group");
  u_attr(node, "role", m_optional(props, "role", zxv_string("group")));
  if (zxv_truth(u_get(props, "disabled"))) {
    zx_value children = u_get(node, "children");
    for (size_t i = 0; i < u_length(children); i++) {
      zx_value child = u_at(children, i);
      if (u_is_object(child) && u_is(u_get(child, "tag"), "button")) {
        u_attr(child, "disabled", zxv_boolean(1));
      }
    }
  }
  return node;
}

zx_value mat_link(zx_value props) {
  zx_value classes = m_join(zxv_string("mui-link mui-underline-"),
                            m_optional(props, "underline", zxv_string("always")));
  zx_value node = material_node(props, zxv_string("a"), classes);
  const char *keys[] = {"href", "rel", "target", "download"};
  u_copy_attrs(node, props, keys, u_count(keys));
  return node;
}

zx_value mat_icon(zx_value props) {
  zx_value classes = m_join(zxv_string("material-icons mui-font-icon mui-icon-"),
                            m_optional(props, "fontSize", zxv_string("medium")));
  zx_value node = material_node(props, zxv_string("span"), classes);
  u_attr(node, "aria-hidden", zxv_string("true"));
  return node;
}

zx_value mat_svg_icon(zx_value props) {
  zx_value size = m_optional(props, "fontSize", zxv_string("medium"));
  zx_value node = material_node(props, zxv_string("svg"),
                                m_join(zxv_string("mui-svg-icon mui-icon-"), size));
  u_attr(node, "viewBox", m_optional(props, "viewBox", zxv_string("0 0 24 24")));
  u_attr(node, "focusable", zxv_string("false"));
  zx_value title = u_get(props, "titleAccess");
  if (zxv_truth(title)) {
    u_attr(node, "role", zxv_string("img"));
    add_part(node, "title", "", title);
  } else {
    u_attr(node, "aria-hidden", zxv_string("true"));
  }
  return node;
}

zx_value mat_image_list(zx_value props) {
  zx_value node = part(props, "ul", "mui-image-grid");
  double columns = u_value_number(m_optional(props, "cols", zxv_number(2)));
  double gap = u_value_number(m_optional(props, "gap", zxv_number(4)));
  zx_value style =
      u_pixels("grid-template-columns:repeat(", columns, ", minmax(0,1fr));gap:");
  style = u_number_suffix(style, gap, "px");
  zx_value height = u_get(props, "rowHeight");
  if (zxv_is_number(height)) {
    style =
        u_number_suffix(m_add(style, ";grid-auto-rows:"), zxv_as_number(height), "px");
  }
  u_attr(node, "style", style);
  return node;
}

zx_value mat_image_list_item(zx_value props) {
  zx_value node = part(props, "li", "mui-image-tile");
  double cols = u_value_number(m_optional(props, "cols", zxv_number(1)));
  double rows = u_value_number(m_optional(props, "rows", zxv_number(1)));
  zx_value style = u_pixels("grid-column-end:span ", cols, ";grid-row-end:span ");
  u_attr(node, "style", u_number_suffix(style, rows, ""));
  return node;
}

zx_value mat_image_list_item_bar(zx_value props) {
  zx_value classes = m_join(zxv_string("mui-caption-bar mui-caption-"),
                            m_optional(props, "position", zxv_string("bottom")));
  zx_value node = material_node(props, zxv_string("div"), classes);
  add_part(node, "div", "mui-subtitle1", u_get(props, "title"));
  add_part(node, "div", "mui-body2", u_get(props, "subtitle"));
  add_part(node, "div", "mui-caption-action", u_get(props, "actionIcon"));
  return node;
}

/* JSX lowers Material components to ZX nodes. Retain their public identity
 * separately from the native tag and attributes used for rendering. */
static zx_value named_node(zx_value state, zx_value args) {
  zx_value node = zxv_call(u_at(state, 0), args);
  if (u_is_object(node)) {
    u_set(node, "muiName", u_at(state, 1));
  }
  return node;
}

zx_value mui_named(zx_value component, zx_value name) {
  return zxv_bind(named_node, zxv_list(component, name));
}

zx_value isMuiElement(zx_value element, zx_value names) {
  if (!u_is_object(element)) {
    return zxv_boolean(0);
  }
  zx_value name = u_get(element, "muiName");
  return zxv_boolean(zxv_is_string(name) &&
                     zxv_as_number(zxv_method1(names, "indexOf", name)) >= 0);
}

static zx_value render_icon(zx_value path, zx_value args) {
  zx_value input = u_at(args, 0), keys = zxv_keys(input), props = zxv_object();
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i);
    zxv_set(props, key, zxv_get(input, key));
  }
  u_set(props, "children", u_children(path));
  return mat_svg_icon(props);
}

zx_value createSvgIcon(zx_value path, zx_value display_name) {
  (void)display_name;
  return zxv_bind(render_icon, path);
}
