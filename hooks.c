#include "mui.h"

static zx_value update_handler(zx_value state, zx_value args) {
  (void)args;
  u_set(u_get(state, "ref"), "current", u_get(state, "handler"));
  return zxv_undefined();
}

static zx_value call_handler(zx_value ref, zx_value args) {
  return zxv_call(u_get(ref, "current"), args);
}

zx_value mui_event_callback(zx_value handler, zx_value use_ref, zx_value effect) {
  zx_value ref = zxv_call1(use_ref, handler);
  zxv_call1(effect,
            zxv_bind(update_handler, zxv_record("ref", ref, "handler", handler)));
  return u_get(zxv_call1(use_ref, zxv_bind(call_handler, ref)), "current");
}

static zx_value set_uncontrolled(zx_value state, zx_value args) {
  if (!zxv_truth(u_get(state, "controlled"))) {
    zxv_call1(u_get(state, "set"), u_at(args, 0));
  }
  return zxv_undefined();
}

zx_value mui_controlled(zx_value props, zx_value use_ref, zx_value use_state,
                        zx_value callback) {
  zx_value value = u_get(props, "controlled");
  zx_value controlled =
      u_get(zxv_call1(use_ref, zxv_boolean(!u_is_undefined(value))), "current");
  zx_value pair = zxv_call1(use_state, u_get(props, "default"));
  zx_value set = zxv_bind(set_uncontrolled,
                          zxv_record("controlled", controlled, "set", u_at(pair, 1)));
  return zxv_list(zxv_truth(controlled) ? value : u_at(pair, 0),
                  zxv_call2(callback, set, zxv_array()));
}

static zx_value fork_update(zx_value state, zx_value args) {
  zx_value holder = u_get(state, "holder"), previous = u_get(holder, "current");
  for (size_t i = 0; i < u_length(previous); ++i) {
    zx_value entry = u_at(previous, i), cleanup = u_get(entry, "cleanup"),
             ref = u_get(entry, "ref");
    if (u_is_function(cleanup)) {
      zxv_call0(cleanup);
    } else if (u_is_function(ref)) {
      zxv_call1(ref, zxv_null());
    } else {
      u_set(ref, "current", zxv_null());
    }
  }
  zx_value next = zxv_array(), value = u_at(args, 0), refs = u_get(state, "refs");
  u_set(holder, "current", next);
  if (!u_is_null(value) && !u_is_undefined(value)) {
    for (size_t i = 0; i < u_length(refs); ++i) {
      zx_value ref = u_at(refs, i), cleanup = zxv_undefined();
      if (!zxv_truth(ref)) {
        continue;
      }
      if (u_is_function(ref)) {
        cleanup = zxv_call1(ref, value);
      } else {
        u_set(ref, "current", value);
      }
      u_push(next, zxv_record("ref", ref, "cleanup", cleanup));
    }
  }
  return zxv_undefined();
}

zx_value mui_fork_ref(zx_value refs, zx_value holder, zx_value callback) {
  zx_value fn = zxv_bind(fork_update, zxv_record("refs", refs, "holder", holder));
  zx_value stable = zxv_call2(callback, fn, refs);
  for (size_t i = 0; i < u_length(refs); ++i) {
    if (zxv_truth(u_at(refs, i))) {
      return stable;
    }
  }
  return zxv_null();
}

static zx_value run_chain(zx_value handlers, zx_value args) {
  for (size_t i = 0; i < u_length(handlers); ++i) {
    zx_value handler = u_at(handlers, i);
    if (!u_is_null(handler) && !u_is_undefined(handler)) {
      zxv_call(handler, args);
    }
  }
  return zxv_undefined();
}

zx_value mui_chain(zx_value handlers) {
  return zxv_bind(run_chain, handlers);
}
