// Full-screen scenes, for when every text is switched off. The subject is redrawn to use the whole canvas.
#include "art.h"
#include <algorithm>
#include <set>

struct Box { F x0, y0, x1, y1; F width() const { return x1 - x0; } F height() const { return y1 - y0; } };
static F unit() { return H / 1080; }
static int tone(int h, F k) { return mix(G, h, k); }
static bool in(const std::string& n, std::initializer_list<const char*> l) { return std::any_of(l.begin(), l.end(), [&](auto* s) { return n == s; }); }

/// draws on another ground: colors that would disappear into it are swapped
static void on(int h, int turn, const Fn& f) {
  int a = A, b = B, cc = C, d = D, g = G, k = K; for (int i = 0; i < turn % 3; i++) { int t = A; A = B; B = C; C = t; }
  int spare = cream; for (int q : {g, cream, coal}) if (contrast(q, h) > 1.5) { spare = q; break; }
  if (h != g) { if (contrast(A, h) < 1.3) A = spare; if (contrast(B, h) < 1.3) B = A == spare ? mix(spare, h, 0.4) : spare; if (contrast(C, h) < 1.3) C = spare; if (contrast(D, h) < 1.3) D = spare; }
  G = h; K = contrast(h, coal) > contrast(h, cream) ? coal : cream; f(); A = a; B = b; C = cc; D = d; G = g; K = k;
}
/// the real outline of a figure, measured once
static const Box& outline(const std::string& n) {
  static std::map<std::string, Box> all; if (auto i = all.find(n); i != all.end()) return i->second;
  const int N = 320; const F k = 0.2; cairo_surface_t* s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, N, N); cairo_t* keep = c; c = cairo_create(s);
  cairo_translate(c, 160, 160); cairo_scale(c, k, k); RNG q(7); figures().at(n).draw(q); cairo_destroy(c); c = keep; cairo_surface_flush(s);
  int x0 = N, x1 = 0, y0 = N, y1 = 0; const unsigned char* px = cairo_image_surface_get_data(s); int st = cairo_image_surface_get_stride(s);
  for (int y = 0; y < N; y++) for (int x = 0; x < N; x++) if ((reinterpret_cast<const uint32_t*>(px + y * st)[x] >> 24) > 20) { x0 = std::min(x0, x); x1 = std::max(x1, x + 1); y0 = std::min(y0, y); y1 = std::max(y1, y + 1); }
  cairo_surface_destroy(s);
  return all[n] = x1 > x0 ? Box{(x0 - 160) / k, (y0 - 160) / k, (x1 - 160) / k, (y1 - 160) / k} : Box{-500, -500, 500, 500};
}
struct How { bool stand = false; F turn = 0; bool flip = false; };
static void put(const std::string& n, F x, F y, F h, How o, RNG& g) {
  const Box& b = outline(n); F s = h / std::max(b.width() * 0.8, b.height()); RNG q = g;
  at(x, y, s, o.turn, o.flip, [&] { at(-(b.x0 + b.x1) / 2, o.stand ? -b.y1 : -(b.y0 + b.y1) / 2, [&] { figures().at(n).draw(q); }); }); g.i(9);
}
/// spots that never touch, the large ones first, spread over the whole canvas
static std::vector<XYR> spots(const std::vector<F>& sizes, F gap, F bleed, RNG& g) {
  std::vector<XYR> out;
  for (F z : sizes) { F r = z * H / 2; for (int t = 0; t < 60; t++) { F x = g.f(-bleed * r, W + bleed * r), e = r * (1 - bleed), y = g.f(e, std::max(e + 1, H - e)); if (std::none_of(out.begin(), out.end(), [&](XYR& q) { return std::hypot(q.x - x, q.y - y) < (q.r + r) * gap; })) { out.push_back({x, y, r}); break; } } }
  return out;
}
static std::vector<F> many(std::vector<F> v, F z, int n) { v.insert(v.end(), n, z); return v; }

