#include "material.h"

zx_value mat_label_root(zx_value props) {
  zx_value node = part(props, "label", "mui-label-root");
  u_attr(node, "for", m_optional(props, "htmlFor", u_get(props, "for")));
  return node;
}

static zx_value slider_part(zx_value props, const char *name) {
  zx_value node = material_node(props, zxv_string("span"), zxv_string(name));
  zx_value state = u_get(props, "ownerState");
  if (!u_is_object(state)) {
    state = props;
  }
  u_attr(node, "data-orientation", u_get(state, "orientation"));
  u_attr(node, "data-size", u_get(state, "size"));
  return node;
}

zx_value mat_slider_root(zx_value props) {
  return slider_part(props, "mui-slider-root");
}

zx_value mat_slider_thumb(zx_value props) {
  return slider_part(props, "mui-slider-thumb");
}

zx_value mat_slider_rail(zx_value props) {
  return slider_part(props, "mui-slider-rail");
}

zx_value mat_slider_track(zx_value props) {
  return slider_part(props, "mui-slider-track");
}

zx_value mat_slider_mark(zx_value props) {
  return slider_part(props, zxv_truth(u_get(props, "markActive"))
                                ? "mui-slider-mark mui-mark-active"
                                : "mui-slider-mark");
}

zx_value mat_slider_mark_label(zx_value props) {
  return slider_part(props, zxv_truth(u_get(props, "markLabelActive"))
                                ? "mui-slider-mark-label mui-mark-active"
                                : "mui-slider-mark-label");
}

zx_value mat_slider_value_label(zx_value props) {
  zx_value child = u_at(material_children(props), 0);
  if (!zxv_truth(child)) {
    return zxv_null();
  }
  zx_value children = zxv_array(), original = u_get(child, "children");
  for (size_t i = 0; i < u_length(original); ++i) {
    u_push(children, u_at(original, i));
  }
  zx_value label = u_node("span", "MuiSlider-valueLabelLabel", u_get(props, "value"));
  zx_value circle = u_node("span", "MuiSlider-valueLabelCircle", label);
  zx_value classes = zxv_string("mui-slider-value");
  if (zxv_truth(u_get(props, "open"))) {
    classes = m_add(classes, " MuiSlider-valueLabelOpen");
  }
  zx_value offset =
      material_content(props, zxv_string("span"), classes, u_children(circle));
  u_attr(offset, "aria-hidden", zxv_string("true"));
  u_push(children, offset);
  return u_element(u_get(child, "tag"), u_get(child, "props"), children);
}
