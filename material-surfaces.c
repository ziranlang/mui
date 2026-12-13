#include "material.h"

static zx_value actions(zx_value props, int end) {
  zx_value classes = zxv_string(end ? "mui-actions mui-end-actions" : "mui-actions");
  if (!zxv_truth(u_get(props, "disableSpacing"))) {
    classes = m_add(classes, " mui-action-spacing");
  }
  return material_node(props, zxv_string("div"), classes);
}

zx_value mat_card_actions(zx_value props) {
  return actions(props, 0);
}

zx_value mat_accordion_actions(zx_value props) {
  return actions(props, 1);
}

zx_value mat_dialog_actions(zx_value props) {
  return actions(props, 1);
}

zx_value mat_card_action_area(zx_value props) {
  return action(props, zxv_string("mui-card-action-area"));
}

zx_value mat_card_content(zx_value props) {
  return part(props, "div", "mui-card-body");
}

zx_value mat_card_header(zx_value props) {
  zx_value node = part(props, "div", "mui-card-header");
  add_part(node, "div", "mui-header-avatar", u_get(props, "avatar"));
  zx_value body = u_node("div", "mui-grow", zxv_undefined());
  if (zxv_truth(u_get(props, "disableTypography"))) {
    zx_value title = u_get(props, "title"), subheader = u_get(props, "subheader");
    zx_value items = u_get(body, "children");
    if (!u_is_undefined(title) && !u_is_null(title)) {
      u_push(items, title);
    }
    if (!u_is_undefined(subheader) && !u_is_null(subheader)) {
      u_push(items, subheader);
    }
  } else {
    add_part(body, "span", "mui-header-title", u_get(props, "title"));
    add_part(body, "span", "mui-header-subtitle", u_get(props, "subheader"));
  }
  u_push(u_get(node, "children"), body);
  add_part(node, "div", "mui-header-action", u_get(props, "action"));
  return node;
}

zx_value mat_card_media(zx_value props) {
  zx_value node = part(props, "div", "mui-card-media");
  zx_value tag = u_get(node, "tag"),
           image = m_optional(props, "image", u_get(props, "src"));
  if (u_is(tag, "img") || u_is(tag, "video") || u_is(tag, "audio") ||
      u_is(tag, "picture") || u_is(tag, "iframe")) {
    u_attr(node, "src", image);
    m_copy(node, props, "alt");
  } else if (zxv_truth(image)) {
    u_attr(node, "style",
           m_add(m_join(zxv_string("background-image:url(\""), image), "\")"));
  }
  m_copy(node, props, "title");
  return node;
}

zx_value mat_accordion_details(zx_value props) {
  return part(props, "div", "mui-accordion-details");
}

zx_value mat_dialog_title(zx_value props) {
  return part(props, "h2", "mui-dialog-title mui-h6");
}

zx_value mat_dialog_content(zx_value props) {
  return part(props, "div",
              zxv_truth(u_get(props, "dividers"))
                  ? "mui-dialog-body mui-dialog-dividers"
                  : "mui-dialog-body");
}

zx_value mat_dialog_content_text(zx_value props) {
  return part(props, "p", "mui-dialog-copy mui-body1");
}

zx_value mat_alert_title(zx_value props) {
  return part(props, "div", "mui-alert-title");
}

zx_value mat_snackbar_content(zx_value props) {
  zx_value node = part(props, "div", "mui-toast-content");
  u_attr(node, "role", m_optional(props, "role", zxv_string("alert")));
  add_part(node, "div", "mui-grow", u_get(props, "message"));
  add_part(node, "div", "mui-toast-action", u_get(props, "action"));
  return node;
}

static zx_value snackbar_key(zx_value props, zx_value args) {
  zx_value event = u_at(args, 0);
  if (u_is(u_get(event, "key"), "Escape")) {
    zxv_call2(u_get(props, "onClose"), event, zxv_string("escapeKeyDown"));
  }
  return zxv_boolean(0);
}

