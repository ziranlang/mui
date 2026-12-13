#include "mui.h"

enum {
  SCENE,
  PREVIOUS,
  NEXT,
  KEY,
  DOWN,
  MOVE,
  UP,
  CANCEL,
  POSITION,
  MULTIPLE,
  SWIPE,
  RELEASE
};

zx_value mui_carousel_state(void) {
  zx_value state = zxv_object();
  u_number(state, "current", -1);
  return state;
}

static void reconcile(zx_value props, int index, int count) {
  zx_value state = u_get(props, "state"), scope = u_read(props, "scope");
  int current = (int)u_num(state, "current");
  int changed =
      !zxv_equal(scope, u_get(state, "scope")) || count != u_num(state, "count");
  if (changed || current != index) {
    u_set(state, "dragging", zxv_boolean(0));
    u_set(state, "scope", scope);
    u_number(state, "count", count);
    u_number(state, "current", index);
  }
}

static int can_slide(zx_value props, int count) {
  return count > 1 && !zxv_truth(u_read(props, "reducedMotion"));
}

static zx_value scene(zx_value props, int index, int count) {
  zx_value slides = zxv_array();
  reconcile(props, index, count);
  if (index < 0 || index >= count) {
    return slides;
  }
  zx_value render = u_get(props, "render");
  if (!can_slide(props, count)) {
    u_push(slides, zxv_call2(render, zxv_number(index), zxv_boolean(1)));
    return slides;
  }
  // Keep all three slides in the same measured, clipped paint range.
  for (int side = -1; side <= 1; side++) {
    int next = (index + side + count) % count;
    zx_value layer = u_node("div", "mui-carousel-slide",
                            zxv_call2(render, zxv_number(next), zxv_boolean(!side)));
    if (side) {
      u_attr(layer, "aria-hidden", zxv_boolean(1));
    }
    u_push(slides, layer);
  }
  return slides;
}

static zx_value advance(zx_value props, int index, int count, int delta) {
  if (count < 2 || index < 0 || index >= count) {
    return zxv_boolean(0);
  }
  zxv_call1(u_get(props, "onChange"), zxv_number((index + delta + count) % count));
  return zxv_boolean(1);
}

static zx_value carousel_event(zx_value capture, zx_value args) {
  zx_value props = u_at(capture, 0), state = u_get(props, "state"),
           event = u_at(args, 0);
  int op = u_int(capture, 1);
  // Cancellations never select a slide or need release coordinates.
  if (op == CANCEL) {
    u_set(state, "dragging", zxv_boolean(0));
    return zxv_boolean(0);
  }
  int index = (int)u_num(props, "index"), count = (int)u_num(props, "count");
  if (op == SCENE) {
    return scene(props, index, count);
  }
  if (op == SWIPE) {
    return zxv_number(can_slide(props, count) ? 40 : 0);
  }
  if (op == MULTIPLE) {
    return zxv_boolean(count > 1);
  }
  if (op == POSITION) {
    return m_join(m_add(zxv_number(index + 1), " / "), zxv_number(count));
  }
  if (op == KEY) {
    zx_value key = u_get(event, "key");
    if (zxv_truth(u_get(event, "ctrlKey")) || zxv_truth(u_get(event, "altKey")) ||
        zxv_truth(u_get(event, "shiftKey")) || zxv_truth(u_get(event, "metaKey")) ||
        (!u_is(key, "ArrowLeft") && !u_is(key, "ArrowRight"))) {
      return zxv_boolean(0);
    }
    return advance(props, index, count, u_is(key, "ArrowLeft") ? -1 : 1);
  }
  if (op == PREVIOUS || op == NEXT) {
    return advance(props, index, count, op == PREVIOUS ? -1 : 1);
  }
  int grouped = u_is_function(u_get(props, "onStrongSwipe"));
  if (op == DOWN) {
    u_set(state, "dragging",
          zxv_boolean((count > 1 || (grouped && count == 1)) &&
                      u_num(event, "button") == 0));
    if (grouped) {
      u_number(state, "started", zxv_now());
      zx_value box = zxv_bounds(m_add(u_get(props, "id"), "-stage"));
      u_number(state, "width", zxv_truth(box) ? u_num(box, "width") : 0);
    }
    u_number(state, "x", u_num(event, "clientX"));
    u_number(state, "y", u_num(event, "clientY"));
    return zxv_boolean(0);
  }
  if (!zxv_truth(u_get(state, "dragging"))) {
    return zxv_boolean(0);
  }
  double dx = u_num(event, "clientX") - u_num(state, "x");
  double dy = u_num(event, "clientY") - u_num(state, "y");
  if (op == UP || (fabs(dy) > 12 && fabs(dy) >= fabs(dx))) {
    u_set(state, "dragging", zxv_boolean(0));
  }
  if ((op == RELEASE || op == UP) && index == u_num(state, "current") &&
      count == u_num(state, "count") &&
      zxv_equal(u_read(props, "scope"), u_get(state, "scope")) && fabs(dx) >= 40 &&
      fabs(dx) > 1.3 * fabs(dy)) {
    int direction = dx < 0 ? 1 : -1;
    // The retained strip reports release before settling. A single slide and
    // reduced motion have no strip, so they use the ordinary pointer-up time.
    if (grouped) {
      double width = u_num(state, "width"),
             elapsed = zxv_now() - u_num(state, "started");
      if (width > 0 && elapsed >= 0 && fabs(dx) >= u_max(80, width * .30) &&
          fabs(dx) >= width * .0016 * elapsed && fabs(dx) > 1.8 * fabs(dy)) {
        u_set(state, "dragging", zxv_boolean(0));
        zxv_call1(u_get(props, "onStrongSwipe"), zxv_number(direction));
        return zxv_boolean(1);
      }
    }
    if (op == UP) {
      return advance(props, index, count, direction);
    }
  }
  return zxv_boolean(0);
}

