// One drawing function per scene, following engine/scenes.swift of the Mac app.
// Art lives at x >= 1080 ("side") or y >= 620 ("band"). Text owns the rest.
// Random numbers are taken in the same order as on the Mac, so each is fetched on its own, never two in one call.
#include "shapes.h"
#include <map>
#include <stdexcept>
using std::vector, std::max, std::min;
static constexpr F pi = M_PI, rad = M_PI / 180;
static constexpr auto butt = CAIRO_LINE_CAP_BUTT;

static Duo deep() { return {p.d, p.d}; }
/// big plates (radio, record player, clock, porthole) turn from cream to slate
static Duo plate() { return dark ? Duo{mix(p.bg.second, p.ink, 0.21), mix(p.bg.second, p.ink, 0.11)} : p.n; }
static F onScreen(F x) { return (x - slide) / zoom; }   // keeps floors and tables clear of the text
static void glow(Pt q, F r, int h, F a) {
  cairo_pattern_t* s = cairo_pattern_create_radial(q.x, q.y, 0, q.x, q.y, r); Color k = col(h);
  cairo_pattern_add_color_stop_rgba(s, 0, k.r, k.g, k.b, a); cairo_pattern_add_color_stop_rgba(s, 0.45, k.r, k.g, k.b, a * 0.35); cairo_pattern_add_color_stop_rgba(s, 1, k.r, k.g, k.b, 0);
  cairo_set_source(c, s); cairo_paint(c); cairo_pattern_destroy(s);
}
static Path things(int kind, F x, F y, F r) {
  switch (kind) { case 0: return circ(x, y - r, r); case 1: return box(x - r * 0.85, y - r * 1.7, r * 1.7, r * 1.7); case 2: return dome(x, y, r * 1.15); default: return poly({{x - r * 1.1, y}, {x + r * 1.1, y}, {x, y - r * 1.9}}); }
}
static Path wavePath(F y, F amp, F len, F ph) {
  Pen m; m.move(-60, bot + 80); for (F x = -60; x <= W + 60; x += 8) m.to(x, y + amp * sin((x / len + ph) * 2 * pi));
  return m.to(W + 60, bot + 80).close();
}
static Path squiggle(F x, F y0, F y1, F amp) { Pen m; m.move(x, y0); for (F y = y0; y > y1;) { y -= 4; m.to(x + amp * sin((y0 - y) / 95) * (0.4 + (y0 - y) / (y0 - y1) * 0.6), y); } return m; }
static Path moonLit(F x, F y, F r, F k) {         // k -1 new ... 1 full, lit on the right
  vector<Pt> v; for (int i = 0; i <= 60; i++) { F t = F(i) / 60 * pi - pi / 2; v.push_back({x + cos(t) * r, y + sin(t) * r}); }
  for (int i = 0; i <= 60; i++) { F t = pi / 2 - F(i) / 60 * pi; v.push_back({x - cos(t) * r * k, y + sin(t) * r}); }
  return poly(v);
}
static Path starPath(F x, F y, F r, int n, F inner) { vector<Pt> v; for (int i = 0; i < n * 2; i++) { F t = F(i) * pi / n - pi / 2, q = i % 2 == 0 ? r : r * inner; v.push_back({x + cos(t) * q, y + sin(t) * q}); } return poly(v); }
static void floorBar(F y) { shp(box(onScreen(1100), y, W, 26), deep()); }
static void clock(int k, int h, int m, F sa) {
  F x = 1820, y = 540; shp(circ(x, y, 440), k == 0 ? plate() : p.a, 1.5);
  int q = k == 0 ? (dark ? p.ink : 0x1A1A1A) : (contrast(p.a.second, 0xFFFFFF) > 2.6 ? 0xFFFFFF : 0x1A1A1A);
  for (int i = 0; i < 60; i++) { F t = i * 6 * rad, a = i % 5 == 0 ? 340 : 384; line(pl({{x + cos(t) * a, y + sin(t) * a}, {x + cos(t) * 404, y + sin(t) * 404}}), i % 5 == 0 ? 10 : 3, q); }
  F ha = (h * 30 + F(m) / 2 - 90) * rad, ma = (m * 6 - 90) * rad;
  auto hand = [&](F a, F back, F reach, F w, cairo_line_cap_t cap, Duo d, F lift) { shp(thick(pl({{x - cos(a) * back, y - sin(a) * back}, {x + cos(a) * reach, y + sin(a) * reach}}), w, cap), d, lift); };
  hand(ha, 50, 210, 26, butt, {q, q}, 0.4); hand(ma, 50, 320, 18, butt, {q, q}, 0.4);
  Duo s = k == 0 ? p.a : deep(); hand(sa, 90, 350, 7, CAIRO_LINE_CAP_ROUND, s, 0.5); shp(circ(x, y, 22), s, 0);
}

