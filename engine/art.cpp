// Draws a day: background, scene, light, and type. Follows art() and the layouts in engine/year.swift of the Mac app, and fit.swift.
#include "art.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <stdexcept>
using std::string, std::vector;

cairo_t* c; Pal p; RNG g{1}; F mirror = 1, alpha = 1; int doy = 1, yearDays = 365; bool level = false;
F top = 0, bot = 1080, zoom = 1, slide = 0;

/// per scene: where it holds on (0 top, 0.5 middle, 1 bottom), how large it may get, and the x it grows from
struct Fit { F hold, most, x; };
static const std::map<string, Fit> fits{
  {"balance", {1, 1.0, 2560}}, {"sunrise", {1, 1.25, 1820}}, {"rainbow", {1, 1.02, 2560}}, {"tiles", {0, 1, 2560}}, {"cradle", {0, 1.05, 2560}},
  {"mobile", {0.35, 1.0, 2560}}, {"tower", {1, 1.3, 1820}}, {"planet", {0.5, 1.15, 1830}}, {"flower", {1, 1.12, 1860}}, {"boat", {0.5, 1.28, 1820}},
  {"mountains", {1, 1.12, 2560}}, {"coffee", {0.75, 1.18, 1820}}, {"radio", {0.5, 1.04, 2560}}, {"record", {0.5, 1.02, 2560}}, {"fan", {0.6, 1, 1820}},
  {"dominoes", {0.7, 1.05, 2560}}, {"bars", {1, 1.05, 2560}}, {"arches", {1, 1.2, 1880}}, {"capsules", {0.5, 1.0, 2560}}, {"eclipse", {0.5, 1.12, 1830}},
  {"fish", {0.5, 1.03, 2000}}, {"kite", {0.5, 1.05, 1960}}, {"umbrella", {0.5, 1.15, 1830}}, {"lamps", {0.3, 1.05, 1820}}, {"clock", {0.5, 1.33, 1820}},
  {"midnight", {0.5, 1.33, 1820}}, {"ring", {0, 1.3, 2560}}, {"strings", {0, 1.05, 2560}}, {"dots", {0, 1, 2560}}, {"spiral", {0.5, 1.0, 2560}},
  {"balloon", {0.5, 1.12, 1860}}, {"bicycle", {0.65, 1.03, 1840}}, {"plane", {0.4, 1.06, 2560}}, {"heart", {0.5, 1.15, 1830}}, {"egg", {0.5, 1.3, 1820}},
  {"crown", {0.5, 1.3, 1830}}, {"candle", {1, 1.3, 1850}}, {"birds", {0.5, 1.08, 2560}}, {"odd", {0.5, 1, 1820}}, {"half", {0.5, 1.33, 1820}}, {"pi", {0.5, 1.33, 1820}},
  {"moonlanding", {1, 1.1, 1900}}, {"rocket", {0.5, 1.1, 1830}}, {"ladder", {1, 1.12, 1900}}, {"leaves", {0.5, 1.0, 2560}}, {"longnight", {0.85, 1.05, 1830}},
  {"bigsun", {0.5, 1.08, 1900}}, {"cat", {1, 1.35, 1830}}, {"pumpkin", {0.5, 1.35, 1830}}, {"lantern", {0.35, 1.1, 1830}}, {"letterS", {0.5, 1.1, 1830}},
  {"star", {1, 1.03, 1830}}, {"tree", {1, 1.28, 1830}}, {"gift", {1, 1.1, 1840}}, {"fireworks", {0.4, 1.05, 1830}}, {"waves", {1, 1.35, 1280}},
  {"skyline", {1, 1.35, 1280}}, {"window", {1, 1.3, 1280}}, {"hill", {1, 1, 1280}}, {"phases", {0.75, 1, 1280}},
};
static void place(const string& scene) {
  auto f = fits.find(scene); if (f == fits.end()) throw std::runtime_error("no scene called " + scene);
  F s = grow(f->second.most), x = f->second.x, dy = f->second.hold * (H - 1080 * s);
  zoom = s; slide = x * (1 - s); top = -dy / s; bot = (H - dy) / s;
  cairo_translate(c, x * (1 - s) + (bands.count(scene) ? 0 : X() / 2), dy); cairo_scale(c, s, s);
}

