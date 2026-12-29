#include "mui.h"

zx_value getOpenInteractionType(zx_value event) {
  if (!zxv_truth(event)) {
    return zxv_null();
  }
  zx_value type = u_get(event, "type");
  if (u_is(type, "mousedown") || u_is(type, "pointerdown") ||
      u_is(type, "touchstart")) {
    return zxv_string("pointer");
  }
  if (u_is(type, "keydown") ||
      (u_is(type, "click") && zxv_equal(u_get(event, "detail"), zxv_number(0)))) {
    return zxv_string("keyboard");
  }
  return zxv_null();
}

static zx_value search_key(zx_value text, zx_value config) {
  if (!zxv_equal(u_get(config, "ignoreCase"), zxv_boolean(0))) {
    text = zxv_method0(text, "toLowerCase");
  }
  if (zxv_equal(u_get(config, "ignoreAccents"), zxv_boolean(0))) {
    return text;
  }

  /* ZX LOCALE normalization operation, canonical decomposition (NFD). */
  enum { NORMALIZE = 22, NFD = 1 };

  zx_value decomposed = zxv_locale(NORMALIZE, zxv_list(zxv_number(NFD), text)),
           result = zxv_string("");
  for (size_t i = 0; i < u_length(decomposed); ++i) {
    unsigned c = u_code(decomposed, i);
    if (c < 0x300 || c > 0x36f) {
      result = zxv_concat(result, zxv_char(c));
    }
  }
  return result;
}

static zx_value filter_options(zx_value config, zx_value args) {
  zx_value options = u_at(args, 0), state = u_at(args, 1),
           input = u_get(state, "inputValue");
  if (zxv_truth(u_get(config, "trim"))) {
    input = zxv_method0(input, "trim");
  }
  input = search_key(input, config);
  zx_value label = m_optional(config, "stringify", u_get(state, "getOptionLabel")),
           limit = u_get(config, "limit");
  int prefix = u_is(u_get(config, "matchFrom"), "start");
  zx_value result = options;
  if (u_length(input)) {
    result = zxv_array();
    for (size_t i = 0; i < u_length(options); ++i) {
      zx_value item = u_at(options, i),
               text = search_key(zxv_call1(label, item), config);
      double at = zxv_as_number(zxv_method1(text, "indexOf", input));
      if (at == 0 || (!prefix && at > 0)) {
        u_push(result, item);
      }
      if (zxv_is_number(limit) && zxv_as_number(limit) > 0 &&
          u_length(result) == zxv_as_number(limit)) {
        break;
      }
    }
  }
  return zxv_is_number(limit) ? zxv_method2(result, "slice", zxv_number(0), limit)
                              : result;
}

zx_value mui_filter_options(zx_value config) {
  return zxv_bind(filter_options, m_default(config, zxv_object()));
}

static zx_value select_page(zx_value state, zx_value args) {
  zx_value target = u_get(state, "target"), change = u_get(state, "change");
  zxv_call1(u_get(state, "set"), target);
  if (u_is_function(change)) {
    zxv_call2(change, u_at(args, 0), target);
  }
  return zxv_undefined();
}

static void append_item(zx_value model, const char *type, zx_value target,
                        int disabled) {
  zx_value name = zxv_string(type);
  int selected = u_is(name, "page") && zxv_equal(target, u_get(model, "page"));
  zx_value context = zxv_record("target", target, "set", u_get(model, "set"), "change",
                                u_get(model, "change"));
  zx_value item =
      zxv_record("onClick", zxv_bind(select_page, context), "type", name, "page",
                 target, "selected", zxv_boolean(selected), "disabled",
                 zxv_boolean(disabled || zxv_truth(u_get(model, "disabled"))));
  if (u_is(name, "page")) {
    u_set(item, "aria-current", selected ? zxv_string("page") : zxv_undefined());
  }
  u_push(u_get(model, "items"), item);
}

static void pages(zx_value model, int first, int last) {
  for (int i = first; i <= last; ++i) {
    append_item(model, "page", zxv_number(i), 0);
  }
}

static int count_prop(zx_value props, const char *name) {
  return (int)u_value_number(m_optional(props, name, zxv_number(1)));
}

zx_value mui_pages(zx_value props, zx_value pair) {
  int page = u_at_number(pair, 0), count = count_prop(props, "count"),
      boundary = count_prop(props, "boundaryCount"),
      siblings = count_prop(props, "siblingCount");
  zx_value items = zxv_array(),
           model = zxv_record("page", u_at(pair, 0), "set", u_at(pair, 1), "change",
                              u_get(props, "onChange"), "disabled",
                              u_get(props, "disabled"), "items", items);
  int start =
      u_max(boundary + 2, u_min(page - siblings, count - boundary - 2 * siblings - 1));
  int end =
      u_min(count - boundary - 1, u_max(page + siblings, boundary + 2 * siblings + 2));
  if (zxv_truth(u_get(props, "showFirstButton"))) {
    append_item(model, "first", zxv_number(1), page <= 1);
  }
  if (!zxv_truth(u_get(props, "hidePrevButton"))) {
    append_item(model, "previous", zxv_number(page - 1), page <= 1);
  }
  pages(model, 1, u_min(boundary, count));
  if (start > boundary + 2) {
    append_item(model, "start-ellipsis", zxv_null(), 0);
  } else if (boundary + 1 < count - boundary) {
    pages(model, boundary + 1, boundary + 1);
  }
  pages(model, start, end);
  if (end < count - boundary - 1) {
    append_item(model, "end-ellipsis", zxv_null(), 0);
  } else if (count - boundary > boundary) {
    pages(model, count - boundary, count - boundary);
  }
  pages(model, u_max(count - boundary + 1, boundary + 1), count);
  if (!zxv_truth(u_get(props, "hideNextButton"))) {
    append_item(model, "next", zxv_number(page + 1), page >= count);
  }
  if (zxv_truth(u_get(props, "showLastButton"))) {
    append_item(model, "last", zxv_number(count), page >= count);
  }
  zx_value result = zxv_record("items", items), keys = zxv_keys(props);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value k = u_at(keys, i);
    if (!u_is(k, "boundaryCount") && !u_is(k, "componentName") && !u_is(k, "count") &&
        !u_is(k, "defaultPage") && !u_is(k, "disabled") && !u_is(k, "hideNextButton") &&
        !u_is(k, "hidePrevButton") && !u_is(k, "onChange") && !u_is(k, "page") &&
        !u_is(k, "showFirstButton") && !u_is(k, "showLastButton") &&
        !u_is(k, "siblingCount")) {
      zxv_set(result, k, zxv_get(props, k));
    }
  }
  return result;
}

zx_value mui_group_options(zx_value options, zx_value group_by) {
  if (!u_is_function(group_by)) {
    return options;
  }
  zx_value out = zxv_array(), last = zxv_undefined();
  for (size_t i = 0; i < u_length(options); ++i) {
    zx_value item = u_at(options, i), name = zxv_call1(group_by, item);
    if (!i || !zxv_equal(u_get(last, "group"), name)) {
      last = zxv_record("key", zxv_number(i), "index", zxv_number(i), "group", name,
                        "options", zxv_array());
      u_push(out, last);
    }
    u_push(u_get(last, "options"), item);
  }
  return out;
}