zx_value mat_snackbar(zx_value props) {
  if (!zxv_truth(u_get(props, "open"))) {
    return zxv_null();
  }
  zx_value anchor = m_optional(props, "anchorOrigin", zxv_object());
  zx_value classes = m_join(zxv_string("mui-toast mui-toast-"),
                            m_optional(anchor, "vertical", zxv_string("bottom")));
  classes = m_join(m_add(classes, " mui-toast-"),
                   m_optional(anchor, "horizontal", zxv_string("left")));
  zx_value node = material_node(props, zxv_string("div"), classes);
  if (!u_length(u_get(node, "children"))) {
    zx_value content = zxv_object();
    u_set(content, "action", u_get(props, "action"));
    u_set(content, "message", u_get(props, "message"));
    u_push(u_get(node, "children"), mat_snackbar_content(content));
  }
  if (u_is_function(u_get(props, "onClose"))) {
    u_attr(node, "onDocumentKeyDown", zxv_bind(snackbar_key, props));
  }
  return node;
}

zx_value mat_avatar_group(zx_value props) {
  zx_value node = part(props, "div", "mui-avatar-group");
  zx_value children = u_get(node, "children"), shown = zxv_array();
  size_t count = u_length(children);
  double max = u_max(2, u_value_number(m_optional(props, "max", zxv_number(5))));
  double total = u_max(count, u_value_number(u_get(props, "total")));
  size_t visible = (size_t)u_min(count, total > max ? max - 1 : max);
  if (total > visible) {
    u_push(shown, u_node("div", "mui-avatar",
                         u_number_suffix(zxv_string("+"), total - visible, "")));
  }
  while (visible) {
    u_push(shown, u_at(children, --visible));
  }
  u_set(node, "children", shown);
  return node;
}

zx_value mat_badge(zx_value props) {
  zx_value node = part(props, "span", "mui-badge-anchor");
  zx_value content = u_get(props, "badgeContent");
  double max = u_value_number(m_optional(props, "max", zxv_number(99)));
  int dot = u_is(u_get(props, "variant"), "dot");
  if (zxv_truth(u_get(props, "invisible")) ||
      (!dot && zxv_equal(content, zxv_number(0)) &&
       !zxv_truth(u_get(props, "showZero")))) {
    return node;
  }
  if (zxv_is_number(content) && zxv_as_number(content) > max) {
    content = m_add(zxv_number(max), "+");
  }
  if (dot) {
    content = zxv_string("");
  }
  add_part(node, "span", dot ? "mui-badge-content mui-dot" : "mui-badge-content",
           content);
  return node;
}

static zx_value expand_crumbs(zx_value expanded, zx_value args) {
  (void)args;
  change_value(expanded, zxv_boolean(1));
  return zxv_undefined();
}

/* More items than maxItems collapse between the leading and trailing items
 * behind a button that expands the full path. */
MATERIAL_CONTROL(mat_breadcrumbs) {
  zx_value node = part(props, "nav", "mui-crumbs"),
           list = u_node("ol", "", zxv_undefined());
  zx_value items = zxv_array(), content = u_get(node, "children");
  for (size_t i = 0; i < u_length(content); i++) {
    zx_value item = u_at(content, i);
    if (!u_is_undefined(item) && !u_is_null(item) &&
        !u_is(zxv_typeof(item), "boolean")) {
      u_push(items, item);
    }
  }
  zx_value expanded = local_value(hooks, zxv_undefined(), zxv_boolean(0));
  double max = u_value_number(m_optional(props, "maxItems", zxv_number(8)));
  double before =
      u_value_number(m_optional(props, "itemsBeforeCollapse", zxv_number(1)));
  double after = u_value_number(m_optional(props, "itemsAfterCollapse", zxv_number(1)));
  size_t count = u_length(items);
  zx_value shown = items;
  if (!zxv_truth(u_at(expanded, 0)) && count > max && before + after < count) {
    zx_value more =
        u_node("button", "mui-crumb-more",
               path_icon("M6 10c-1.1 0-2 .9-2 2s.9 2 2 2 2-.9 2-2-.9-2-2-2zm12 "
                         "0c-1.1 0-2 .9-2 2s.9 2 2 2 2-.9 2-2-.9-2-2-2zm-6 "
                         "0c-1.1 0-2 .9-2 2s.9 2 2 2 2-.9 2-2-.9-2-2-2z"));
    u_attr(more, "type", zxv_string("button"));
    u_attr(more, "aria-label",
           m_optional(props, "expandText", zxv_string("Show path")));
    u_attr(more, "onClick", zxv_bind(expand_crumbs, expanded));
    shown = zxv_array();
    for (size_t i = 0; i < (size_t)before; i++) {
      u_push(shown, u_at(items, i));
    }
    u_push(shown, more);
    for (size_t i = count - (size_t)after; i < count; i++) {
      u_push(shown, u_at(items, i));
    }
  }
  zx_value separator = m_optional(props, "separator", zxv_string("/"));
  for (size_t i = 0; i < u_length(shown); i++) {
    if (i) {
      zx_value divider = u_node("li", "mui-crumb-separator", separator);
      u_attr(divider, "aria-hidden", zxv_string("true"));
      u_push(u_get(list, "children"), divider);
    }
    add_part(list, "li", "", u_at(shown, i));
  }
  u_set(node, "children", u_children(list));
  return node;
}