// ---------- light falling over the picture ----------
static void light(int kind) {
  if (kind == 5) return;
  Layer holes = blur(layer([&](cairo_t* x) {
    spreadLight(x); F o = g.r(-160, 160), f = g.u() < 0.5 ? 1 : -1;
    auto para = [&](F a, F w, F y0, F y1, F k) { poly({{a + y0 * k, y0}, {a + w + y0 * k, y0}, {a + w + y1 * k, y1}, {a + y1 * k, y1}})(x); };
    switch (kind) {
      case 0:
        for (auto [a, w] : vector<std::pair<F, F>>{{-500, 420}, {0, 300}, {380, 430}, {900, 430}, {1420, 300}, {1810, 430}, {2330, 520}, {2930, 420}, {3440, 300}})
          for (auto [y0, y1] : vector<std::pair<F, F>>{{-80, 470}, {520, 1200}}) para(a + o + (f > 0 ? 0 : -900), w, y0, y1, -1.4 * f);
        break;
      case 1: for (int i = 0; i < 16; i++) { F y = -500 + F(i) * 128 + o * 0.3; poly({{0, y}, {W, y + 420 * f}, {W, y + 420 * f + 82}, {0, y + 82}})(x); } break;
      case 2: para(700 + o, 1250, -60, 1140, 0.55 * f); break;
      case 3: for (F a : {260, 1180, 2100}) {
        cairo_save(x); cairo_matrix_t t; cairo_matrix_init(&t, 1, 0, -0.75 * f, 1, 420 * f + o, 0); cairo_transform(x, &t);
        cairo_new_sub_path(x); cairo_move_to(x, a - 320, 1180); cairo_line_to(x, a - 320, 410); cairo_arc(x, a, 410, 320, M_PI, 2 * M_PI); cairo_line_to(x, a + 320, 1180); cairo_close_path(x); cairo_restore(x);
      } break;
      default: poly(f > 0 ? vector<Pt>{{-100, -100}, {2100 + o, -100}, {900 + o, 1200}, {-100, 1200}} : vector<Pt>{{2700, -100}, {460 + o, -100}, {1660 + o, 1200}, {2700, 1200}})(x);
    }
    ink(x, col(0xFFFFFF)); cairo_fill(x);
  }), kind == 1 ? 15 : 30);
  Layer sh = layer([&](cairo_t* x) { ink(x, col(p.shade, p.light ? 0.24 : 0.31)); cairo_paint(x); cairo_set_operator(x, CAIRO_OPERATOR_DEST_OUT); put(x, holes); });
  cairo_save(c); cairo_set_operator(c, CAIRO_OPERATOR_MULTIPLY); put(c, sh); cairo_restore(c);
}

