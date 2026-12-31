// Lays out a day for any screen shape.
#include "year.h"
#include <algorithm>
#include <stdexcept>

Words words = Words::quotes;
bool showDay = true, showDate = true, showCount = true;
constexpr F M = 120;                              // the margin

/// two balanced lines when a quote is long; the end of a sentence or a comma is the best place to break
std::vector<std::string> wrap(const std::string& s) {
  auto count = [](const std::string& t) { return int(std::count_if(t.begin(), t.end(), [](char ch) { return (ch & 0xC0) != 0x80; })); };
  std::vector<std::string> best = {s}; if (count(s) <= 30) return best; F score = 1e9;
  for (size_t p = s.find(' '); p != std::string::npos; p = s.find(' ', p + 1)) { auto a = s.substr(0, p), b = s.substr(p + 1); F v = std::max(count(a), count(b)) - (a.ends_with(".") || a.ends_with("?") || a.ends_with(",") ? 7 : 0); if (v < score) { score = v; best = {a, b}; } }
  return best;
}
static void top(const Day& t, F x) {
  F q = x; std::vector<std::string> items; if (showDay) items.push_back(t.wd); if (showCount) { items.push_back("Day " + std::to_string(t.doy)); items.push_back(t.doy == t.total ? "Last day" : std::to_string(t.total - t.doy) + " to go"); }
  for (size_t i = 0; i < items.size(); i++) { text(items[i], q, 108, 21); q += std::max(i == 0 && showDay ? 250.0 : 180.0, width(items[i], 21, 0) + 50); } if (showDay && !t.label.empty()) text(t.label, x, 138, 21);
}
static void quote(const Day& t, F x, F last) {
  if (words == Words::none) return; auto q = wrap(words == Words::facts || (words == Words::both && t.coin) ? t.fact : t.quote); F step = 36 * std::max(1.0, face->smallScale * 0.95);
  for (size_t i = 0; i < q.size(); i++) text(q[i], x, last - F(q.size() - 1 - i) * step, 27);
}
/// a pattern of n by m cells with its corner at x, y
static void block(const Pattern& p, F x, F y, int n, int m, F s, RNG& g, bool cut = true) { at(x, y, [&] { if (cut) inside(box(0, 0, n * s, m * s), [&] { p.draw(n, m, s, g); }); else p.draw(n, m, s, g); }); }
static int rowsFor(F s) { return std::max(1, int(std::round(H / s))); }

