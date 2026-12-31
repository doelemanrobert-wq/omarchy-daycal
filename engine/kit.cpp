#include "kit.h"
#include <algorithm>
#include <cstring>

RNG::RNG(uint64_t v) : s((v + 0x9E3779B97F4A7C15ull) * 0xBF58476D1CE4E5B9ull) { if (!s) s = 1; for (int k = 0; k < 8; k++) next(); }
uint64_t RNG::next() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s; }
int RNG::i(int n) { return int((next() >> 7) % uint64_t(std::max(1, n))); }
F RNG::u() { return F(next() >> 7 & 0xFFFFF) / 0x100000; }

int mix(int a, int b, F t) { int o = 0; for (int s : {16, 8, 0}) { F x = a >> s & 255, y = b >> s & 255; o |= int(std::round(x + (y - x) * t)) << s; } return o; }
F lum(int h) { auto l = [](int v) { F x = v / 255.0; return x <= 0.04045 ? x / 12.92 : std::pow((x + 0.055) / 1.055, 2.4); }; return 0.2126 * l(h >> 16 & 255) + 0.7152 * l(h >> 8 & 255) + 0.0722 * l(h & 255); }
F contrast(int a, int b) { F x = lum(a), y = lum(b); return (std::max(x, y) + 0.05) / (std::min(x, y) + 0.05); }

F W = 2560, H = 1080;
cairo_t* c = nullptr;
static void ink(int h) { cairo_set_source_rgb(c, (h >> 16 & 255) / 255.0, (h >> 8 & 255) / 255.0, (h & 255) / 255.0); }

Path& Path::move(F x, F y) { steps.push_back([=](cairo_t* c) { cairo_move_to(c, x, y); }); return *this; }
Path& Path::to(F x, F y) { steps.push_back([=](cairo_t* c) { cairo_line_to(c, x, y); }); return *this; }
Path& Path::curve(F x, F y, F ax, F ay, F bx, F by) { steps.push_back([=](cairo_t* c) { cairo_curve_to(c, ax, ay, bx, by, x, y); }); return *this; }
Path& Path::quad(F x, F y, F cx, F cy) {
  steps.push_back([=](cairo_t* c) { F u, v; cairo_get_current_point(c, &u, &v); cairo_curve_to(c, u + (cx - u) * 2 / 3, v + (cy - v) * 2 / 3, x + (cx - x) * 2 / 3, y + (cy - y) * 2 / 3, x, y); });
  return *this;
}
Path& Path::arc(F x, F y, F r, F a, F b) { steps.push_back([=](cairo_t* c) { cairo_arc(c, x, y, r, a * PI / 180, b * PI / 180); }); return *this; }
Path& Path::back(F x, F y, F r, F a, F b) { steps.push_back([=](cairo_t* c) { cairo_arc_negative(c, x, y, r, a * PI / 180, b * PI / 180); }); return *this; }
Path& Path::close() { steps.push_back([](cairo_t* c) { cairo_close_path(c); }); return *this; }
Path& Path::add(const Path& p) { steps.insert(steps.end(), p.steps.begin(), p.steps.end()); return *this; }
void Path::trace(cairo_t* c) const { cairo_new_path(c); for (auto& s : steps) s(c); }

Path box(F x, F y, F w, F h) { return Path().move(x, y).to(x + w, y).to(x + w, y + h).to(x, y + h).close(); }
Path circ(F x, F y, F r) { return Path().move(x + r, y).arc(x, y, r, 0, 360).close(); }
Path oval(F x, F y, F a, F b) {
  Path p;
  p.steps.push_back([=](cairo_t* c) { cairo_matrix_t m; cairo_get_matrix(c, &m); cairo_new_sub_path(c); cairo_translate(c, x, y); cairo_scale(c, a, b); cairo_arc(c, 0, 0, 1, 0, 2 * PI); cairo_set_matrix(c, &m); cairo_close_path(c); });
  return p;
}
Path poly(const std::vector<P>& v) { Path p; for (size_t i = 0; i < v.size(); i++) i ? p.to(v[i].x, v[i].y) : p.move(v[i].x, v[i].y); return p.close(); }
Path pie(F x, F y, F r, F a, F b) { return Path().move(x, y).arc(x, y, r, a, b).close(); }
Path rounded(F x, F y, F w, F h, F r) { return Path().move(x + r, y).arc(x + w - r, y + r, r, 270, 360).arc(x + w - r, y + h - r, r, 0, 90).arc(x + r, y + h - r, r, 90, 180).arc(x + r, y + r, r, 180, 270).close(); }