// ---------- type ----------
static F bandLine() { return 480 + E() * 0.2; }
static string str(int n) { return std::to_string(n); }
/// The Mac corrects the pairs "ry" and "ay". Nimbus Sans has good spacing for those of its own.
static void bigAt(const string& t, F z, F x, F y, int h, bool right = false) { (right ? inkRight : inkLeft)(c, t, x, y, z, col(h), -0.03 * z); }
static F bigWidth(const string& t, F z) { Pt e = inkSpan(t, z, -0.03 * z, true); return e.y - e.x; }
static F fit(const string& t, F z, F w) { F b = bigWidth(t, z); return b > w ? z * w / b : z; }
static void small(const string& t, F z, F x, F y, int h) { text(c, t, x, y, z, col(h), -0.02 * z); }
static vector<string> wrap(const string& t, F z, F w) {
  vector<string> words; for (size_t a = 0; a < t.size();) { size_t b = std::min(t.find(' ', a), t.size()); if (b > a) words.push_back(t.substr(a, b - a)); a = b + 1; }
  auto wd = [&](const string& s) { Pt e = inkSpan(s, z, -0.02 * z, false); return e.y - e.x; };
  auto go = [&](F lim) { vector<string> o; string cur; for (auto& q : words) { string n = cur.empty() ? q : cur + " " + q; if (wd(n) > lim && !cur.empty()) { o.push_back(cur); cur = q; } else cur = n; } o.push_back(cur); return o; };
  auto fits = [&](const vector<string>& v, F lim) { return std::all_of(v.begin(), v.end(), [&](auto& s) { return wd(s) <= lim; }); };
  size_t base = go(w).size(); F lim = w;          // balanced lines
  while (lim > 120) { auto v = go(lim - 14); if (v.size() != base || !fits(v, lim - 14)) break; lim -= 14; }
  return go(lim);
}
static void captions(F x, const Day& d, F step = 390) {
  F z = 27, y = 118 + capY(); small(d.wd, z, x, y, p.ink); if (!d.label.empty()) small(d.label, z, x, y + 34, p.ink);
  if (!showCount) return;
  small("Day " + str(d.doy), z, x + step, y, p.ink); small("of " + str(d.total), z, x + step, y + 34, p.ink);
  if (d.doy < d.total) { small(str(d.total - d.doy), z, x + step * 2, y, p.ink); small("to go", z, x + step * 2, y + 34, p.ink); } else small("Done", z, x + step * 2, y, p.ink);
}
static void quote(const string& t, F x, F bottom, F z = 42, F w = 760) {
  if (!showQuote) return;
  auto l = wrap(t, z, w);
  for (size_t i = 0; i < l.size(); i++) small(l[i], z, x, bottom - F(l.size() - 1 - i) * z * 1.2, p.ink);
}
static void sideText(const Day& d, F x) {
  F w = 850; captions(x, d); string D = str(d.d), Y = str(d.yr); int k = p.ink; vector<string> three{D, d.mon, Y};
  switch (d.layout) {
    case 0: { F z = fit(d.mon, 226, w); for (int i = 0; i < 3; i++) bigAt(three[i], z, x, 420 + E() * 0.1 + i * z * 0.98, k); quote(d.quote, x, textBottom()); break; }
    case 1: { string my = d.mon + " " + Y; F z = fit(my, 150, w), y = 540 + E() * 0.12; bigAt(D, 400, x, y, k); bigAt(my, z, x, y + z * 1.12, k); quote(d.quote, x, textBottom()); break; }
    case 2: { F z = fit(d.mon, 200, w); quote(d.quote, x, 330 + capY() * 2 + F(wrap(d.quote, 46, 780).size() - 1) * 28, 46, 780); for (int i = 0; i < 3; i++) bigAt(three[i], z, x, textBottom() - (2 - i) * z * 0.98, k); break; }
    default: { string dm = D + " " + d.mon; F z = fit(dm, 210, w), y = 520 + E() * 0.3; bigAt(dm, z, x, y, k); bigAt(Y, z, x, y + z * 0.99, k); quote(d.quote, x, textBottom()); }
  }
}
static void bandText(const Day& d) {
  F base = bandLine(), L = 110, R = W - 110; string D = str(d.d), Y = str(d.yr); int k = p.ink; captions(L, d);
  if (showQuote) { auto q = wrap(d.quote, 42, 720); for (size_t i = 0; i < q.size(); i++) small(q[i], 42, W - 890, 124 + capY() + F(i) * 50, k); }
  switch (d.layout) {
    case 0: bigAt(D, 400, L, base, k); bigAt(d.mon, 226, d.d > 9 ? 696 : 500, base, k); bigAt(Y, 226, R, base, k, true); break;
    case 1: { string all = D + " " + d.mon + " " + Y; bigAt(all, fit(all, 270, R - L), L, base, k); break; }
    case 2: bigAt(D + " " + d.mon, 226, L, base, k); bigAt(Y, 226, R, base, k, true); break;
    default: bigAt(D, 400, L, base, k); bigAt(d.mon + " " + Y, 226, R, base, k, true);
  }
}

