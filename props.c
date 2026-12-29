#include "mui.h"
#include <math.h>

static zx_value production_error(int code) {
  zx_value n = zxv_number(code);
  zx_value message = m_join(zxv_string("Minified MUI error #"), n);
  message =
      m_join(m_add(message, "; visit https://mui.com/production-error/?code="), n);
  zxv_throw(zxv_error(m_add(message, " for the full message.")));
  return zxv_undefined();
}

/* MUI retains these removed entry points as migration errors. */
zx_value makeStyles(void) {
  return production_error(14);
}

zx_value withStyles(void) {
  return production_error(15);
}

zx_value withTheme(void) {
  return production_error(16);
}

zx_value experimental_sx(void) {
  return production_error(19);
}

zx_value capitalize(zx_value text) {
  if (!zxv_is_string(text)) {
    return production_error(7);
  }
  if (!u_length(text)) {
    return text;
  }
  return m_join(zxv_method0(u_at(text, 0), "toUpperCase"),
                zxv_method1(text, "slice", zxv_number(1)));
}

zx_value setRef(zx_value ref, zx_value value) {
  if (u_is_function(ref)) {
    zxv_call1(ref, value);
  } else if (zxv_truth(ref)) {
    u_set(ref, "current", value);
  }
  return zxv_undefined();
}

/* As in the production package, prop validators have no development diagnostics. */
static zx_value validate(zx_value context, zx_value args) {
  (void)context;
  (void)args;
  return zxv_null();
}

static zx_value validator(zx_value context, zx_value args) {
  (void)context;
  (void)args;
  return zxv_bind(validate, zxv_null());
}

zx_value deprecatedPropType(zx_value check, zx_value reason) {
  return validator(check, reason);
}

zx_value requirePropFactory(zx_value name, zx_value component) {
  (void)name;
  (void)component;
  return zxv_bind(validator, zxv_null());
}

zx_value unsupportedProp(zx_value props, zx_value name, zx_value component,
                         zx_value location, zx_value full) {
  (void)component;
  (void)location;
  (void)full;
  return validate(props, name);
}

zx_value private_excludeVariablesFromRoot(zx_value prefix) {
  zx_value stem = zxv_string("--"), names = zxv_array();
  if (zxv_truth(prefix)) {
    stem = m_add(m_join(stem, prefix), "-");
  }
  for (int i = 0; i < 25; ++i) {
    u_push(names, m_join(m_add(stem, "overlays-"), zxv_number(i)));
  }
  u_push(names, m_add(stem, "palette-AppBar-darkBg"));
  u_push(names, m_add(stem, "palette-AppBar-darkColor"));
  return names;
}

static int has(zx_value text, const char *key) {
  return zxv_as_number(zxv_method1(text, "indexOf", zxv_string(key))) >= 0;
}

zx_value shouldSkipGeneratingVar(zx_value keys) {
  zx_value first = u_at(keys, 0), next = u_at(keys, 1);
  if (u_is(first, "palette") && zxv_is_string(next)) {
    return zxv_boolean(has(next, "mode") || has(next, "contrastThreshold") ||
                       has(next, "tonalOffset"));
  }
  return zxv_boolean(u_is(first, "motion") || u_is(first, "focusVisible") ||
                     u_is(first, "unstable_focusVisibleInsetOverrides") ||
                     has(first, "cssVarPrefix") || has(first, "colorSchemeSelector") ||
                     has(first, "modularCssLayers") || has(first, "rootSelector") ||
                     has(first, "typography") || has(first, "mixins") ||
                     has(first, "breakpoints") || has(first, "direction") ||
                     has(first, "transitions") ||
                     zxv_truth(zxv_method1(first, "endsWith", zxv_string("sxConfig"))));
}

static void merge(zx_value out, zx_value source) {
  if (!u_is_object(source)) {
    return;
  }
  zx_value keys = zxv_keys(source);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i);
    zxv_set(out, key, zxv_get(source, key));
  }
}

zx_value private_createMixins(zx_value breakpoints, zx_value mixins) {
  zx_value up = u_get(breakpoints, "up"), bar = zxv_record("minHeight", zxv_number(56));
  zxv_set(bar, zxv_call1(up, zxv_string("xs")),
          zxv_record("@media (orientation: landscape)",
                     zxv_record("minHeight", zxv_number(48))));
  zxv_set(bar, zxv_call1(up, zxv_string("sm")),
          zxv_record("minHeight", zxv_number(64)));
  zx_value result = zxv_record("toolbar", bar);
  merge(result, mixins);
  return result;
}

static zx_value invoke_pair(zx_value pair, zx_value args) {
  zxv_call(u_at(pair, 0), args);
  zxv_call(u_at(pair, 1), args);
  return zxv_undefined();
}

static zx_value append_class(zx_value text, zx_value name) {
  if (!zxv_truth(name)) {
    return text;
  }
  return zxv_truth(text) ? m_join(m_add(text, " "), name) : name;
}

