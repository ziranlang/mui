#include "native.h"

ZxValue mui_progress(UiScope *s, double value, double min, double max) {
  if (!isfinite(value) || !isfinite(min) || !isfinite(max) || min >= max) {
    return zx_void();
  }
  double clamped = fmax(min, fmin(max, value)), span = max - min;
  double fraction = isfinite(span) ? (clamped - min) / span
                                   : (clamped / 2 - min / 2) / (max / 2 - min / 2);
  ZxValue result = u_object(s);
  u_number(s, result, "value", clamped);
  u_number(s, result, "min", min);
  u_number(s, result, "max", max);
  u_number(s, result, "percent", fraction * 100);
  return result;
}

ZxValue mui_buffered(UiScope *s, double value, double buffer, double min, double max) {
  ZxValue progress = mui_progress(s, value, min, max);
  ZxValue buffered = mui_progress(s, buffer, min, max);
  if (progress.type == ZX_VOID || buffered.type == ZX_VOID ||
      u_num(s, buffered, "value") < u_num(s, progress, "value")) {
    return zx_void();
  }
  ZxValue result = u_object(s);
  u_set(s, result, "progress", progress);
  u_set(s, result, "buffer", buffered);
  return result;
}

ZxValue mui_arc(UiScope *s, double percent, double thickness, double rotation) {
  if (!isfinite(percent) || percent < 0 || percent > 100 || !isfinite(thickness) ||
      thickness <= 0 || thickness >= 40 || !isfinite(rotation)) {
    return zx_void();
  }
  if (percent == 0) {
    return u_text(s, "");
  }
  double radius = (40 - thickness) / 2;
  double start = (fmod(rotation, 360) / 360) * 6.283185307179586;
  double start_x = 20 + radius * sin(start), start_y = 20 - radius * cos(start);
  ZxValue result = m_join(s, u_text(s, "M"), zx_number(start_x));
  result = m_join(s, m_add(s, result, " "), zx_number(start_y));
  result = m_join(s, m_add(s, result, " A"), zx_number(radius));
  result = m_join(s, m_add(s, result, " "), zx_number(radius));
  if (percent == 100) {
    result = m_join(s, m_add(s, result, " 0 0 1 "), zx_number(40 - start_x));
    result = m_join(s, m_add(s, result, " "), zx_number(40 - start_y));
    result = m_join(s, m_add(s, result, " A"), zx_number(radius));
    result = m_join(s, m_add(s, result, " "), zx_number(radius));
    result = m_join(s, m_add(s, result, " 0 0 1 "), zx_number(start_x));
    return m_join(s, m_add(s, result, " "), zx_number(start_y));
  }
  double angle = start + (percent * 6.283185307179586) / 100;
  result = m_join(s, m_add(s, result, percent > 50 ? " 0 1 1 " : " 0 0 1 "),
                  zx_number(20 + radius * sin(angle)));
  return m_join(s, m_add(s, result, " "), zx_number(20 - radius * cos(angle)));
}

ZxValue mui_linear_frame(UiScope *s, double elapsed, int reverse) {
  if (!isfinite(elapsed) || elapsed < 0) {
    return zx_void();
  }
  double position = (fmod(elapsed, 1800) / 1800) * 130 - 30;
  double before = fmax(0, position), end = fmin(100, position + 30);
  ZxValue result = u_object(s);
  u_number(s, result, "before", reverse ? 100 - end : before);
  u_number(s, result, "bar", end - before);
  u_number(s, result, "after", reverse ? before : 100 - end);
  return result;
}

ZxValue mui_circular_frame(UiScope *s, double elapsed) {
  if (!isfinite(elapsed) || elapsed < 0) {
    return zx_void();
  }
  double phase = fmod(elapsed, 1400) / 1400;
  ZxValue result = u_object(s);
  u_number(s, result, "percent", 5 + 35 * (1 - cos(phase * 6.283185307179586)));
  u_number(s, result, "rotation", phase * 360);
  return result;
}

static double argument(const ZxValue *args, size_t count, size_t at, double value) {
  return count > at && args[at].type != ZX_VOID ? args[at].number : value;
}

static UI_NATIVE(progress_value) {
  UI_SCOPE;
  UI_RETURN(mui_progress(s, args[0].number, argument(args, count, 1, 0),
                         argument(args, count, 2, 100)));
}

static UI_NATIVE(buffered_value) {
  UI_SCOPE;
  UI_RETURN(mui_buffered(s, args[0].number, args[1].number, argument(args, count, 2, 0),
                         argument(args, count, 3, 100)));
}

static UI_NATIVE(circular_path) {
  UI_SCOPE;
  UI_RETURN(mui_arc(s, args[0].number, argument(args, count, 1, 3.6),
                    argument(args, count, 2, 0)));
}

static UI_NATIVE(linear_frame) {
  UI_SCOPE;
  UI_RETURN(mui_linear_frame(s, args[0].number, count > 1 && zx_truth(args[1])));
}

static UI_NATIVE(circular_frame) {
  UI_SCOPE;
  UI_RETURN(mui_circular_frame(s, args[0].number));
}

void mui_progress_register(ZxRuntime *r) {
  zx_register_native(r, "mui.progressValue", progress_value);
  zx_register_native(r, "mui.bufferedProgressValue", buffered_value);
  zx_register_native(r, "mui.circularProgressPath", circular_path);
  zx_register_native(r, "mui.linearProgressFrame", linear_frame);
  zx_register_native(r, "mui.circularProgressFrame", circular_frame);
}