static void backdrop(RNG& g) {
  F k = dark ? 0.13 : 0.17; const int h[4] = {A, B, C, D};
  switch (g.i(4)) {
    case 0: fill(circ(W * 0.24, H * 0.5, H * 0.86), tone(h[g.i(4)], k)); fill(circ(W * 0.86, H * 0.95, H * 0.62), tone(h[g.i(4)], k)); break;
    case 1: { int n = std::max(2, int(std::round(W / H * 1.5))); F w = W / n; for (int i = 0; i < n; i += 2) fill(box(i * w, 0, w, H), tone(h[i / 2 % 4], k)); break; }
    case 2: fill(poly({{0, H}, {0, H * 0.35}, {W, 0}, {W, H}}), tone(h[g.i(4)], k)); fill(poly({{W * 0.4, H}, {W, H * 0.42}, {W, H}}), tone(h[g.i(4)], k * 1.8)); break;
    default: for (int i = 0; i <= int(W / H) + 1; i++) fill(pie(i * H, i % 2 == 0 ? H : 0, H / 2, i % 2 == 0 ? 180 : 0, i % 2 == 0 ? 360 : 180), tone(h[i % 4], k));
  }
}
static void waves(F y, F r, int h, F off) { fill(box(-1, y, W + 2, H - y + 2), h); for (F x = -r + off * r; x < W + r; x += 2 * r) fill(pie(x, y + 1, r * 0.92, 180, 360), h); }
static void peak(F x, F top, F base, F w, int h, bool snow) {
  fill(poly({{x - w, base}, {x, top}, {x + w * 0.9, base}}), h); fill(poly({{x, top}, {x + w * 0.9, base}, {x, base}}), mix(h, coal, 0.2)); if (!snow) return;
  F k = 0.26, y = top + (base - top) * k, z = y - (y - top) * 0.28; fill(poly({{x, top}, {x + w * 0.9 * k, y}, {x + w * 0.42 * k, z}, {x, y}, {x - w * 0.45 * k, z}, {x - w * k, y}}), D);
}

using Scene = void (*)(const std::string& n, RNG& g);