/// Without the date the artwork takes the middle and gets a little more room; the small text stays small, along the edges.
static void undated(const Day& t, RNG& g) {
  bool small = showDay || showCount, foot = words != Words::none;
  if (t.kind == Kind::pattern) {
    auto& p = patterns().at(t.scene); F s0 = g.pick(p.sizes);
    if (!small && !foot) { int m = rowsFor(s0); F s = H / m; int n = int(std::ceil(W / s)); block(p, (W - n * s) / 2, 0, n, m, s, g, false); }   // nothing to read: the pattern fills the screen
    else if (t.layout % 2 == 1) { F s = s0 >= 360 ? 360 : s0 >= 200 ? 216 : 180; int m = std::max(1, int((H - 430) / s)), n = int(std::ceil(W / s)); block(p, (W - n * s) / 2, (H - m * s) / 2 + 8, n, m, s, g); }   // a wide band through the middle
    else { int m = rowsFor(s0); F s = H / m; int n = int((W - 760) / s); F w = n * s, x = t.flip ? w + 90 : M; block(p, t.flip ? 0 : W - w, 0, n, m, s, g); top(t, x); quote(t, x, H - 72); return; }
  } else if (!small && !foot) full(t.scene, g);   // nothing to read: the subject becomes a full-screen scene
  else {
    auto& f = figures().at(t.scene); F k = (t.kind == Kind::large ? 1.0 : 0.74) * (H > 1200 ? 1.2 : 1); auto draw = [&] { f.draw(g); };
    if (t.kind == Kind::large && f.ground) at(W / 2, H - 436 * k, k, draw); else at(W / 2, H / 2, std::min(k, 0.9 * H / 1080), draw);
  }
  top(t, M); quote(t, M, H - 72);
}
static void dated(const Day& t, RNG& g) {
  F big = face->track, tx = M; std::string day = std::to_string(t.d), y = std::to_string(t.y);
  // a band pattern runs along the lower edge, with the whole date on one line above it
  if (t.kind == Kind::pattern && t.layout == 3) {
    auto& p = patterns().at(t.scene); F s = std::count(p.sizes.begin(), p.sizes.end(), 180) ? 180 : p.sizes[0] > 300 ? 360 : p.sizes[0]; int m = s >= 270 ? 1 : 2, n = int(std::ceil(W / s)); F h = m * s;
    inside(box(0, H - h, W, h), [&] { block(p, (W - n * s) / 2, H - h, n, m, s, g, false); }); top(t, M); std::string d = day + " " + t.mon + " " + y; F z = 210; while (width(d, z, big) > W - 2 * M) z -= 5;
    text(d, M, H - h - 230, z, big); quote(t, M, H - h - 84); return;
  }
  bool right = t.flip; F column = 860, l = right ? 0 : M + column + 60, r = right ? W - M - column - 60 : W;   // `right`: the text stands on the right
  if (t.kind == Kind::pattern) {
    auto& p = patterns().at(t.scene); int m = rowsFor(g.pick(p.sizes)); F s = H / m; int n = std::max(1, int((W - (M + column + 100)) / s)); if (t.layout == 1 && s < 300) n = std::max(2, n / 2);   // a narrow strip now and then
    F w = n * s;
    if (t.layout == 2 && m > 3) { int q = m - 2, k = std::max(2, std::min(n - 1, q + 1)); block(p, right ? M : W - M - k * s, s, k, q, s, g); }   // a framed panel
    else block(p, right ? 0 : W - w, 0, n, m, s, g);
    if (right) tx = std::max(w + 110, W - M - column);
  } else {
    auto& f = figures().at(t.scene); if (right) tx = W - M - column; F mid = (l + r) / 2 + (right ? 20 : -30); auto draw = [&] { f.draw(g); };
    if (t.kind == Kind::large) { F k = std::min(0.98, (r - l) / 1040) * (H > 1200 ? 1.1 : 0.95); if (f.ground) at(mid, H - 436 * k, k, draw); else at(mid + (right ? -40 : 40), H * 0.5, k * 0.94, draw); }
    else { F k = (0.60 + g.u() * 0.08) * (H > 1200 ? 1.15 : 1), x = mid + (g.u() - 0.5) * 160, v = H * (0.47 + g.u() * 0.06); at(x, v, k, draw); }
  }
  top(t, tx); quote(t, tx, H - 72);
  F dy = H - 1080; auto fit = [&](const std::string& s, F z) { while (width(s, z, big) > column) z -= 2; return z; }; std::string dm = day + " " + t.mon;
  switch (t.layout) {
    case 0: { F z = fit(t.mon, 170); text(day, tx, 430 + dy * 0.45, 300, big - 0.005); text(t.mon, tx, 620 + dy * 0.45, z, big); text(y, tx, 620 + z + dy * 0.45, z, big); break; }
    case 1: { F z = fit(dm, 190); text(dm, tx, 560 + dy * 0.6, z, big); text(y, tx, 560 + z + dy * 0.6, z, big); break; }
    case 2: { F z = fit(t.mon, 168); text(day, tx, 420 + dy * 0.5, z, big); text(t.mon, tx, 420 + z * 1.02 + dy * 0.5, z, big); text(y, tx, 420 + z * 2.04 + dy * 0.5, z, big); break; }
    default: { F z = fit(dm, 190); text(dm, tx, 330, z, big); text(y, tx, 330 + z, z, big); }
  }
}
cairo_surface_t* compose(const Day& t, int w, int h) {
  F ratio = F(w) / h; if (ratio >= 2) { H = 1080; W = std::round(H * ratio); } else { W = 2160; H = std::round(W / ratio); }   // wide screens get more room, not bigger type
  cairo_surface_t* s = cairo_image_surface_create(CAIRO_FORMAT_RGB24, w, h); c = cairo_create(s); cairo_scale(c, w / W, h / H); cairo_set_antialias(c, CAIRO_ANTIALIAS_GOOD);
  RNG g(t.seed); use(pals[t.pal], t.turn); fill(box(-2, -2, W + 4, H + 4), G); if (showDate) dated(t, g); else undated(t, g);
  auto status = cairo_status(c); cairo_destroy(c); c = nullptr; if (status != CAIRO_STATUS_SUCCESS) { cairo_surface_destroy(s); throw std::runtime_error(cairo_status_to_string(status)); }
  return s;
}
