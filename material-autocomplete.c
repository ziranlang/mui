#include "material.h"
#include "../text/ziran_text.h"

static int match_label(zx_value text, zx_value query) {
  size_t length = u_length(query), limit = u_length(text);
  for (size_t start = 0; start + length <= limit; ++start) {
    size_t n = 0;
    while (n < length && zx_text_fold_ascii(u_code(text, start + n)) ==
                             zx_text_fold_ascii(u_code(query, n))) {
      n++;
    }
    if (n == length) {
      return 1;
    }
  }
  return 0;
}

static zx_value update_query(zx_value model, zx_value args) {
  zx_value event = u_at(args, 0), text = u_get(u_get(event, "target"), "value");
  change_value(u_get(model, "input"), text);
  change_value(u_get(model, "open"), zxv_boolean(1));
  zx_value callback = u_get(u_get(model, "props"), "onInputChange");
  if (u_is_function(callback)) {
    zx_value params[] = {event, text, zxv_string("input")};
    u_call(callback, params, 3);
  }
  return zxv_undefined();
}

static zx_value dismiss_options(zx_value model, zx_value args) {
  (void)args;
  change_value(u_get(model, "open"), zxv_boolean(0));
  return zxv_undefined();
}

static zx_value accept_option(zx_value model, zx_value args) {
  zx_value owner = u_get(model, "owner"),
           callback = u_get(u_get(owner, "props"), "onChange");
  change_value(u_get(owner, "input"), u_get(model, "label"));
  dismiss_options(owner, args);
  if (u_is_function(callback)) {
    zx_value params[] = {u_at(args, 0), u_get(model, "value"),
                         zxv_string("selectOption")};
    u_call(callback, params, 3);
  }
  zxv_focus(u_get(owner, "id"));
  return zxv_undefined();
}

zx_value mat_autocomplete(zx_value props, zx_value hooks) {
  zx_value options = u_get(props, "options"), labeler = u_get(props, "getOptionLabel");
  zx_value id = m_optional(props, "id", zxv_call0(u_get(hooks, "id")));
  zx_value input = local_value(hooks, u_get(props, "inputValue"), zxv_string(""));
  zx_value open = local_value(hooks, u_get(props, "open"), zxv_boolean(0));
  zx_value model = zxv_object();
  u_set(model, "props", props);
  u_set(model, "input", input);
  u_set(model, "open", open);
  u_set(model, "id", id);
  zx_value params = zxv_object();
  u_set(params, "id", id);
  u_set(params, "disabled", u_get(props, "disabled"));
  u_set(params, "value", u_at(input, 0));
  u_set(params, "autoComplete", zxv_string("off"));
  u_set(params, "onChange", zxv_bind(update_query, model));
  u_set(params, "role", zxv_string("combobox"));
  u_set(params, "aria-autocomplete", zxv_string("list"));
  u_set(params, "aria-expanded", flag_text(zxv_truth(u_at(open, 0))));
  u_set(params, "aria-controls", m_add(id, "-listbox"));
  zx_value field = zxv_call1(u_get(props, "renderInput"), params);
  zx_value node = u_node("div", "mui-select-field", field);
  if (!zxv_truth(u_at(open, 0))) {
    return node;
  }
  u_attr(node, "onClickOutside", zxv_bind(dismiss_options, model));
  zx_value list = u_node("ul", "mui-select-choices mui-list", zxv_undefined());
  u_attr(list, "role", zxv_string("listbox"));
  u_attr(list, "id", m_add(id, "-listbox"));
  for (size_t i = 0; i < u_length(options); i++) {
    zx_value value = u_at(options, i), label = value;
    if (u_is_function(labeler)) {
      label = zxv_call1(labeler, value);
    } else if (u_is_object(value)) {
      label = u_get(value, "label");
    }
    if (!zxv_is_string(label)) {
      mui_error("Autocomplete option labels must be strings");
      return zxv_undefined();
    }
    if (!match_label(label, u_at(input, 0))) {
      continue;
    }
    zx_value option = u_node("li", "mui-menu-entry", label);
    u_attr(option, "id", u_number_suffix(m_add(id, "-option-"), i, ""));
    u_attr(option, "role", zxv_string("option"));
    u_attr(option, "aria-selected", flag_text(zxv_equal(u_get(props, "value"), value)));
    zx_value ctx = zxv_object();
    u_set(ctx, "owner", model);
    u_set(ctx, "label", label);
    u_set(ctx, "value", value);
    u_attr(option, "onClick", zxv_bind(accept_option, ctx));
    u_push(u_get(list, "children"), option);
  }
  if (!u_length(u_get(list, "children"))) {
    add_part(list, "li", "mui-no-options",
             m_optional(props, "noOptionsText", zxv_string("No options")));
  }
  u_push(u_get(node, "children"), list);
  return node;
}