static void scatter(const std::string& n, RNG& g) {
  backdrop(g); F a = g.i(2) * 0.06, area = W / H / 2.37; std::vector<F> z = {0.66 + a, 0.5, 0.46}; for (int i = 0; i < int(4 * area + 1); i++) z.push_back(i % 2 == 0 ? 0.36 : 0.3); z = many(z, 0.2, int(9 * area + 2));
  bool still = in(n, {"balloon", "umbrella", "gift", "coffee", "bulb", "candle", "owl"}), text = in(n, {"pi", "clock", "letterS"}); int i = 0;
  for (XYR& s : spots(z, 1.02, 0.1, g)) { F t = still ? 0 : g.f(-14, 14); bool flip = !text && g.i(3) == 0; on(G, i++, [&] { put(n, s.x, s.y, s.r * 1.75, {.turn = t, .flip = flip}, g); }); }
}
static void panels(const std::string& n, RNG& g) {
  int m = std::max(2, int(std::round(W / H * 1.25))), o = g.i(2); F w = W / m; const int cs[6] = {A, G, B, D, C, G};
  for (int i = 0; i < m; i++) {
    int h = cs[(i + o) % 6]; F x = i * w; bool big = (i + o) % 2 == 0; fill(box(x, 0, w + 1, H), h);
    inside(box(x, 0, w + 1, H), [&] { on(h, i, [&] { F px = x + w / 2, py = H / 2; if (big) { px += w * 0.3 * (g.i(2) == 0 ? 1 : -1); py += H * g.f(-0.12, 0.12); } put(n, px, py, std::max(w, H) * (big ? 1.5 : 0.62), {}, g); }); });
  }
}
static void tiles(const std::string& n, RNG& g) { int rows = W / H < 1.4 ? 3 : 2; F s = H / rows; int m = int(std::ceil(W / s)); at((W - m * s) / 2, 0, [&] { motif(n, 0.82).draw(m, rows, s, g); }); }
static void ground(const std::string& n, RNG& g) {
  F y = H * 0.87; int floor = n == "snail" ? D : B; if (!in(n, {"ladder", "candle", "star", "snail"})) fill(circ(W * (g.i(2) == 0 ? 0.2 : 0.8), H * 0.3, H * 0.17), C);
  for (int i = 0; i < 3; i++) fill(pie(W * of({0.12, 0.5, 0.9}, i), y + 1, H * of({0.52, 0.66, 0.44}, i), 180, 360), tone(of({B, A, D}, i), dark ? 0.2 : 0.24)); fill(box(0, y, W, H - y + 1), floor); fill(box(0, H * 0.945, W, H * 0.06), mix(floor, coal, 0.2));
  F x = -H * 0.06; int i = g.i(8); const Box& b = outline(n); F wide = b.width() / std::max(b.width() * 0.8, b.height());
  while (x < W) { F h = of({0.44, 0.7, 0.32, 0.56, 0.38, 0.76, 0.3, 0.5}, i % 8) * H, w = h * wide; on(G, i % 2 == 0 ? 0 : 2, [&] { put(n, x + w / 2, y + 1, h, {.stand = true, .flip = i % 3 == 0}, g); }); x += w + H * 0.07; i++; }
}
static void sea(const std::string& n, RNG& g) {
  F sx = W * (g.i(2) == 0 ? 0.26 : 0.72); fill(circ(sx, H * 0.42, H * 0.3), C); fill(circ(sx, H * 0.42, H * 0.2), mix(C, D, 0.6)); const int hs[4] = {tone(B, 0.34), tone(B, 0.66), B, mix(B, coal, 0.28)}; const F ys[4] = {0.5, 0.62, 0.76, 0.9};
  for (int r = 0; r < 4; r++) {
    if (r > 0) {
      int k = std::max(1, int(W / H * of({1.5, 1.0, 0.7}, r - 1))); F z = of({0.2, 0.34, 0.56}, r - 1) * H;
      for (int i = 0; i < k; i++) {
        F x = W * (i + 0.5 + g.f(-0.22, 0.22)) / k; bool flip = g.i(2) == 0;
        if (n == "boat") { int sail = of({cream, C, D}, (i + r) % 3), jib = of({C, D, cream}, (i + r) % 3); at(x, ys[r] * H - z * 0.06, z / 1000, 0, flip, [&] { fill(poly({{22, -860}, {22, -190}, {400, -190}}), sail); fill(pie(-22, -190, 480, 180, 270), jib); line({{0, -900}, {0, -100}}, 26, K); fill(poly({{-470, -140}, {470, -140}, {300, 130}, {-300, 130}}), A); }); }
        else { int q = C; C = 0xF4C95D; put(n, x, ys[r] * H + z * 0.29, z, {.stand = true, .flip = flip}, g); C = q; }
      }
    }
    waves(ys[r] * H, H * of({0.035, 0.05, 0.07, 0.09}, r), hs[r], r % 2);
  }
}
static void hanging(const std::string& n, RNG& g) {
  bool lamps = n == "lamps"; fill(box(0, H * 0.84, W, H * 0.17), tone(D, dark ? 0.2 : 0.45)); int m = std::max(2, int(W / H * (lamps ? 2.2 : 1.35))), o = g.i(6);
  for (int i = 0; i < m; i++) { F k = of({0.62, 0.42, 0.78, 0.5, 0.7, 0.38}, (i + o) % 6) * unit() * (lamps ? 1 : 0.95 * 1.3), y = lamps ? H * of({0.46, 0.24, 0.36, 0.56}, (i + o) % 4) : H * of({0.52, 0.4, 0.56}, (i + o) % 3); on(G, i, [&] { RNG q = g; at((i + 0.5) * W / m, y, k, [&] { figures().at(n).draw(q); }); }); }
}
static void lanterns(const std::string&, RNG& g) {
  fill(circ(W * (g.i(2) == 0 ? 0.2 : 0.8), H * 0.62, H * 0.4), tone(D, 0.3)); int m = std::max(4, int(W / H * 3.6)), o = g.i(5);
  for (int i = 0; i < m; i++) {
    int j = (i * 2 + o) % 5, h = of({A, B, C}, i % 3); F x = (i + 0.5) * W / m, r = W / m * of({0.44, 0.34, 0.5, 0.3, 0.4}, j), y = H * of({0.3, 0.56, 0.72, 0.2, 0.46}, j);
    line({{x, -10}, {x, y - r}}, 7 * unit(), K); fill(circ(x, y, r), h); inside(circ(x, y, r), [&] { for (int k = -2; k <= 2; k++) fill(box(x - r, y + k * r * 0.36 - r * 0.03, 2 * r, r * 0.06), mix(h, coal, 0.22)); });
    fill(box(x - r * 0.34, y - r * 1.08, r * 0.68, r * 0.16), K); fill(box(x - r * 0.34, y + r * 0.92, r * 0.68, r * 0.16), K); line({{x, y + r}, {x, y + r * 1.45}}, 7 * unit(), K);
  }
}
static void field(const std::string& n, RNG& g) {
  F area = W / H / 2.37; const int cs[4] = {A, B, C, D}; int i = 0;
  for (XYR& s : spots(many(many({0.8, 0.62, 0.5}, 0.36, int(5 * area + 2)), 0.22, int(12 * area + 4)), 0.98, 0.5, g)) {
    int h = cs[i % 4], h2 = cs[(i + 1 + i / 4) % 4]; i++;
    if (n == "birds") { F q = s.r * 0.9; at(s.x, s.y, 1, g.f(-12, 12), [&] { fill(pie(0, 0, q, 180, 270), h); fill(pie(0, 0, q, 0, 90), h); fill(pie(0, 0, q * 0.4, 270, 360), K); }); }
    else if (n == "fireworks") burst(s.x, s.y, s.r * 0.95, s.r > H * 0.2 ? 24 : 14, h, h2 == h ? K : h2);
    else leaf(s.x, s.y, s.r * 0.92, g.f(0, 360), h);
  }
}
static void mountains(const std::string&, RNG& g) {
  F sx = W * (g.i(2) == 0 ? 0.3 : 0.68); fill(circ(sx, H * 0.34, H * 0.24), C);
  for (int r = 0; r < 3; r++) { int h = of({tone(B, 0.4), B, A}, r); F w = H * of({0.42, 0.5, 0.62}, r); int m = int(W / w / 1.15) + 2; for (int i = 0; i < m; i++) peak((i + (r % 2 == 0 ? 0 : 0.5)) * W / (m - 1), H * (of({0.36, 0.42, 0.52}, r) + g.i(4) * 0.06), H + 2, w, h, r > 0); }
}
static void skyline(const std::string&, RNG& g) {
  fill(circ(W * (g.i(2) == 0 ? 0.24 : 0.76), H * 0.27, H * 0.19), C);
  for (int r = 0; r < 2; r++) {
    int m = int(std::ceil(W / (H * (r == 0 ? 0.13 : 0.19)))), lit = g.i(m), floor = g.i(5);
    for (int i = 0; i < m; i++) {
      F h = H * (r == 0 ? 0.5 + g.i(5) * 0.07 : 0.22 + g.i(6) * 0.085), x = i * W / m, w = W / m + 0.8, y = H - h; int k = r == 0 ? tone(B, 0.3) : of({A, B, D}, (i + i / 3) % 3); fill(box(x, y, w, h + 1), k);
      switch (g.i(5)) { case 0: fill(pie(x + w / 2, y + 1, w / 2, 180, 360), k); break; case 1: fill(poly({{x, y + 1}, {x + w, y + 1}, {x + w, y - w * 0.6}}), k); break; default: break; }
      if (r == 1) for (int j = 0; j < int((h - H * 0.05) / (H * 0.085)); j++) for (int q = 0; q < 2; q++) fill(box(x + w * (0.2 + q * 0.35), y + H * 0.04 + j * H * 0.085, w * 0.24, H * 0.045), i == lit && j == std::min(floor, 1) ? 0xF6C445 : mix(k, coal, 0.32));
    }
  }
}
static void stairs(const std::string&, RNG& g) {
  int m = std::max(4, int(W / H * 3.4)); F w = W / m, r = H * 0.085; bool up = g.i(2) == 0; int b = 1 + g.i(m - 2);
  for (int i = 0; i < m; i++) { int j = up ? i : m - 1 - i, h = of({A, D, B, C}, i % 4); F y = H * (0.9 - j * 0.72 / (m - 1)); fill(box(i * w, y, w + 0.8, H - y + 1), h); fill(box(i * w, y + (H - y) * 0.5, w + 0.8, H), mix(h, coal, 0.2)); if (i == b) fill(circ((i + 0.5) * w, y - r, r), K); }
}
static void bars(const std::string&, RNG& g) {
  int m = std::max(7, int(W / H * 6)), top = 2 + g.i(m - 4); F s = W / m, w = s * 0.84, z = g.f(0, 6);
  for (int i = 0; i < m; i++) { F h = H * (i == top ? 0.7 : 0.4 + 0.22 * sin(i * 0.62 + z)), x = (i + 0.08) * s; int k = of({A, B, C, D}, i % 4); fill(box(x, H - h, w, h + 1), k); fill(circ(x + w / 2, H - h, w / 2), k); if (i == top) fill(circ(x + w / 2, H - h - w * 1.05, w / 2), K); }
}
static void dominoes(const std::string&, RNG& g) {
  F y = H * 0.86, h = H * 0.6, w = h * 0.2, s = h * 0.42; int m = int(W / s) + 1, f = m / 2 + g.i(std::max(1, m / 4)); fill(circ(W * 0.82, H * 0.3, H * 0.16), tone(C, 0.5)); fill(box(0, y, W, H - y + 1), D); fill(box(0, y, W, H * 0.022), K);
  for (int i = 0; i < m; i++) { F t = i >= f ? 0 : i == f - 1 ? 13 : i == f - 2 ? 24 : i == f - 3 ? 32 : 37; at(i * s + w * 0.5 + s * 0.3, y, 1, t, [&] { fill(box(-w, -h, w, h), of({A, B, C}, i % 3)); }); }
}
static void arches(const std::string&, RNG& g) {
  F r = H * 0.62; int m = int(std::ceil(W / (2 * r))); F x0 = (W - m * 2 * r) / 2 + r; const int cs[3][5] = {{A, D, B, C, G}, {B, C, A, D, G}, {D, A, C, B, G}};
  for (int j = 0; j < m; j++) { bool up = (j + g.i(1)) % 2 == 0; at(x0 + j * 2 * r, up ? 0 : H, 1, up ? 0 : 180, [&] { for (int i = 0; i < 5; i++) { F q = r * (1 - i * 0.19), y = r + H * 0.02; fill(box(-q, y - 1, 2 * q, H), cs[j % 3][i]); fill(pie(0, y, q, 180, 360), cs[j % 3][i]); } }); }
}
static void hill(const std::string&, RNG& g) {
  F r = H * 0.74, q = H * 0.12; bool up = g.i(2) == 0; F x = W * (up ? 0.34 : 0.66), a = (up ? 230 : 310) * PI / 180; fill(circ(W - x * 0.72, H * 0.26, H * 0.13), tone(C, 0.55)); fill(pie(up ? W * 0.86 : W * 0.14, H + 1, H * 0.6, 180, 360), D); fill(pie(up ? W * 1.02 : -W * 0.02, H + 1, H * 0.44, 180, 360), C);
  fill(pie(x, H + 1, r, 180, 270), A); fill(pie(x, H + 1, r, 270, 360), B); fill(circ(x + (r + q) * cos(a), H + (r + q) * sin(a), q), C); line({{x, H - r + 2}, {x, H - r - H * 0.17}}, 11 * unit(), K); fill(poly({{x, H - r - H * 0.17}, {x, H - r - H * 0.07}, {x + H * 0.13, H - r - H * 0.12}}), D);
}
static void sunrise(const std::string&, RNG&) {
  F y = H * 0.6; for (int i = 0; i < 4; i++) fill(pie(W / 2, y, H * of({1.05, 0.78, 0.52, 0.3}, i), 180, 360), of({tone(A, 0.16), tone(A, 0.34), A, C}, i)); fill(box(0, y, W, H - y + 1), tone(B, 0.4));
  for (int i = 0; i < 6; i++) { F w = W * of({0.5, 0.74, 0.42, 0.62, 0.3, 0.48}, i); fill(box(W / 2 - w / 2 + W * of({0., 0.05, -0.07, 0.03, -0.02, 0.06}, i), y + H * (0.025 + i * 0.064), w, H * (0.045 - i * 0.004)), i % 2 == 0 ? B : D); }
}
static void fan(const std::string&, RNG& g) {
  const int m = 16; F l = std::hypot(W, H) * 1.05, x = W * of({0.5, 0.3, 0.7}, g.i(3)); for (int i = 0; i < m; i++) fill(pie(x, H, l, 180 + i * 180.0 / m, 180.2 + (i + 1) * 180.0 / m), of({A, D, B, C}, i % 4)); fill(pie(x, H + 1, H * 0.42, 180, 360), G); fill(pie(x, H + 1, H * 0.3, 180, 360), K);
}
static void pyramid(const std::string&, RNG&) {
  fill(circ(W * 0.72, H * 0.3, H * 0.17), C); F y = H * 0.88; const int m = 7;
  for (XYH p : {XYH{0.88, 0.42, 1}, XYH{0.12, 0.5, 1}, XYH{0.46, 0.74, 0}}) for (int i = 0; i < m; i++) {
    F h = p.y * H, x = W * p.x, a = F(i) / m, b = F(i + 1) / m, t = y - h, w = h * 0.86, e = i == m - 1 ? 0 : 0.7; int k = (i + p.h) % 2 == 0 ? A : D;
    fill(poly({{x - w * a, t + h * a}, {x + w * a, t + h * a}, {x + w * b, t + h * b + e}, {x - w * b, t + h * b + e}}), k); fill(poly({{x, t + h * a}, {x + w * a, t + h * a}, {x + w * b, t + h * b + e}, {x, t + h * b + e}}), mix(k, coal, 0.2)); }
  fill(box(0, y, W, H - y + 1), B);
}
static void bigsun(const std::string&, RNG& g) {
  F x = W * of({0.5, 0.32, 0.68}, g.i(3)); const int m = 28;
  for (int i = 0; i < m; i++) {
    for (int q = 1; q <= std::max(1, int(W / H)); q++) at(x, H / 2, 1, i * 360.0 / m, [&] { F e = -H * (1.4 + (q - 1) * 0.75); if (i % 2 == 0) fill(poly({{-H * 0.07, e - H * 0.42}, {H * 0.07, e - H * 0.42}, {0, e - H * 0.08}}), of({A, B}, q % 2)); else { fill(circ(0, e - H * 0.36, H * 0.03), K); fill(box(-H * 0.012, e - H, H * 0.024, H * 0.5), C); } });
    at(x, H / 2, 1, i * 360.0 / m, [&] {
      if (i % 2 == 0) { fill(poly({{-H * 0.045, -H * 0.41}, {H * 0.045, -H * 0.41}, {0, -H * 0.66}}), B); fill(circ(0, -H * 0.8, H * 0.022), K); fill(box(-H * 0.012, -H * 1.4, H * 0.024, H * 0.5), C); }
      else { fill(box(-H * 0.01, -H * 0.56, H * 0.02, H * 0.13), K); fill(poly({{-H * 0.05, -H * 1.02}, {H * 0.05, -H * 1.02}, {0, -H * 0.7}}), A); fill(box(-H * 0.012, -H * 1.7, H * 0.024, H * 0.6), B); } });
  }
  fill(circ(x, H / 2, H * 0.36), A); fill(pie(x, H / 2, H * 0.36, 90, 270), C);
}
static void equinox(const std::string&, RNG& g) {
  int day = C, night = 0x1B2A63, n = 0; F far = std::max(W * 0.36, H * 0.8); fill(box(0, 0, W / 2 + 0.5, H), day); fill(box(W / 2, 0, W / 2, H), night);
  for (int i = 0; i < 4; i++) { F r = far * of({1.0, 0.76, 0.54, 0.34}, i) * 0.95; fill(pie(W / 2, H / 2, r, 90, 270), i == 3 ? A : mix(day, A, 0.16 + i * 0.2)); fill(pie(W / 2, H / 2, r, 270, 450), i == 3 ? cream : mix(night, 0x8FA6F0, 0.1 + i * 0.14)); }
  for (XYR& s : spots(many({}, 0.2, 40), 1, 0.1, g)) { int i = n++; if (s.x > W / 2 && std::hypot(s.x - W / 2, s.y - H / 2) > far * 0.98) star(s.x, s.y, H * of({0.04, 0.022, 0.03}, i % 3), cream); }
}
static void moon(const std::string&, RNG& g) {
  F r = std::max(W * 0.62, H * 0.9), y = H * 0.56 + r, x = W / 2; int m = mix(D, G, 0.1), d = mix(m, coal, 0.16), n = 0; for (XYR& s : spots(many({}, 0.2, 40), 1, 0.1, g)) { int i = n++; if (s.y < H * 0.5) star(s.x, s.y, H * of({0.04, 0.02, 0.03}, i % 3), K); }
  F ex = W * (g.i(2) == 0 ? 0.2 : 0.8); fill(circ(ex, H * 0.27, H * 0.16), B); inside(circ(ex, H * 0.27, H * 0.16), [&] { fill(circ(ex - H * 0.1, H * 0.2, H * 0.11), A); fill(circ(ex + H * 0.1, H * 0.36, H * 0.1), A); });
  fill(circ(x, y, r), m); inside(circ(x, y, r), [&] { for (XYR& s : spots(many({0.3, 0.24, 0.2, 0.2, 0.16}, 0.1, 14), 1.15, 0.1, g)) if (s.y > H * 0.62) fill(oval(s.x, s.y, s.r, s.r * 0.6), d); });
  line({{x, H * 0.58}, {x, H * 0.2}}, 12 * unit(), K); fill(box(x, H * 0.2, H * 0.24, H * 0.15), C);
}
static void odd(const std::string&, RNG& g) {
  int m = W / H < 1.4 ? 6 : 5; F s = H / m; int k = int(std::round(W / s)); F w = W / k; int oi = 1 + g.i(k - 2), oj = 1 + g.i(m - 2);
  for (int j = 0; j < m; j++) for (int i = 0; i < k; i++) { F x = (i + 0.5) * w, y = (j + 0.5) * s; if (i == oi && j == oj) at(x, y, 1, 12, [&] { fill(box(-s * 0.38, -s * 0.38, s * 0.76, s * 0.76), B); }); else fill(circ(x, y, s * 0.4), A); }
}
static void shapes(const std::string&, RNG& g) {
  int i = g.i(3), j = 0; const int cs[4] = {A, B, C, D};
  for (F x = 0; x < W; x += H, i++, j++) { int h = cs[j % 4]; fill(box(x, 0, H + 1, H), tone(cs[(j + 2) % 4], 0.3)); switch (i % 3) { case 0: fill(circ(x + H / 2, H / 2, H / 2), h); break; case 1: fill(box(x, 0, H + 1, H), h); fill(box(x + H * 0.28, H * 0.28, H * 0.44, H * 0.44), G); break; default: fill(poly({{x, H}, {x + H / 2, 0}, {x + H, H}}), h); } }
}
static void eclipse(const std::string&, RNG&) {
  F r = H * 0.46, d = r * 1.22; int m = int(W / d) + 2; F x0 = (W - (m - 1) * d) / 2; for (int i = 0; i < m; i++) fill(circ(x0 + i * d, H / 2, r), of({A, B, D}, i % 3));
  for (int i = 0; i < m - 1; i++) inside(circ(x0 + i * d, H / 2, r), [&] { fill(circ(x0 + (i + 1) * d, H / 2, r), i % 2 == 0 ? C : K); });
}
static void half(const std::string&, RNG&) {
  F r = H / 2, u = 3 * unit(); fill(box(W / 2, 0, W / 2, H), tone(B, 0.25)); fill(pie(W / 2 - u, H * 0.34, r, 90, 270), A); fill(pie(W / 2 + u, H * 0.66, r, 270, 450), B); fill(pie(0, H * 0.66, r * 0.8, 270, 450), C); fill(pie(W, H * 0.34, r * 0.8, 90, 270), D);
}
static void longnight(const std::string&, RNG& g) {
  F x = W * (g.i(2) == 0 ? 0.3 : 0.7); int n = 0; fill(circ(x, H * 0.5, H * 0.72), tone(B, 0.14)); crescent(x, H * 0.5, H * 0.4, 0xF4C95D);
  for (XYR& s : spots(many({}, 0.24, 34), 1, 0.1, g)) { int i = n++; if (std::hypot(s.x - x, s.y - H / 2) > H * 0.52) star(s.x, s.y, H * of({0.03, 0.055, 0.02, 0.08}, i % 4), of({D, D, C, D}, i % 4)); }
}
static void less(const std::string&, RNG& g) {
  bool left = g.i(2) == 0; F side = std::max(H * 0.9, W * 0.4), x0 = left ? side : 0, w = W - side, s = H / 14; int m = int(w / s), body = dark ? 0x2A2C30 : 0xE9E5DB, ink = dark ? 0x0E0F11 : 0x23252A; F pad = (w - m * s) / 2; fill(box(0, 0, W, H), body);
  for (int j = 1; j < 13; j++) for (int i = 1; i < std::max(2, m - 1); i++) fill(circ(x0 + pad + (i + 0.5) * s, (j + 0.5) * s, s * 0.27), ink);
  F x = left ? side / 2 : W - side / 2; fill(circ(x, H * 0.44, H * 0.3), dark ? 0xD9D5CB : ink); at(x, H * 0.44, 1, g.i(9) * 30 - 120, [&] { fill(box(-H * 0.009, -H * 0.28, H * 0.018, H * 0.13), dark ? ink : cream); });
  for (int i = 0; i < 4; i++) fill(circ(x + (i - 1.5) * H * 0.13, H * 0.86, H * 0.034), i == 2 ? 0xEE6A2C : mix(body, dark ? cream : coal, 0.35));
}
static void spiral(const std::string& n, RNG& g) { F k = std::max(W / 966, H / 598); bool flip = g.i(2) == 0; at(W / 2, H / 2, k * 1.002, 0, flip, [&] { figures().at(n).draw(g); }); }