// ---------- the picture ----------
#include "shapes.h"
static void stairsDay(const Day& d) {
  cairo_save(c); cairo_translate(c, 0, E() * 0.6);
  F z = 212, fw = bigWidth(d.mon, z), x1 = 600 + X() / 4, x2 = x1 + std::max(700 + X() / 4, fw + 250), r = 58; Pt st[] = {{0, 880}, {x1, 712}, {x2, 544}};
  int k = g.i(3); Duo kk = pick(k), ball = pick(k + 1); Pt hits[] = {{x1 - 100, 880}, {x2 - 88, 712}, {std::min(W - 120, x2 + 46 + 500 + 110), 544}};
  auto hop = [&](Pt a, Pt b, F pk) { line(Pen().move(a.x, a.y - r).curve(b.x, b.y - r, a.x + (b.x - a.x) * 0.12, pk, a.x + (b.x - a.x) * 0.8, pk), 2.5, p.ink, 0.65); };
  hop({-160, 1000}, hits[0], 330); hop(hits[0], hits[1], 200); hop(hits[1], hits[2], 90);
  for (int i = 2; i >= 0; i--) {
    F e = i < 2 ? st[i + 1].x : W + 80, o = i == 0 ? 80 : 0; Path b = box(st[i].x - o, st[i].y, e - st[i].x + o, H);
    shp(b, kk, 1, true); flat(b, 0xFFFFFF, i * 0.12);
  }
  cairo_restore(c); light(d.light == 1 ? 2 : d.light); captions(110, d); cairo_save(c); cairo_translate(c, 0, E() * 0.6);
  for (int i = 0; i < 2; i++) line(circ(hits[i].x, hits[i].y - r, r), 2.5, ball.first, 0.9);
  shp(circ(hits[2].x, hits[2].y - r, r), ball, 0.5);
  int m = kk.first, deep = dark ? p.bg.first : p.d, h = contrast(deep, m) > contrast(0xFFFAF0, m) ? deep : 0xFFFAF0;
  string marks[] = {str(d.d), d.mon, str(d.yr)}; F xs[] = {110, x1 + 46, x2 + 46};
  for (int i = 0; i < 3; i++) {
    clipped(box(0, -H, W, st[i].y + H), [&] { bigAt(marks[i], z, xs[i], st[i].y, p.ink); });
    clipped(box(0, st[i].y, W, H), [&] { bigAt(marks[i], z, xs[i], st[i].y, h); });
  }
  if (showQuote) { auto q = wrap(d.quote, 42, W - 110 - x2 - 46); for (size_t i = 0; i < q.size(); i++) small(q[i], 42, x2 + 46, 640 + F(i) * 52, h); }
  cairo_restore(c);
}

Layer art(const Day& d) {
  if (d.scene.starts_with("approved-")) return approved(d.scene);
  p = dark ? night(palette(d.pal)) : palette(d.pal);
  g = RNG{uint64_t(int64_t(d.doy) * 7919 + 97 + d.seed + (d.seed < 0 ? 1000000007 : 0))}; for (int i = 0; i < 8; i++) g.next();
  doy = d.doy; yearDays = d.total; level = d.label == "First day of spring"; mirror = 1; alpha = 1;
  return layer([&](cairo_t* x) {
    c = x; bool f = g.u() < 0.5; lin(c, {f ? 0 : W, 0}, {f ? W : 0, H}, {{0, col(p.bg.first)}, {1, col(p.bg.second)}});
    if (d.scene == "stairs") { stairsDay(d); return; }
    bool band = bands.count(d.scene); cairo_save(c);
    if (d.flip && !band) { cairo_translate(c, W, 0); cairo_scale(c, -1, 1); mirror = -1; }
    if (d.scene == "window") { for (int i = 0; i <= 6; i++) { F v = 110 + (W - 220) / 6 * i; line(pl({{v, 0}, {v, H}}), 1.2, p.ink, 0.13); } line(pl({{0, bandLine()}, {W, bandLine()}}), 1.2, p.ink, 0.13); }
    place(d.scene); drawScene(d.scene); cairo_restore(c); mirror = 1;
    if (!ownLight.count(d.scene)) light(d.scene == "window" ? 0 : d.light);
    if (band) bandText(d); else sideText(d, d.flip ? W - 968 : 110);
  });
}
