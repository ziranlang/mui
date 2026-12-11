#include "mui.h"

zx_value mui_progress(double value, double min, double max) {
  if (!u_is_finite(value) || !u_is_finite(min) || !u_is_finite(max) || min >= max) {
    return zxv_undefined();
  }
  double clamped = u_max(min, u_min(max, value)), span = max - min;
  double fraction = u_is_finite(span) ? (clamped - min) / span
                                      : (clamped / 2 - min / 2) / (max / 2 - min / 2);
  zx_value result = zxv_object();
  u_number(result, "value", clamped);
  u_number(result, "min", min);
  u_number(result, "max", max);
  u_number(result, "percent", fraction * 100);
  return result;
}

zx_value mui_buffered(double value, double buffer, double min, double max) {
  zx_value progress = mui_progress(value, min, max);
  zx_value buffered = mui_progress(buffer, min, max);
  if (u_is_undefined(progress) || u_is_undefined(buffered) ||
      u_num(buffered, "value") < u_num(progress, "value")) {
    return zxv_undefined();
  }
  zx_value result = zxv_object();
  u_set(result, "progress", progress);
  u_set(result, "buffer", buffered);
  return result;
}

zx_value mui_arc(double percent, double thickness, double rotation) {
  if (!u_is_finite(percent) || percent < 0 || percent > 100 ||
      !u_is_finite(thickness) || thickness <= 0 || thickness >= 40 ||
      !u_is_finite(rotation)) {
    return zxv_undefined();
  }
  if (percent == 0) {
    return zxv_string("");
  }
  double radius = (40 - thickness) / 2;
  double start = (fmod(rotation, 360) / 360) * 6.283185307179586;
  double start_x = 20 + radius * sin(start), start_y = 20 - radius * cos(start);
  zx_value result = m_join(zxv_string("M"), zxv_number(start_x));
  result = m_join(m_add(result, " "), zxv_number(start_y));
  result = m_join(m_add(result, " A"), zxv_number(radius));
  result = m_join(m_add(result, " "), zxv_number(radius));
  if (percent == 100) {
    result = m_join(m_add(result, " 0 0 1 "), zxv_number(40 - start_x));
    result = m_join(m_add(result, " "), zxv_number(40 - start_y));
    result = m_join(m_add(result, " A"), zxv_number(radius));
    result = m_join(m_add(result, " "), zxv_number(radius));
    result = m_join(m_add(result, " 0 0 1 "), zxv_number(start_x));
    return m_join(m_add(result, " "), zxv_number(start_y));
  }
  double angle = start + (percent * 6.283185307179586) / 100;
  result = m_join(m_add(result, percent > 50 ? " 0 1 1 " : " 0 0 1 "),
                  zxv_number(20 + radius * sin(angle)));
  return m_join(m_add(result, " "), zxv_number(20 - radius * cos(angle)));
}

zx_value mui_linear_frame(double elapsed, int reverse) {
  if (!u_is_finite(elapsed) || elapsed < 0) {
    return zxv_undefined();
  }
  double position = (fmod(elapsed, 1800) / 1800) * 130 - 30;
  double before = u_max(0, position), end = u_min(100, position + 30);
  zx_value result = zxv_object();
  u_number(result, "before", reverse ? 100 - end : before);
  u_number(result, "bar", end - before);
  u_number(result, "after", reverse ? before : 100 - end);
  return result;
}

zx_value mui_circular_frame(double elapsed) {
  if (!u_is_finite(elapsed) || elapsed < 0) {
    return zxv_undefined();
  }
  double phase = fmod(elapsed, 1400) / 1400;
  zx_value result = zxv_object();
  u_number(result, "percent", 5 + 35 * (1 - cos(phase * 6.283185307179586)));
  u_number(result, "rotation", phase * 360);
  return result;
}

static double progress_argument(zx_value input, double fallback) {
  return u_is_undefined(input) ? fallback : u_value_number(input);
}

zx_value mui_progress_value(double value, zx_value min, zx_value max) {
  return mui_progress(value, progress_argument(min, 0), progress_argument(max, 100));
}

zx_value mui_buffered_progress_value(double value, double buffer, zx_value min,
                                     zx_value max) {
  return mui_buffered(value, buffer, progress_argument(min, 0),
                      progress_argument(max, 100));
}

zx_value mui_circular_progress_path(double percent, zx_value thickness,
                                    zx_value rotation) {
  return mui_arc(percent, progress_argument(thickness, 3.6),
                 progress_argument(rotation, 0));
}

zx_value mui_linear_progress_frame(double elapsed, zx_value reverse) {
  return mui_linear_frame(elapsed, zxv_truth(reverse));
}

zx_value mui_circular_progress_frame(double elapsed) {
  return mui_circular_frame(elapsed);
}