static const std::map<std::string, void (*)()> scenes{
{"balance", [] {
  F tilts[] = {0, -5, 4, 0, 6}, tilt = tilts[g.i(5)], t = level ? 0 : tilt, y = 676, x = 1800; int k = g.i(3), l = g.i(4), m = (l + 1 + g.i(3)) % 4;
  for (int i = 0; i < 6; i++) line(arcp(x, y, 260 + i * 88, 180, 360), 1.5, p.ink, 0.22);
  shp(poly({{x, y + 30}, {x + 290, bot + 60}, {x - 290, bot + 60}}), pick(k)); shp(rot(box(x - 690, y, 1380, 34), x, y, t), deep());
  shp(rot(things(l, x - 480, y, 180), x, y, t), pick(k + 1)); shp(rot(things(m, x + 480, y, 180), x, y, t), pick(k + 2));
}},
{"sunrise", [] {
  F y = g.r(930, 1180), r = g.r(380, 470); glow({1820, y}, 1000, p.a.first, 0.30);
  for (int i = 0; i < 7; i++) line(arcp(1820, y, r + 60 + i * 44 + i * i * 3, 180, 360), i == 0 ? 3 : 1.6, p.ink, 0.6 - i * 0.065);
  if (y < 1000) { shp(dome(1820, y, r), p.a, 1, true); floorBar(y); } else shp(circ(1820, y, r), p.a, 1, true);
}},
{"rainbow", [] {
  int k = g.i(3); F y = 1080; for (int i = 0; i < 6; i++) shp(dome(1830, y, 730 - i * 112), i % 4 == 3 ? p.n : pick(k + i), 0.8);
  shp(circ(1830, y - 86, 86), pick(k + 1), 0.6);
}},
{"tiles", [] {
  int rows = int(std::round(H / 285)); F z = H / rows; int k = g.i(4), cols = 5 + int(std::round(X() * 0.6 / z));
  for (int r = 0; r < rows; r++) for (int q = 0; q < cols; q++) {
    F x = W - X() / 2 - cols * z + q * z, y = r * z; int h = (q * 3 + r * 5 + k + g.i(2)) % 5;
    Duo back[] = {p.n, p.a, p.b, p.c, deep()}, front[] = {p.a, p.c, p.n, p.b, p.b}; Duo bgk = back[h], fk = front[(h + g.i(2)) % 5];
    shp(box(x, y, z + 1, z + 1), bgk, 0); Duo f = fk.first == bgk.first ? p.n : fk;
    clipped(box(x, y, z, z), [&] { switch (g.i(5)) {
      case 0: shp(slice(x, y, z, 0, 90), f, 0.5); break; case 1: shp(slice(x + z, y + z, z, 180, 270), f, 0.5); break; case 2: shp(circ(x + z / 2, y + z / 2, z * 0.36), f, 0.5); break;
      case 3: shp(dome(x + z / 2, y + z, z / 2), f, 0.5); shp(dome(x + z / 2, y + z / 2, z / 2), f, 0.5); break; default: shp(slice(x + z, y, z, 90, 180), f, 0.5); } });
  }
}},
{"cradle", [] {
  int k = g.i(3); F l0 = g.r(620, 720), len = l0 + (bot - 1080) * 0.5, a = g.r(20, 27) * rad * l0 / len; shp(box(1330, -20, 1300, 60), deep());
  line(arcp(2130, 40, len, 90 - 32, 90), 2, p.ink, 0.35, {2, 14});
  for (int i = 0; i < 5; i++) { F x = 1450 + i * 170;
    if (i < 4) { line(pl({{x, 40}, {x, 40 + len}}), 3, p.ink, 0.8); shp(circ(x, 40 + len, 84), i == 0 ? pick(k + 1) : p.n); }
    else { Pt q{2130 + sin(a) * len, 40 + cos(a) * len}; line(pl({{2130, 40}, q}), 3, p.ink, 0.8); shp(circ(q.x, q.y, 84), pick(k)); } }
}},
{"mobile", [] {
  int k = g.i(3); F t = g.r(-6, 6), st = sin(t * rad); line(pl({{1860, min(0.0, top)}, {1860, 190}}), 3, p.ink); shp(rot(pill(1330, 190, 2330, 190, 12), 1860, 190, t), deep());
  F y1 = 190 - 530 * st, y2 = 190 + 470 * st;
  line(pl({{1332, y1}, {1332, y1 + 220}}), 3, p.ink); shp(circ(1332, y1 + 370, 150), pick(k));
  line(pl({{2328, y2}, {2328, y2 + 130}}), 3, p.ink); shp(rot(pill(2040, y2 + 130, 2500, y2 + 130, 12), 2328, y2 + 130, -t), deep());
  line(pl({{2044, y2 + 130 + 284 * st}, {2044, y2 + 330}}), 3, p.ink); shp(bowl(2044, y2 + 330, 170), pick(k + 1));
  line(pl({{2490, y2 + 130}, {2490, y2 + 430}}), 3, p.ink); shp(poly({{2490, y2 + 430}, {2560, y2 + 600}, {2420, y2 + 600}}), pick(k + 2));
  line(pl({{1700, 200}, {1700, 640}}), 3, p.ink); shp(circ(1700, 720, 80), p.n);
}},
{"tower", [] {
  int k = g.i(3); F y = 1080, x = 1820; auto o = [] { return g.r(-34, 34); };
  shp(box(x - 330, y - 190, 660, 230), pick(k)); y -= 190; F d = o(); shp(dome(x + d, y, 210), pick(k + 1)); y -= 210;
  d += o(); shp(box(x + d - 250, y - 70, 500, 70, 35), deep()); y -= 70; d += o(); shp(circ(x + d, y - 125, 125), pick(k + 2)); y -= 250;
  shp(box(x + d - 150, y - 44, 300, 44), p.n); y -= 44; d += o() * 0.6; shp(poly({{x + d - 110, y}, {x + d + 110, y}, {x + d, y - 190}}), pick(k));
}},
{"planet", [] {
  int k = g.i(3); F t = g.r(-28, -14), x = 1830, y = 540; for (int i = 0; i < 4; i++) line(rot(oval(x, y, 520 + i * 70, 150 + i * 30), x, y, t), 1.5, p.ink, 0.3);
  Path r = thick(rot(oval(x, y, 560, 150), x, y, t), 44); shp(r, pick(k + 1)); shp(circ(x, y, 320), pick(k));
  clipped(rot(box(x - 900, y, 1800, 700), x, y, t), [&] { shp(r, pick(k + 1)); });
  shp(circ(2380, 190, 54), pick(k + 2)); shp(circ(1240, 830, 34), p.n);
}},
{"flower", [] {
  int k = g.i(3); F n[][3] = {{1420, 560, 150}, {1860, 360, 200}, {2290, 640, 130}}; Duo green = p.light ? p.b : p.c;
  for (int i = 0; i < 3; i++) { F x = n[i][0], y = n[i][1], r = n[i][2]; shp(pill(x, y, x, 1140, 14), green, 0.4);
    F ly = y + (1080 - y) * 0.6; shp(Pen().move(x, ly + 90).quad(x + 190, ly - 40, x + 30, ly - 60).quad(x, ly + 90, x + 170, ly + 100), green, 0.5);
    int m = 6 + i * 2; Duo kk = i == 1 ? p.a : i == 0 ? p.c : p.n, k2 = kk.first == p.c.first && !p.light ? p.b : kk;
    for (int j = 0; j < m; j++) shp(rot(oval(x, y - r * 0.62, r * 0.30, r * 0.52), x, y, F(j) * 360 / m + k * 9), k2, 0.35);
    shp(circ(x, y, r * 0.32), k2.first == p.b.first ? p.a : deep(), 0.4); }
}},
{"boat", [] {
  Duo hull = dark ? p.n : deep(); int k = g.i(2); F x = 1820, y = 540; Path q = circ(x, y, 470); shp(q, plate());
  clipped(q, [&] { shp(circ(x + 190, y - 130, 120), p.a, 0);
    for (int i = 0; i < 4; i++) { shp(wavePath(y + 190 + i * 78, 16, 250, i * 0.3), i % 2 == 0 ? (p.light ? p.b : Duo{p.bg.second, p.bg.first}) : p.c, 0.5);
      if (i == 0) { F b = x - 60, h = y + 216; shp(poly({{b, h - 60}, {b, h - 440}, {b + 230, h - 60}}), k == 0 ? p.a : hull); shp(poly({{b - 20, h - 60}, {b - 20, h - 360}, {b - 170, h - 60}}), k == 0 ? hull : p.a);
        shp(poly({{b - 210, h - 44}, {b + 260, h - 44}, {b + 170, h + 40}, {b - 130, h + 40}}), hull); } } });
  line(circ(x, y, 500), 2, p.ink, 0.5);
}},
{"mountains", [] {
  int k = g.i(2); F sx = g.r(1650, 1950), sy = g.r(290, 400); shp(circ(sx, sy, 170), p.a); shp(poly({{1420, 1110}, {2160, 250}, {2900, 1110}}), p.c);
  shp(poly({{2160, 250}, {2290, 401}, {2220, 440}, {2150, 390}, {2090, 440}, {2030, 401}}), p.n, 0.3);
  shp(poly({{1080, 1110}, {1560, 560}, {2040, 1110}}), k == 0 ? p.b : deep()); shp(poly({{1800, 1110}, {2300, 700}, {2800, 1110}}), k == 0 ? deep() : p.b);
}},
{"coffee", [] {
  int k = g.i(3); F x = 1780; for (int i = 0; i < 3; i++) line(squiggle(x - 110 + i * 110, 440, 90 + (i % 2) * 70, 26), 12, p.ink, 0.35);
  shp(thick(circ(x + 262, 590, 92), 40), pick(k)); shp(Pen().move(x - 250, 480).to(x + 250, 480).to(x + 250, 570).arc(x, 570, 250, 0, pi).close(), pick(k));
  shp(box(x - 250, 560, 500, 44), p.n, 0); shp(box(x - 430, 816, 860, 36, 18), p.n); shp(box(onScreen(1100), 852, W, max(400.0, bot - 800)), deep());
}},
{"radio", [] {
  int k = g.i(2); shp(box(1160, 250, 1280, 600, 34), plate(), 1.4); for (int r = 0; r < 13; r++) for (int q = 0; q < 13; q++) flat(circ(1240 + q * 38, 322 + r * 38, 10), 0x1A1A1A, 0.85);
  shp(circ(2060, 470, 170), k == 0 ? (dark ? p.n : Duo{0xFFFFFF, 0xDAD6CC}) : p.a);
  for (int i = 0; i < 41; i++) { F t = (i * 6 + 150) * rad, e = i % 5 == 0 ? 216 : 204; line(pl({{2060 + cos(t) * 190, 470 + sin(t) * 190}, {2060 + cos(t) * e, 470 + sin(t) * e}}), 2.5, dark ? p.ink : 0x1A1A1A, 0.8); }
  F a = g.r(170, 370) * rad; line(pl({{2060 + cos(a) * 90, 470 + sin(a) * 90}, {2060 + cos(a) * 150, 470 + sin(a) * 150}}), 9, k == 0 ? 0xE23C0C : 0xFFFFFF);
  for (int i = 0; i < 3; i++) shp(circ(1880 + i * 110, 760, 34), i == g.i(3) ? p.a : Duo{0x4A4A4C, 0x1A1A1A}, 0.4);
  shp(box(2210, 738, 170, 44, 22), dark ? Duo{0x1A1A1A, 0x222222} : Duo{0xDAD6CC, 0xC9C5BA}, 0); shp(circ(2232 + g.r(0, 126), 760, 22), p.a, 0.3);
}},
{"record", [] {
  int k = g.i(3); F x = 1700, y = 540; shp(box(1130, 60, 1500, 960, 40), plate(), 1.3); shp(circ(x, y, 420), dark ? Duo{0x1B1B1E, 0x070708} : Duo{0x2A2A2E, 0x101012});
  for (int i = 0; i < 24; i++) line(circ(x, y, 168 + i * 10.4), 1.2, 0xFFFFFF, i % 6 == 0 ? 0.25 : 0.09);
  clipped(circ(x, y, 420), [&] { for (F t : {0, 180}) flat(slice(x, y, 420, 300 + t, 326 + t), 0xFFFFFF, 0.10); });
  shp(circ(x, y, 140), pick(k), 0); shp(circ(x, y, 12), p.n, 0); shp(circ(2330, 230, 84), dark ? Duo{0x8E887B, 0x615C52} : Duo{0xE4E0D6, 0xBDB8AB});
  shp(thick(pl({{2330, 230}, {2290, 660}, {2070, 800}}), 20), dark ? Duo{0xB9B2A3, 0x8E887B} : Duo{0x77736A, 0x3A3833}); shp(rot(box(2000, 780, 110, 54, 8), 2070, 800, -32), p.a); shp(circ(2330, 880, 50), p.a, 0.5);
}},
{"fan", [] {
  int k = g.i(3); alpha = 0.94; for (int i = 0; i < 9; i++) shp(rot(box(1760, 170, 120, 800, 60), 1820, 930, -72 + i * 18), i % 4 == 3 ? p.n : pick(k + i), 0.7);
  alpha = 1; shp(circ(1820, 930, 62), deep(), 0.5);
}},
{"dominoes", [] {
  int k = g.i(3); F y = 860; floorBar(y);
  for (int i = 0; i < 8; i++) { F x = 1290 + i * 150, t = max(0, 58 - i * 13); shp(rot(box(x - 54, y - 470, 54, 470, 6), x, y, i < 5 ? t : 0), i == 7 ? pick(k + 1) : i % 2 == 0 ? pick(k) : p.n, 0.8); }
  shp(circ(1170, y - 60, 60), pick(k + 2));
}},
{"bars", [] {
  int k = g.i(3); F ph = g.u() * 6; int n = 9 + int(std::ceil(X() / 2 / 164)), j = 0; vector<F> tops;
  for (int i = 0; i < n; i++) { F x = 1130 + i * 164, h = 330 + 190 * sin(i * 0.8 + ph) + i * 14; tops.push_back(bot - h); shp(box(x, bot - h, 134, h + 200, 67), i % 4 == 2 ? p.n : pick(k + i), 1, true); if (tops[i] < tops[j]) j = i; }
  shp(circ(1130 + j * 164 + 67, tops[j] - 64, 60), pick(k + j + 1));
}},
{"arches", [] {
  int k = g.i(3); F x = 1840; for (int i = 0; i < 6; i++) shp(arch(x + i * 8, 1220 - i * 190, 70 + i * 108, bot + 60), i == 5 ? p.n : i % 3 == 2 ? deep() : pick(k + i), 1.1);
  shp(circ(x + 44, 1000, 44), p.a, 0.5);
}},
{"waves", [] {
  int k = g.i(3); shp(circ(g.r(1500, 2150) * W / 2560, 760, 130), p.a);
  for (int i = 0; i < 5; i++) shp(wavePath(745 + i * 76, 34 - i * 3, 900 - i * 70, g.u()), i == 2 ? p.n : pick(k + i + 1), 0.9, true);
}},
{"hill", [] {
  auto f = [](F x) { return 1010 - (330 + E() * 0.45) * exp(-pow((x - 1420 * W / 2560) / (560 * W / 2560), 2)); };
  Pen m; m.move(-60, bot + 80); for (F x = -60; x <= W + 60; x += 8) m.to(x, f(x)); m.to(W + 60, bot + 80).close();
  F r = 84, bx = 160 + F(doy) / yearDays * (2240 + X()), sl = (f(bx + 4) - f(bx - 4)) / 8, n = sqrt(1 + sl * sl); Pt q{bx + sl / n * r, f(bx) - r / n}; shp(m, pick(g.i(2) + 1), 1, true);
  Pen tr; tr.move(0, f(0) - r); for (F x = 0; x < bx - r; x += 8) tr.to(x, f(x) - r);
  line(tr, 3, p.ink, 0.5, {2, 16}); shp(circ(q.x, q.y, r), p.a); line(pl({{bx, f(bx) + 40}, {bx, f(bx) + 76}}), 3, p.n.first, 0.9);
}},
{"capsules", [] {
  int k = g.i(3); F up[] = {0.62, 0.95, 0.74, 1.0, 0.55, 0.84}, o[] = {0, 40, 130, 20, 180, 90}; int m = g.i(6);
  for (int i = 0; i < 7; i++) { F x = 1165 + i * 212, q = o[(i + m) % 6], l = up[(i + m) % 6] * 820; shp(pill(x + q * 0.5, 990 - q * 0.8, x + (q + l) * 0.5, 990 - (q + l) * 0.8, 118), i % 4 == 3 ? p.n : pick(k + i)); }
  shp(circ(1190, 250, 74), pick(k + 2));
}},
{"eclipse", [] {
  int k = g.i(3); F d = g.r(130, 240); for (int i = 0; i < 5; i++) line(circ(1830, 540, 400 + i * 76), 1.6, p.ink, 0.36 - i * 0.05);
  Path a = circ(1830 - d, 540, 300), b = circ(1830 + d, 540, 300); shp(a, pick(k)); shp(b, pick(k + 1)); clipped(a, [&] { shp(b, p.n, 0); });
}},
{"phases", [] {
  for (int i = 0; i < 7; i++) { F x = 230 + i * (W - 460) / 6, r = 128, y = 800 - 56 * sin(F(i) / 6 * pi); shp(circ(x, y, r), deep()); F k = 3 - std::abs(i - 3);
    clipped(circ(x, y, r), [&] { if (i == 3) shp(circ(x, y, r + 1), p.a, 0); else { Path q = moonLit(x, y, r + 1, -0.72 + k * 0.5); shp(i < 3 ? q : rot(q, x, y, 180), i == 2 || i == 4 ? p.b : p.n, 0); } }); }
  line(pl({{0, 990}, {W, 990}}), 1.6, p.ink, 0.35);
}},
{"fish", [] {
  int k = g.i(3);
  auto f = [](F x, F y, F s, Duo a, Duo b) {
    Path m = Pen().move(x - 430 * s, y).quad(x + 430 * s, y, x, y - 560 * s).quad(x - 430 * s, y, x, y + 560 * s);
    shp(poly({{x + 330 * s, y}, {x + 640 * s, y - 230 * s}, {x + 560 * s, y}, {x + 640 * s, y + 230 * s}}), b); shp(m, a);
    clipped(m, [&] { for (int r = 0; r < 5; r++) for (int q = 0; q < 5; q++) line(arcp(x - 40 * s + q * 96 * s, y - 190 * s + r * 96 * s + (q % 2 == 0 ? 0 : 48 * s), 48 * s, 90, 270), 5 * s, b.second, 0.75);
      shp(circ(x - 620 * s, y, 420 * s), b, 0.3); });
    shp(circ(x - 290 * s, y - 40 * s, 40 * s), p.n, 0); shp(circ(x - 296 * s, y - 40 * s, 18 * s), deep(), 0); };
  f(1800, 470, 1.05, pick(k), pick(k + 1)); f(1400, 900, 0.32, pick(k + 1), pick(k + 2)); for (int i = 0; i < 4; i++) line(circ(1230 - (i % 2) * 34, 380 - i * 88, 14 + i * 7), 3, p.ink, 0.6);
}},
{"kite", [] {
  int k = g.i(3); F x = 1960, y = 400, t = 28; Pt v[] = {{x, y - 290}, {x + 215, y}, {x, y + 380}, {x - 215, y}};
  line(Pen().move(x - 178, y + 335).curve(1330, 830, 1700, 1010, 1560, 640).curve(1110, 1000, 1210, 940, 1180, 1000), 5, p.ink, 0.8);
  Pt bows[] = {{1600, 830}, {1420, 786}, {1230, 925}}; for (int i = 0; i < 3; i++) { auto [a, b] = bows[i]; for (F s : {-50, 50}) shp(rot(poly({{a, b}, {a + s, b - 30}, {a + s, b + 30}}), a, b, -20), pick(k + i), 0.4); }
  Duo ks[] = {pick(k), pick(k + 1), p.n, pick(k + 2)}; for (int i = 0; i < 4; i++) shp(rot(poly({v[i], v[(i + 1) % 4], {x, y}}), x, y, t), ks[i], i == 0 ? 1.2 : 0.2);
}},
{"umbrella", [] {
  int k = g.i(3); F x = 1830, y = 560, r = 440, t0 = top, b0 = bot;
  Path rain{[=](cairo_t* m) { box(1080, t0, W, b0 - t0)(m); poly({{x - r + 20, y}, {x + r, y}, {x + r - 150, b0}, {x - r - 130, b0}})(m); }};
  clipped(rain, [&] { int nx = 16 + int(std::ceil(X() / 2 / 92)), n = nx * int(std::ceil((bot - top) / 185));
    for (int i = 0; i < n; i++) { F a = 1130 + (i % nx) * 92 + g.r(-14, 14), b = top + (i / nx) * 185 + (i % 3) * 62 + g.r(-20, 20), l = g.r(50, 96); line(pl({{a, b}, {a - l * 0.28, b + l}}), 5, i % 5 == 0 ? p.a.first : p.ink, 0.5); } }, true);
  shp(thick(pl({{x, y - r - 30}, {x, 900}}), 16), deep()); shp(thick(arcp(x + 48, 900, 48, 0, 180), 16), deep()); Path m = dome(x, y, r); shp(m, pick(k));
  clipped(m, [&] { shp(oval(x, y, r * 0.66, r), p.n, 0); shp(oval(x, y, r * 0.24, r), pick(k), 0); });
}},
{"lamps", [] {
  int k = g.i(3); Pt at[] = {{1330, 330}, {1820, 520}, {2300, 250}};
  for (int i = 0; i < 3; i++) { F x = at[i].x, y = at[i].y + g.r(-50, 50), r = 150; int h = p.light ? 0xFFFFFF : 0xFFE7A6;
    clipped(poly({{x - r, y}, {x + r, y}, {x + r + 230, bot}, {x - r - 230, bot}}), [&] { lin(c, {0, y}, {0, bot}, {{0, col(h, p.light ? 0.75 : 0.50)}, {1, col(h, 0)}}); });
    line(pl({{x, min(0.0, top)}, {x, y - r}}), 4, p.ink); shp(circ(x, y, 46), p.n, 0); shp(dome(x, y, r), pick(k + i)); shp(box(x - 16, y - r - 34, 32, 40), deep(), 0); }
}},
{"clock", [] { int k = g.i(2), h = g.i(12), m = g.i(12) * 5 + 2; clock(k, h, m, g.r(0, 360) * rad); }},
{"midnight", [] { clock(1, 11, 58, 150 * rad); }},
{"window", [] {
  int k = g.i(4); F xs[] = {1865, 1475, 2060, 1670}, x = xs[g.i(4)] * W / 2560;
  switch (k) { case 0: shp(circ(x, 1210, 500), p.a, 1.5, true); break; case 1: shp(thick(arcp(x, 1120, 340, 180, 360), 190, butt), p.a, 1.5); break; case 2: shp(rot(box(x - 300, 850, 600, 600, 40), x, 1150, 45), p.a, 1.5); break;
    default: shp(dome(x - 230, 1090, 390), p.a, 1.5); shp(dome(x + 250, 1090, 260), p.b, 1.5); }
}},
{"ring", [] { int k = g.i(3); shp(thick(circ(2150, 420, 560), 230), pick(k), 1.6); shp(circ(2150, 420 + 445 - 120, 120), pick(k + 1)); line(circ(2150, 420, 700), 1.8, p.ink, 0.4); }},
{"strings", [] {
  int n = 34; F x0 = 1200, y0 = top + 60, z = 960, v = bot - top - 120; Pt q[] = {{x0, y0}, {x0 + z + 240, y0}, {x0 + z + 240, y0 + v}, {x0, y0 + v}}; int m = g.i(2), ks[] = {p.a.first, p.ink, p.light ? p.b.first : p.c.first, p.ink};
  for (int e = 0; e < 4; e++) { if (m == 1 && e % 2 == 1) continue; Pt a = q[e], b = q[(e + 1) % 4], d = q[(e + 2) % 4];
    for (int i = 0; i <= n; i++) { F t = F(i) / n; line(pl({{a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t}, {b.x + (d.x - b.x) * t, b.y + (d.y - b.y) * t}}), 2.2, ks[e], 0.85); } }
  shp(circ(x0 + (z + 240) / 2, y0 + v / 2, 130), p.a);
}},
{"dots", [] {
  F fx = g.r(1500, 2300), fy = g.r(250, 830) * (bot / 1080); int k = g.i(3), m = g.i(2), cols = 15 + int(std::ceil(X() / 2 / 98)), nr = int(std::round((fy - 50) / 98)), nq = int(std::round((fx - 1170) / 98));
  for (int r = 0; r < int(bot / 98); r++) for (int q = 0; q < cols; q++) { F x = 1170 + q * 98, y = 50 + r * 98, d = hypot(x - fx, y - fy), s = m == 0 ? max(7.0, 47 - d / 19) : min(45.0, 8 + d / 20); shp(circ(x, y, s), r == nr && q == nq ? pick(k + 1) : pick(k), s > 24 ? 0.25 : 0); }
}},
{"spiral", [] {
  F x = 1104, y = 90, w = 1456, h = 900; int k = g.i(3);
  for (int i = 0; i < 9; i++) { F s = min(w, h), sx = x, sy = y, a; Pt ctr;
    switch (i % 4) { case 0: ctr = {x + s, y + s}; a = 180; x += s; w -= s; break; case 1: ctr = {x, y + s}; a = 270; y += s; h -= s; break; case 2: sx = x + w - s; ctr = {sx, y}; a = 0; w -= s; break; default: sy = y + h - s; ctr = {x + s, sy}; a = 90; h -= s; }
    shp(box(sx, sy, s + 1, s + 1), i % 2 == 0 ? p.n : deep(), 0); clipped(box(sx, sy, s, s), [&] { shp(slice(ctr.x, ctr.y, s, a, a + 90), pick(k + i), 0.6); }); }
}},
{"balloon", [] {
  int k = g.i(3); F x = 1860, y = 420, r = 330; F clouds[][3] = {{1200, 300, 260}, {2230, 800, 330}, {1290, 840, 200}}; for (auto [a, b, w] : clouds) { shp(pill(a, b, a + w, b, 70), p.n, 0.7); shp(circ(a + w * 0.45, b - 26, 58), p.n, 0); }
  line(pl({{x - 120, y + 290}, {x - 62, y + 470}}), 4, p.ink); line(pl({{x + 120, y + 290}, {x + 62, y + 470}}), 4, p.ink); shp(poly({{x - 215, y + 240}, {x + 215, y + 240}, {x + 90, y + 390}, {x - 90, y + 390}}), pick(k));
  Path q = circ(x, y, r); shp(q, pick(k)); clipped(q, [&] { F ws[] = {250, 150, 52}; for (int i = 0; i < 3; i++) shp(oval(x, y, ws[i], r), i % 2 == 0 ? p.n : pick(k), 0); }); shp(box(x - 70, y + 470, 140, 104, 16), deep());
}},
{"skyline", [] {
  shp(circ(g.r(1500, 2200) * W / 2560, 720, 110), p.a); F x = -30;
  for (int i = 0; x < W; i++) { F w = g.r(130, 260), h = g.r(180, 390); Duo k = i % 4 == 1 ? p.n : i % 4 == 3 ? pick(1) : i % 4 == 0 ? deep() : pick(2); shp(box(x, bot - h, w, h + 60), k, 0.8, true);
    if (i % 3 == 1) shp(dome(x + w / 2, bot - h + 1, w / 2 * 0.8), k, 0.4);
    int lit = i % 4 == 0 ? p.a.first : p.d; for (F yy = bot - h + 38; yy < bot - 30; yy += 50) for (F xx = x + 26; xx < x + w - 34; xx += 38) if (g.u() < 0.55) flat(box(xx, yy, 16, 24), lit, 0.8);
    x += w + g.r(-4, 10); }
}},
{"bicycle", [] {
  int k = g.i(3); F y = 700; Pt a{1470, y}, b{2170, y}, cr{1770, y + 10}, st{1670, 350}, hd{2060, 350}; Duo dk = p.light ? deep() : p.n; floorBar(y + 237);
  for (Pt q : {a, b}) { shp(thick(circ(q.x, q.y, 226), 22), dk); for (int i = 0; i < 12; i++) { F t = i * 30 * rad; line(pl({q, {q.x + cos(t) * 216, q.y + sin(t) * 216}}), 1.6, p.ink, 0.5); } }
  shp(thick(Pen().move(a.x, a.y).to(cr.x, cr.y).to(hd.x, hd.y).to(st.x, st.y).to(a.x, a.y).move(cr.x, cr.y).to(1650, 290).move(b.x, b.y).to(2030, 250), 22), pick(k), 0.6);
  shp(pill(1590, 280, 1720, 280, 34), p.a.first == pick(k).first ? (p.light ? p.b : p.n) : p.a); shp(thick(pl({{2030, 250}, {2120, 230}, {2150, 290}}), 20), dk); shp(circ(cr.x, cr.y, 46), dk);
}},
{"plane", [] {
  int k = g.i(3); line(Pen().move(1110, 960).curve(1560, 560, 1420, 980, 1700, 800).curve(1380, 640, 1450, 380, 1290, 500).curve(1960, 560, 1480, 800, 1780, 700), 5, p.ink, 0.6, {2, 18});
  shp(circ(2200, 300, 330), pick(k + 1), 0.8); shp(poly({{2460, 190}, {2060, 470}, {2090, 690}, {2180, 540}}), deep()); shp(poly({{2460, 190}, {1740, 390}, {2060, 470}}), p.n); shp(poly({{2460, 190}, {2150, 520}, {2350, 700}}), pick(k + 1).first == p.a.first ? p.b : p.a);
}},
// ---------- special days ----------
{"heart", [] {
  F x = 1830, y = 600, s = 440, d = s / 2 * 0.7071; shp(rot(box(x - s / 2, y - s / 2, s, s), x, y, 45), p.a, 1.3); shp(circ(x - d, y - d, s / 2), p.a, 0); shp(circ(x + d, y - d, s / 2), {p.a.first, p.a.first}, 0.7);
  shp(circ(2400, 260, 44), p.c); for (int i = 0; i < 4; i++) line(circ(x, y - 60, 500 + i * 70), 1.6, p.ink, 0.25);
}},
{"egg", [] {
  F x = 1820; Path m = Pen().move(x, 110).curve(x + 330, 620, x + 190, 110, x + 330, 400).arc(x, 620, 330, 0, pi).curve(x, 110, x - 330, 400, x - 190, 110); shp(m, p.n, 1.5);
  clipped(m, [&] { shp(box(x - 400, 330, 800, 90), p.a, 0); shp(box(x - 400, 700, 800, 300), p.b, 0); for (int i = 0; i < 9; i++) { shp(poly({{x - 405 + i * 90, 600}, {x - 315 + i * 90, 600}, {x - 360 + i * 90, 480}}), p.c, 0); shp(dome(x - 360 + i * 90, 701, 45), p.a, 0); } });
}},
{"crown", [] {
  F x = 1830; shp(poly({{x - 440, 800}, {x - 440, 330}, {x - 220, 560}, {x, 230}, {x + 220, 560}, {x + 440, 330}, {x + 440, 800}}), p.a, 1.4, true); shp(box(x - 440, 720, 880, 110), deep());
  for (Pt q : {Pt{-440, 300}, Pt{0, 200}, Pt{440, 300}}) shp(circ(x + q.x, q.y, 54), p.b);
  for (int i = 0; i < 5; i++) shp(circ(x - 320 + i * 160, 775, 26), i % 2 == 0 ? p.n : p.b, 0.3);
}},
{"candle", [] {
  F x = 1850; glow({x, 400}, 760, 0xFFD58A, 0.45); shp(box(x - 46, 560, 92, 700), p.n); line(pl({{x, 560}, {x, 520}}), 5, 0x2A2A2A);
  shp(Pen().move(x, 330).curve(x, 530, x + 90, 440, x + 64, 530).curve(x, 330, x - 64, 530, x - 90, 440), {0xFFE9A8, 0xFFA63F}, 0, true);
}},
{"birds", [] {
  F v[][3] = {{1300, 800, 0.7}, {1560, 560, 1.0}, {1950, 330, 1.35}, {2300, 620, 0.85}, {1900, 850, 0.55}}; Duo one[] = {p.a, p.n, p.b, p.a, p.n}, two[] = {p.n, p.b, p.a, p.n, p.b};
  for (int i = 0; i < 5; i++) { F s = 150 * v[i][2]; shp(slice(v[i][0], v[i][1], s, 180, 270), one[i]); shp(slice(v[i][0], v[i][1] - s, s, 0, 90), two[i], 0.5); }
  for (int i = 0; i < 5; i++) line(Pen().move(1080, 1010 - i * 20).quad(2600 + X() / 2, 60 - i * 20, 2000 + X() / 4, 1000 - i * 20), 2, p.ink, 0.25);
}},
{"odd", [] { for (int r = 0; r < 4; r++) for (int q = 0; q < 6; q++) { F x = 1200 + q * 236, y = 170 + r * 246; if (r == 2 && q == 3) shp(rot(box(x - 78, y - 78, 156, 156), x, y, 9), p.a); else shp(circ(x, y, 88), p.b); } }},
{"half", [] { F x = 1820, y = 540; shp(slice(x - 16, y, 420, 90, 270), p.a, 1.4); shp(slice(x + 16, y, 420, -90, 90), p.b, 1.4); line(pl({{x, top}, {x, bot}}), 2, p.ink, 0.6); }},
{"pi", [] { F x = 1820; line(circ(x, 540, 440), 2, p.ink, 0.5); shp(circ(x, 540, 390), p.a, 1.4); shp(box(x - 220, 360, 440, 62), p.n, 0.7); shp(box(x - 130, 400, 62, 330), p.n, 0.5); shp(box(x + 70, 400, 62, 330), p.n, 0.5); }},
{"moonlanding", [] {
  shp(circ(1900, 1280, 760), p.n, 1.4); F v[][3] = {{1550, 800, 60}, {1800, 960, 90}, {2200, 760, 70}, {2050, 640, 34}, {1700, 690, 30}, {2380, 950, 80}}; for (auto [a, b, r] : v) shp(circ(a, b, r), dark ? Duo{0xA89E8B, 0xC2B8A5} : Duo{0xD9CFBC, 0xEFE4CF}, 0);
  shp(box(1916, 260, 10, 270), p.b, 0.4); shp(box(1926, 260, 190, 120), p.a, 0.6); shp(circ(1290, 230, 90), p.b); clipped(circ(1290, 230, 90), [] { shp(circ(1250, 200, 60), p.c, 0); });
  for (int i = 0; i < 5; i++) shp(oval(1890 - i * 66, 536 + i * i * 4 + 6, 13, 6), {0xA89C86, 0xA89C86}, 0);
}},
{"rocket", [] {
  F x = 1830, t = 18; for (int i = 0; i < 4; i++) line(circ(1830, 1400, 700 + i * 160), 1.6, p.ink, 0.3);
  Path m = Pen().move(x, 90).quad(x + 120, 430, x + 120, 230).to(x + 120, 700).to(x - 120, 700).to(x - 120, 430).quad(x, 90, x - 120, 230);
  shp(rot(poly({{x - 90, 700}, {x + 90, 700}, {x, 980}}), x, 540, t), {0xFFE08A, 0xFF7A3C}); shp(rot(poly({{x - 120, 520}, {x - 240, 760}, {x - 120, 700}}), x, 540, t), p.a); shp(rot(poly({{x + 120, 520}, {x + 240, 760}, {x + 120, 700}}), x, 540, t), p.a);
  shp(rot(m, x, 540, t), p.n); shp(rot(circ(x, 380, 58), x, 540, t), p.b, 0.3); shp(circ(2330, 850, 90), p.c);
}},
{"ladder", [] {
  auto q = [](F x, F y) { return rot(box(x, y, 26, 1000, 8), 1700, 600, 14); }; shp(circ(2230, 300, 170), p.a); shp(q(1560, 90), p.n); shp(q(1840, 90), p.n); for (int i = 0; i < 8; i++) shp(rot(box(1570, 170 + i * 112, 290, 22, 6), 1700, 600, 14), p.n, 0.5);
  F x = 2130, y = 900; Duo d = deep(); shp(dome(x, y + 180, 130), d); shp(circ(x + 130, y + 20, 70), d, 0); shp(poly({{x + 72, y - 10}, {x + 82, y - 100}, {x + 128, y - 45}}), d, 0); shp(poly({{x + 188, y - 10}, {x + 178, y - 100}, {x + 132, y - 45}}), d, 0);
  shp(circ(x + 108, y + 14, 9), p.b, 0); shp(circ(x + 154, y + 14, 9), p.b, 0); shp(thick(arcp(x - 150, y + 80, 80, 90, 300), 26), d, 0);
}},
{"leaves", [] {
  F v[][4] = {{1250, 260, 130, 20}, {1560, 640, 190, -30}, {1900, 260, 170, 65}, {2230, 660, 210, 15}, {1820, 930, 120, 100}, {2430, 200, 120, -50}}; Duo ks[] = {p.a, p.b, p.c, p.a, p.b, p.n};
  for (int i = 0; i < 6; i++) { auto [x, y, r, t] = v[i]; shp(rot(Pen().move(x - r, y).quad(x + r, y, x, y - r * 1.15).quad(x - r, y, x, y + r * 1.15), x, y, t), ks[i]); line(rot(pl({{x - r * 1.25, y}, {x + r * 0.6, y}}), x, y, t), 5, p.d, 0.8); }
}},
{"longnight", [] {
  glow({1830, 900}, 700, 0xFF9A54, 0.5); shp(dome(1830, 900, 130), p.a); floorBar(900);
  for (int i = 0; i < 26; i++) { F x = 1100 + g.u() * (1440 + X() / 2), y = top + 40 + g.u() * (600 - top); flat(circ(x, y, g.r(2, 5)), p.ink, 0.8); }
  line(arcp(1830, 900, 700, 180, 360), 1.6, p.ink, 0.3); line(arcp(1830, 900, 200, 180, 360), 3, p.ink, 0.8);
}},
{"bigsun", [] {
  glow({1900, 540}, 1000, dark ? p.a.first : 0xFFFFFF, dark ? 0.35 : 0.5); for (int i = 0; i < 36; i++) { F t = i * 10 * rad, e = i % 2 == 0 ? 640 : 590; line(pl({{1900 + cos(t) * 520, 540 + sin(t) * 520}, {1900 + cos(t) * e, 540 + sin(t) * e}}), 7, p.a.first); }
  shp(circ(1900, 540, 470), p.a, 1.4);
}},
{"cat", [] {
  F x = 1830, y = 560; shp(dome(x, 1090, 430), p.a); shp(poly({{x - 270, y - 60}, {x - 240, y - 400}, {x - 40, y - 230}}), p.a); shp(poly({{x + 270, y - 60}, {x + 240, y - 400}, {x + 40, y - 230}}), p.a); shp(circ(x, y, 280), p.a, 0.5);
  for (F s : {-1, 1}) { shp(circ(x + s * 110, y - 30, 50), p.n, 0); shp(oval(x + s * 110, y - 30, 15, 42), deep(), 0); for (int i = 0; i < 3; i++) line(pl({{x + s * 90, y + 80 + i * 14}, {x + s * 380, y + 40 + i * 50}}), 4, p.ink, 0.8); }
  shp(poly({{x - 34, y + 50}, {x + 34, y + 50}, {x, y + 88}}), deep(), 0); line(arcp(x - 34, y + 88, 34, 0, 180), 5, p.d); line(arcp(x + 34, y + 88, 34, 0, 180), 5, p.d);
}},
{"pumpkin", [] {
  F x = 1830, y = 620, ws[] = {430, 300, 150}; shp(box(x - 34, 190, 68, 150, 16), {0x5E8F4A, 0x35602B}); for (int i = 0; i < 3; i++) shp(oval(x, y, ws[i], 330), i % 2 == 0 ? Duo{0xFF8A2B, 0xD9500F} : Duo{0xFF9A3D, 0xEA6518}, i == 0 ? 1.4 : 0.35);
  Duo k{0xFFF0A8, 0xFFD24F}, tooth{0xFF8A2B, 0xF07A20}; shp(poly({{x - 230, y - 30}, {x - 80, y - 30}, {x - 155, y - 160}}), k, 0); shp(poly({{x + 230, y - 30}, {x + 80, y - 30}, {x + 155, y - 160}}), k, 0); shp(bowl(x, y + 60, 230), k, 0);
  shp(box(x - 110, y + 58, 60, 54), tooth, 0); shp(box(x + 40, y + 58, 60, 54), tooth, 0);
}},
{"lantern", [] {
  Duo k[] = {p.a, p.b, p.c}; F v[][3] = {{1360, 420, 150}, {1830, 600, 210}, {2300, 380, 140}};
  for (int i = 0; i < 3; i++) { auto [x, y, r] = v[i]; glow({x, y}, r * 2.6, 0xFFD27A, 0.45); line(pl({{x, min(0.0, top)}, {x, y - r}}), 4, p.ink); shp(circ(x, y, r), k[i]);
    cairo_save(c); cairo_new_path(c); circ(x, y, r)(c); cairo_clip(c); for (F w : {0.68, 0.3}) line(oval(x, y, r * w, r), 3, 0xFFFFFF, 0.55); cairo_restore(c);
    shp(box(x - r * 0.4, y - r - 14, r * 0.8, 28, 6), deep(), 0.3); shp(box(x - r * 0.4, y + r - 14, r * 0.8, 28, 6), deep(), 0.3); line(pl({{x, y + r + 14}, {x, y + r + 90}}), 6, p.a.first); }
}},
{"letterS", [] {
  Path m = Pen().arc(1830, 370, 180, -0.35, pi / 2, true).arc(1830, 730, 180, -pi / 2, pi - 0.35); Duo choc{0x8A4B2A, 0x4A2212}, ks[] = {p.a, p.b, p.n}; shp(thick(m, 170, butt), choc, 1.6);
  for (int i = 0; i < 22; i++) { F x = 1120 + g.u() * (1400 + X() / 2), y = top + 60 + g.u() * (bot - top - 120); shp(circ(x, y, g.r(12, 24)), ks[i % 3], 0.4); }
  shp(thick(m, 170, butt), choc, 0.6); shp(thick(m, 66, butt), {0xA5673F, 0x6E3A20}, 0);
}},
{"star", [] {
  F x = 1830, hs[] = {150, 230, 120, 190, 260}; glow({x, 420}, 900, 0xFFE3A0, 0.45); for (int i = 0; i < 16; i++) { F t = i * 22.5 * rad, e = i % 2 == 0 ? 560 : 440; line(pl({{x + cos(t) * 330, 420 + sin(t) * 330}, {x + cos(t) * e, 420 + sin(t) * e}}), 3, p.ink, 0.5); }
  shp(starPath(x, 420, 290, 8, 0.42), p.a, 1.2);
  for (int i = 0; i < 5; i++) { F a = 1130 + i * 300, q = hs[i]; shp(box(a, bot - q, 210, q + 50), deep()); shp(poly({{a - 20, bot - q}, {a + 230, bot - q}, {a + 105, bot - q - 100}}), i % 2 == 0 ? p.c : p.b); shp(box(a + 84, bot - q + 50, 42, 52), p.a, 0); }
}},
{"tree", [] {
  F x = 1830; shp(box(x - 48, 900, 96, 300), {0x7A4A2A, 0x4A2A16}); for (int i = 3; i >= 0; i--) { F y = 210 + i * 170, w = 190 + i * 90; shp(poly({{x - w, y + 240}, {x + w, y + 240}, {x, y - 60}}), i % 2 == 0 ? p.b : Duo{p.b.first, p.b.first}); }
  Pt v[] = {{-60, 330}, {90, 420}, {-150, 540}, {40, 600}, {190, 640}, {-240, 780}, {-40, 790}, {150, 830}, {290, 870}}; Duo ks[] = {p.a, p.c, p.n}; for (int i = 0; i < 9; i++) shp(circ(x + v[i].x, v[i].y, 26), ks[i % 3], 0.4);
  shp(starPath(x, 140, 80, 5, 0.45), p.c, 0.6);
}},
{"gift", [] {
  F x = 1820; shp(box(x - 360, 430, 720, 700), p.a, 1.3); shp(box(x - 410, 330, 820, 150), {p.a.first, p.a.first}, 0.8); shp(box(x - 62, 330, 124, 800), p.n, 0.3); shp(rot(thick(oval(x - 130, 240, 130, 76), 40), x - 130, 240, 24), p.n); shp(rot(thick(oval(x + 130, 240, 130, 76), 40), x + 130, 240, -24), p.n);
  shp(circ(x, 310, 52), p.n, 0.5); shp(box(2250, 760, 260, 400), p.b); shp(box(2356, 760, 48, 400), p.c, 0);
}},
{"fireworks", [] {
  F v[][3] = {{1800, 420, 370}, {2300, 300, 220}, {1330, 720, 230}, {2240, 830, 200}}; Duo ks[] = {p.a, p.c, p.b, p.a};
  for (int i = 0; i < 4; i++) { auto [x, y, r] = v[i]; Duo k = ks[i]; int n = 24; glow({x, y}, r * 1.5, k.first, 0.30);
    for (int j = 0; j < n; j++) { F t = j * 2 * pi / n, e = j % 2 == 0 ? r : r * 0.72; line(pl({{x + cos(t) * r * 0.24, y + sin(t) * r * 0.24}, {x + cos(t) * e * 0.88, y + sin(t) * e * 0.88}}), 5, k.first, 0.9); shp(circ(x + cos(t) * e, y + sin(t) * e, j % 2 == 0 ? 13 : 8), j % 2 == 0 ? p.n : k, 0); }
    shp(circ(x, y, r * 0.12), p.n, 0); }
}},
};
void drawScene(const std::string& name) { auto s = scenes.find(name); if (s == scenes.end()) throw std::runtime_error("no scene called " + name); s->second(); }