zx_value mat_list_item_avatar(zx_value props) {
  return part(props, "div", "mui-avatar-slot");
}

zx_value mat_list_item_icon(zx_value props) {
  return part(props, "div", "mui-icon-slot");
}

zx_value mat_list_item_secondary_action(zx_value props) {
  return part(props, "div", "mui-list-trailing");
}

zx_value mat_list_subheader(zx_value props) {
  return part(props, "li",
              zxv_truth(u_get(props, "disableSticky")) ? "mui-list-heading"
                                                       : "mui-list-heading mui-sticky");
}

zx_value mat_list_item_button(zx_value props) {
  zx_value node = action(props, zxv_string("mui-list-item mui-list-button"));
  if (u_is_undefined(u_get(props, "component")) &&
      u_is_undefined(u_get(props, "href"))) {
    u_set(node, "tag", zxv_string("div"));
    u_attr(node, "type", zxv_undefined());
    u_attr(node, "disabled", zxv_undefined());
    u_attr(node, "role", zxv_string("button"));
    int disabled = zxv_truth(u_get(props, "disabled"));
    u_attr(node, "tabIndex", zxv_number(disabled ? -1 : 0));
    if (disabled) {
      u_attr(node, "aria-disabled", zxv_string("true"));
      u_attr(node, "onClick", zxv_undefined());
    } else {
      u_attr(node, "onKeyDown", zxv_bind(activate_key, props));
    }
  }
  return node;
}

zx_value mat_list_item_text(zx_value props) {
  zx_value primary = u_get(props, "primary");
  if (u_is_null(primary) || u_is_undefined(primary)) {
    primary = material_children(props);
  }
  zx_value secondary = u_get(props, "secondary");
  int plain = zxv_truth(u_get(props, "disableTypography"));
  zx_value title = plain ? primary : u_node("span", "mui-body1", primary);
  zx_value children = u_is_null(secondary) || u_is_undefined(secondary)
                          ? zxv_list(title)
                      : plain ? zxv_list(title, secondary)
                              : zxv_list(title, u_node("p", "mui-body2", secondary));
  return material_content(props, zxv_string("div"),
                          zxv_string("mui-grow mui-item-text"), children);
}

static zx_value dimension(zx_value size) {
  return zxv_is_number(size) ? m_add(size, "px") : size;
}

zx_value mat_skeleton(zx_value props) {
  zx_value classes = m_join(zxv_string("mui-skeleton mui-skeleton-"),
                            m_optional(props, "variant", zxv_string("text")));
  if (zxv_truth(m_optional(props, "animation", zxv_boolean(1)))) {
    classes = m_add(classes, " mui-pulse");
  }
  zx_value node = material_node(props, zxv_string("span"), classes);
  zx_value style = m_join(zxv_string("width:"),
                          dimension(m_optional(props, "width", zxv_string("auto"))));
  u_attr(node, "style",
         m_join(m_add(style, ";height:"),
                dimension(m_optional(props, "height", zxv_string("1.2em")))));
  return node;
}
