// Shapes for the scenes: the second half of engine/kit.swift of the Mac app.
#pragma once
#include "art.h"
#include <algorithm>
#include <cmath>
#include <functional>

/// Draws a path step by step.
struct Pen {
  std::vector<std::function<void(cairo_t*)>> steps; F x = 0, y = 0;
  Pen& move(F a, F b) { steps.push_back([=](cairo_t* m) { cairo_move_to(m, a, b); }); x = a; y = b; return *this; }
  Pen& to(F a, F b) { steps.push_back([=](cairo_t* m) { cairo_line_to(m, a, b); }); x = a; y = b; return *this; }
  /// the end point comes first, then the control points
  Pen& curve(F a, F b, F x1, F y1, F x2, F y2) { steps.push_back([=](cairo_t* m) { cairo_curve_to(m, x1, y1, x2, y2, a, b); }); x = a; y = b; return *this; }
  Pen& quad(F a, F b, F cx, F cy) { return curve(a, b, x + (cx - x) * 2 / 3, y + (cy - y) * 2 / 3, a + (cx - a) * 2 / 3, b + (cy - b) * 2 / 3); }
  /// angles in radians; back: the other way round
  Pen& arc(F cx, F cy, F r, F a, F b, bool back = false) { steps.push_back([=](cairo_t* m) { (back ? cairo_arc_negative : cairo_arc)(m, cx, cy, r, a, b); }); x = cx + cos(b) * r; y = cy + sin(b) * r; return *this; }
  Pen& close() { steps.push_back([](cairo_t* m) { cairo_close_path(m); }); return *this; }
  operator Path() const { auto s = steps; return {[s](cairo_t* m) { cairo_new_sub_path(m); for (auto& f : s) f(m); }}; }
};
inline Path oval(F x, F y, F rx, F ry) {
  return {[=](cairo_t* m) { cairo_new_sub_path(m); cairo_save(m); cairo_translate(m, x, y); cairo_scale(m, rx, ry); cairo_arc(m, 0, 0, 1, 0, 2 * M_PI); cairo_close_path(m); cairo_restore(m); }};
}
inline Path box(F x, F y, F w, F h, F r) {
  F q = std::min({r, w / 2, h / 2}), d = M_PI / 2;
  return Pen().arc(x + w - q, y + q, q, -d, 0).arc(x + w - q, y + h - q, q, 0, d).arc(x + q, y + h - q, q, d, 2 * d).arc(x + q, y + q, q, 2 * d, 3 * d).close();
}
inline Path slice(F x, F y, F r, F a, F b) { return Pen().move(x, y).arc(x, y, r, a * M_PI / 180, b * M_PI / 180).close(); }   // degrees
inline Path dome(F x, F y, F r) { return slice(x, y, r, 180, 360); }
inline Path bowl(F x, F y, F r) { return slice(x, y, r, 0, 180); }
inline Path arcp(F x, F y, F r, F a, F b) { return Pen().arc(x, y, r, a * M_PI / 180, b * M_PI / 180); }
inline Path pl(std::vector<Pt> v) { Pen m; for (size_t i = 0; i < v.size(); i++) i ? m.to(v[i].x, v[i].y) : m.move(v[i].x, v[i].y); return m; }
inline Path thick(Path q, F w, cairo_line_cap_t cap = CAIRO_LINE_CAP_ROUND) { q.width = w; q.cap = cap; return q; }
inline Path pill(F x1, F y1, F x2, F y2, F w) { return thick(pl({{x1, y1}, {x2, y2}}), w); }
inline Path rot(Path q, F x, F y, F deg) {
  auto add = q.add;
  q.add = [=](cairo_t* m) { cairo_save(m); cairo_translate(m, x, y); cairo_rotate(m, deg * M_PI / 180); cairo_translate(m, -x, -y); add(m); cairo_restore(m); };
  return q;
}
inline Path arch(F x, F w, F t, F b) { return Pen().move(x - w / 2, b).to(x - w / 2, t + w / 2).arc(x, t + w / 2, w / 2, M_PI, 2 * M_PI).to(x + w / 2, b).close(); }

/// a paper cut-out: soft cast shadow plus gradient
inline void shp(const Path& q, Duo k, F lift = 1, bool vertical = false) {
  Pt hi, lo = boundsMin(c, q, hi);
  if (lift > 0) {
    shadow(c, q, col(p.shade, (p.light ? 0.42 : 0.62) * alpha), 20 * lift * mirror, 24 * lift, 22 * lift);
    ink(c, col(k.second, alpha)); fillPath(c, q);
  }
  cairo_pattern_t* s = cairo_pattern_create_linear(lo.x, lo.y, vertical ? lo.x : hi.x, hi.y); Color a = col(k.first, alpha), b = col(k.second, alpha);
  cairo_pattern_add_color_stop_rgba(s, 0, a.r, a.g, a.b, a.a); cairo_pattern_add_color_stop_rgba(s, 1, b.r, b.g, b.b, b.a);
  cairo_set_source(c, s); cairo_pattern_destroy(s); fillPath(c, q);
}
inline void flat(const Path& q, int k, F a = 1) { ink(c, col(k, a)); fillPath(c, q); }
inline void line(Path q, F w, int k, F a = 1, std::vector<F> dash = {}) {
  cairo_save(c); cairo_set_dash(c, dash.data(), int(dash.size()), 0); flat(thick(q, w), k, a); cairo_restore(c);
}
inline void clipped(const Path& q, const std::function<void()>& f, bool evenOdd = false) {
  cairo_save(c); cairo_set_fill_rule(c, evenOdd ? CAIRO_FILL_RULE_EVEN_ODD : CAIRO_FILL_RULE_WINDING); cairo_new_path(c); q(c); cairo_clip(c); cairo_set_fill_rule(c, CAIRO_FILL_RULE_WINDING); f(); cairo_restore(c);
}
inline Duo pick(int n) { Duo k[] = {p.a, p.b, p.c}; return k[((n % 3) + 3) % 3]; }