static void append_sx(zx_value array, zx_value source) {
  if (!zxv_is_array(source)) {
    u_push(array, source);
    return;
  }
  for (size_t i = 0; i < u_length(source); ++i) {
    u_push(array, u_at(source, i));
  }
}

static zx_value combine(zx_value external, zx_value defaults, zx_value owner) {
  zx_value result = zxv_object();
  merge(result, defaults);
  merge(result, external);
  zx_value classes = append_class(owner, u_get(defaults, "className"));
  classes = append_class(classes, u_get(external, "className"));
  if (zxv_truth(classes)) {
    u_set(result, "className", classes);
  }
  zx_value keys = zxv_keys(defaults);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i), a = zxv_get(external, key),
             b = zxv_get(defaults, key);
    if (!zxv_truth(a) || !zxv_truth(b)) {
      continue;
    }
    if (u_is(key, "style")) {
      zx_value style = zxv_object();
      merge(style, b);
      merge(style, a);
      u_set(result, "style", style);
    } else if (u_is(key, "sx")) {
      zx_value sx = zxv_array();
      append_sx(sx, b);
      append_sx(sx, a);
      u_set(result, "sx", sx);
    } else if (u_is_function(a) && u_is_function(b) && u_length(key) > 2 &&
               u_code(key, 2) >= 'A' && u_code(key, 2) <= 'Z' &&
               zxv_truth(zxv_method1(key, "startsWith", zxv_string("on")))) {
      zxv_set(result, key, zxv_bind(invoke_pair, zxv_list(a, b)));
    }
  }
  return result;
}

static zx_value resolve_slots(zx_value pair, zx_value args) {
  zx_value owner = u_at(args, 0), external = u_at(pair, 0), defaults = u_at(pair, 1);
  if (u_is_function(defaults)) {
    defaults = zxv_call1(defaults, owner);
  }
  if (u_is_function(external)) {
    zx_value state = zxv_object();
    merge(state, owner);
    merge(state, defaults);
    external = zxv_call1(external, state);
  }
  return combine(external, defaults,
                 u_is_object(owner) ? u_get(owner, "className") : zxv_undefined());
}

zx_value mergeSlotProps(zx_value external, zx_value defaults) {
  if (!zxv_truth(external)) {
    return defaults;
  }
  if (u_is_function(external) || u_is_function(defaults)) {
    return zxv_bind(resolve_slots, zxv_list(external, defaults));
  }
  return combine(external, defaults, zxv_undefined());
}

static zx_value auto_duration(zx_value state, zx_value args) {
  (void)state;
  double height = u_at_number(args, 0);
  if (!height) {
    return zxv_number(0);
  }
  double x = height / 36;
  return zxv_number(u_min(3000, floor((4 + 15 * pow(x, 0.25) + x / 5) * 10 + 0.5)));
}

static zx_value milliseconds(zx_value value) {
  if (zxv_is_string(value)) {
    return value;
  }
  return u_number_suffix(zxv_string(""), floor(zxv_as_number(value) + 0.5), "ms");
}

static zx_value transition_value(zx_value state, zx_value args) {
  zx_value properties = m_default(u_at(args, 0), zxv_string("all"));
  if (!zxv_is_array(properties)) {
    properties = zxv_list(properties);
  }
  zx_value options = m_default(u_at(args, 1), zxv_object());
  zx_value duration =
      m_optional(options, "duration", u_get(u_get(state, "duration"), "standard"));
  zx_value easing =
      m_optional(options, "easing", u_get(u_get(state, "easing"), "easeInOut"));
  zx_value delay = m_optional(options, "delay", zxv_number(0));
  zx_value suffix = m_join(m_add(milliseconds(duration), " "), easing);
  suffix = m_join(m_add(suffix, " "), milliseconds(delay));
  zx_value result = zxv_string("");
  for (size_t i = 0; i < u_length(properties); ++i) {
    if (i) {
      result = m_add(result, ",");
    }
    result = m_join(m_add(m_join(result, u_at(properties, i)), " "), suffix);
  }
  return result;
}

zx_value mui_transitions(zx_value input, zx_value durations, zx_value curves) {
  zx_value result = zxv_object(), duration = zxv_object(), easing = zxv_object();
  if (!u_is_object(input)) {
    input = zxv_object();
  }
  merge(duration, durations);
  merge(duration, u_get(input, "duration"));
  merge(easing, curves);
  merge(easing, u_get(input, "easing"));
  zx_value state = zxv_record("duration", duration, "easing", easing);
  u_set(result, "getAutoHeightDuration", zxv_bind(auto_duration, zxv_null()));
  u_set(result, "create", zxv_bind(transition_value, state));
  zx_value keys = zxv_keys(input);
  for (size_t i = 0; i < u_length(keys); ++i) {
    zx_value key = u_at(keys, i);
    if (!u_is(key, "reducedMotion")) {
      zxv_set(result, key, zxv_get(input, key));
    }
  }
  merge(result, state);
  return result;
}