/// which kinds of scene suit which subject; anything not named can be tiles or scattered
void full(const std::string& n, RNG& g) {
  static const std::map<std::string, Scene> redrawn = {{"mountains", mountains}, {"skyline", skyline}, {"stairs", stairs}, {"bars", bars}, {"dominoes", dominoes}, {"arches", arches}, {"hill", hill}, {"sunrise", sunrise}, {"fan", fan}, {"pyramid", pyramid}, {"fireworks", field}, {"leaves", field}, {"birds", field}, {"lantern", lanterns},
    {"bigsun", bigsun}, {"equinox", equinox}, {"moon", moon}, {"odd", odd}, {"shapes", shapes}, {"eclipse", eclipse}, {"half", half}, {"longnight", longnight}, {"less", less}, {"spiral", spiral}};
  static const std::map<std::string, std::vector<Scene>> suited = {{"boat", {sea}}, {"whale", {scatter}}, {"lighthouse", {sea}}, {"fish", {scatter, tiles}}, {"octopus", {scatter}}, {"plane", {scatter}}, {"kite", {scatter}}, {"balloon", {scatter}}, {"rocket", {scatter}}, {"bee", {scatter}}, {"planet", {scatter}}, {"umbrella", {scatter, tiles}}, {"snowflake", {scatter}}, {"heart", {scatter, tiles}},
    {"flower", {ground}}, {"tree", {ground}}, {"giraffe", {ground}}, {"penguin", {ground}}, {"cat", {ground, panels}}, {"pumpkin", {ground}}, {"snail", {ground}}, {"bicycle", {ground}}, {"volcano", {ground}}, {"tower", {ground}}, {"ladder", {ground}}, {"star", {ground}}, {"candle", {ground}}, {"gift", {ground, tiles}},
    {"lamps", {hanging}}, {"mobile", {hanging}}, {"record", {panels, tiles}}, {"clock", {tiles}}, {"owl", {tiles}}, {"letterS", {tiles}}, {"window", {tiles}}};
  if (auto i = redrawn.find(n); i != redrawn.end()) return i->second(n, g);
  auto s = suited.find(n); g.pick(s != suited.end() ? s->second : std::vector<Scene>{tiles, scatter})(n, g);
}