void fill(const Path& p, int h, bool evenOdd) { p.trace(c); ink(h); cairo_set_fill_rule(c, evenOdd ? CAIRO_FILL_RULE_EVEN_ODD : CAIRO_FILL_RULE_WINDING); cairo_fill(c); }
void stroke(const Path& p, F w, int h, bool round) {
  p.trace(c); ink(h); cairo_set_line_width(c, w);
  cairo_set_line_cap(c, round ? CAIRO_LINE_CAP_ROUND : CAIRO_LINE_CAP_BUTT); cairo_set_line_join(c, round ? CAIRO_LINE_JOIN_ROUND : CAIRO_LINE_JOIN_MITER);
  cairo_stroke(c);
}
void arc(F x, F y, F r, F a, F b, F w, int h, bool round) { stroke(Path().arc(x, y, r, a, b), w, h, round); }
void line(const std::vector<P>& v, F w, int h, bool round) { Path p; for (size_t i = 0; i < v.size(); i++) i ? p.to(v[i].x, v[i].y) : p.move(v[i].x, v[i].y); stroke(p, w, h, round); }
void inside(const Path& p, const Fn& f) { cairo_save(c); p.trace(c); cairo_set_fill_rule(c, CAIRO_FILL_RULE_WINDING); cairo_clip(c); f(); cairo_restore(c); }
void at(F x, F y, F s, F turn, bool flip, const Fn& f) { cairo_save(c); cairo_translate(c, x, y); cairo_rotate(c, turn * PI / 180); cairo_scale(c, flip ? -s : s, s); f(); cairo_restore(c); }

/// A soft shadow just below the shape: its outline, blurred three times (close to a Gaussian).
void lifted(const Path& p, int h) {
  cairo_matrix_t m; cairo_get_matrix(c, &m); F k = m.xx == 0 ? 1 : std::abs(m.xx), sigma = 20 * k, x0, y0, x1, y1;
  p.trace(c); cairo_path_extents(c, &x0, &y0, &x1, &y1); F l = 1e9, t = 1e9, r = -1e9, b = -1e9;
  for (P q : {P{x0, y0}, P{x1, y0}, P{x0, y1}, P{x1, y1}}) { cairo_user_to_device(c, &q.x, &q.y); l = std::min(l, q.x); t = std::min(t, q.y); r = std::max(r, q.x); b = std::max(b, q.y); }
  int e = int(std::ceil(sigma * 3)) + 2, w = int(r - l) + 2 * e + 2, n = int(b - t) + 2 * e + 2; F ox = std::floor(l) - e, oy = std::floor(t) - e;
  cairo_surface_t* mask = cairo_image_surface_create(CAIRO_FORMAT_A8, w, n); cairo_t* a = cairo_create(mask);
  cairo_matrix_t q = m; q.x0 -= ox; q.y0 -= oy; cairo_set_matrix(a, &q); p.trace(a); cairo_fill(a); cairo_destroy(a); cairo_surface_flush(mask);
  unsigned char* px = cairo_image_surface_get_data(mask); int st = cairo_image_surface_get_stride(mask), d = std::max(1, int(std::sqrt(4 * sigma * sigma + 1) / 2));
  auto soften = [&](unsigned char* v, int count, int step) {
    std::vector<int> o(count); for (int i = 0; i < count; i++) o[i] = v[i * step];
    int sum = 0; for (int i = 0; i <= d && i < count; i++) sum += o[i];
    for (int i = 0; i < count; i++) { v[i * step] = (unsigned char)(sum / (2 * d + 1)); if (i + d + 1 < count) sum += o[i + d + 1]; if (i - d >= 0) sum -= o[i - d]; }
  };
  for (int pass = 0; pass < 3; pass++) { for (int y = 0; y < n; y++) soften(px + y * st, w, 1); for (int x = 0; x < w; x++) soften(px + x, n, st); }
  cairo_surface_mark_dirty(mask);
  cairo_save(c); cairo_identity_matrix(c); cairo_set_source_rgba(c, 0, 0, 0, 0.22); cairo_mask_surface(c, mask, ox, oy + 16 * k); cairo_restore(c); cairo_surface_destroy(mask);
  fill(p, h);
}