static zx_value arrow(zx_value props, int previous) {
  zx_value path = u_node("path", "", zxv_undefined());
  u_attr(path, "d", zxv_string(previous ? "M15 5L8 12L15 19" : "M9 5L16 12L9 19"));
  u_attr(path, "stroke", zxv_string("currentColor"));
  u_attr(path, "stroke-width", zxv_number(2));
  u_attr(path, "stroke-linecap", zxv_string("round"));
  u_attr(path, "stroke-linejoin", zxv_string("round"));
  u_attr(path, "fill", zxv_string("none"));
  zx_value icon = u_node("svg", "", path);
  u_attr(icon, "width", zxv_number(24));
  u_attr(icon, "height", zxv_number(24));
  u_attr(icon, "viewBox", zxv_string("0 0 24 24"));
  u_attr(icon, "aria-hidden", zxv_boolean(1));
  zx_value button = u_node("button", "mui-carousel-arrow", icon);
  u_attr(button, "id", m_add(u_get(props, "id"), previous ? "-previous" : "-next"));
  u_attr(button, "aria-label", u_get(props, previous ? "previousLabel" : "nextLabel"));
  if (u_is_function(u_get(props, "onStrongSwipe"))) {
    u_attr(button, "when", u_bind(carousel_event, props, MULTIPLE, 0));
  }
  u_attr(button, "onClick",
         u_bind(carousel_event, props, previous ? PREVIOUS : NEXT, 0));
  return button;
}

zx_value mui_carousel(zx_value props) {
  zx_value stage =
      u_node("div", "mui-carousel-stage", u_bind(carousel_event, props, SCENE, 0));
  u_attr(stage, "onPointerDown", u_bind(carousel_event, props, DOWN, 0));
  u_attr(stage, "onPointerMove", u_bind(carousel_event, props, MOVE, 0));
  u_attr(stage, "onPointerUp", u_bind(carousel_event, props, UP, 0));
  u_attr(stage, "onPointerCancel", u_bind(carousel_event, props, CANCEL, 0));
  int grouped = u_is_function(u_get(props, "onStrongSwipe"));
  if (grouped) {
    u_attr(stage, "onSwipeRelease", u_bind(carousel_event, props, RELEASE, 0));
  }
  u_attr(stage, "swipeThreshold", u_bind(carousel_event, props, SWIPE, 0));
  if (!u_is_undefined(u_get(props, "preloadImages"))) {
    m_copy(stage, props, "preloadImages");
  }
  u_attr(stage, "id", m_add(u_get(props, "id"), "-stage"));
  zx_value label =
      u_node("span", "mui-carousel-count", u_bind(carousel_event, props, POSITION, 0));
  u_attr(label, "aria-live", zxv_string("polite"));
  zx_value buttons[] = {arrow(props, 1), label, arrow(props, 0)};
  zx_value pager = u_node("div", "mui-carousel-pager", u_array(buttons, 3));
  if (!grouped) {
    u_attr(pager, "when", u_bind(carousel_event, props, MULTIPLE, 0));
  }
  zx_value parts[] = {stage, pager};
  zx_value node = u_node("div", "mui-carousel", u_array(parts, 2));
  m_copy(node, props, "id");
  u_attr(node, "role", zxv_string("region"));
  u_attr(node, "aria-label", u_get(props, "label"));
  u_attr(node, "tabIndex", zxv_number(0));
  u_attr(node, "onKeyDown", u_bind(carousel_event, props, KEY, 0));
  return node;
}
