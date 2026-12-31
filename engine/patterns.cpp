// Repeating patterns. Each keeps one small exception, so the eye has somewhere to land.
#include "art.h"
#include <algorithm>

static void cells(int n, int m, F s, const std::function<void(int, int, F, F)>& f) { for (int j = 0; j < m; j++) for (int i = 0; i < n; i++) f(i, j, i * s, j * s); }
static void quarter(F x, F y, F s, int k, int h) { switch (k % 4) { case 0: fill(pie(x, y, s, 0, 90), h); break; case 1: fill(pie(x + s, y, s, 90, 180), h); break; case 2: fill(pie(x + s, y + s, s, 180, 270), h); break; default: fill(pie(x, y + s, s, 270, 360), h); } }

/// a figure repeated in a checkerboard, with one that turns the other way
Pattern motif(const std::string& name, F scale, std::vector<F> sizes) {
  return {name, sizes, [=](int n, int m, F s, RNG& g) {
    int oi = g.i(n), oj = g.i(m); const int sets[3][3] = {{A, B, C}, {B, C, A}, {C, A, B}};
    cells(n, m, s, [&](int i, int j, F x, F y) {
      int a = A, b = B, cc = C, d = D, gg = G, k = K; auto& t = sets[(i + 2 * j) % 3]; A = t[0]; B = t[1]; C = t[2];
      if ((i + j) % 2 == 0) { int q = A; fill(box(x, y, s, s), q); A = gg; G = q; K = contrast(q, coal) > contrast(q, cream) ? coal : cream; }   // solid cells take the ground color for the figure
      RNG q(7); at(x + s / 2, y + s / 2, s / 1000 * scale, i == oi && j == oj ? 180 : 0, [&] { figures().at(name).draw(q); }); A = a; B = b; C = cc; D = d; G = gg; K = k; }); }};
}

const std::map<std::string, Pattern>& patterns() {
  static const std::map<std::string, Pattern> all = {
  {"tiles", {"tiles", {180, 216, 135}, [](int n, int m, F s, RNG& g) {
    const int cs[4] = {A, B, C, D}, dx = 1 + g.i(3);
    cells(n, m, s, [&](int i, int j, F x, F y) {
      int h = cs[(i * dx + j * 2 + j / 2) % 4];
      switch (g.i(6)) {
        case 0: case 1: quarter(x, y, s, g.i(4), h); break;
        case 2: fill(box(x, y, s, s), h); fill(circ(x + s / 2, y + s / 2, s * 0.32), G); break;
        case 3: fill(pie(x + s / 2, y + s / 2, s / 2, 180, 360), h); fill(pie(x + s / 2, y + s, s / 2, 180, 360), h); break;
        case 4: fill(poly({{x, y}, {x + s, y + s}, {x, y + s}}), h); break;
        default: fill(circ(x + s / 2, y + s / 2, s / 2), h); } }); }}},
  {"quarters", {"rainbow", {270, 216, 180}, [](int n, int m, F s, RNG& g) {   // nested quarter rings that turn at random
    cells(n, m, s, [&](int i, int j, F x, F y) {
      int k = g.i(4); P o = of({P{x, y}, P{x + s, y}, P{x + s, y + s}, P{x, y + s}}, k);
      inside(box(x, y, s, s), [&] { for (int q = 0; q < 4; q++) fill(circ(o.x, o.y, s * (1 - q * 0.25)), (i + j) % 2 == 0 ? of({A, D, B, G}, q) : of({C, G, A, D}, q)); }); }); }}},
  {"waves", {"waves", {180, 216}, [](int n, int m, F s, RNG& g) {
    int odd = g.i(m);
    for (int j = -1; j <= m; j++) { F y = j * s + s / 2; Path q = Path().move(0, y); for (int i = 0; i < n; i++) if (i % 2 == 1) q.back(i * s + s / 2, y, s / 2, 180, 0); else q.arc(i * s + s / 2, y, s / 2, 180, 360); stroke(q, s * 0.34, j == odd ? C : of({A, B, D}, (j + 3) % 3)); } }}},
  {"dots", {"dots", {135, 120, 108}, [](int n, int m, F s, RNG& g) {
    int ox = g.i(std::max(1, n - 2)) + 1, oy = g.i(m - 2) + 1; F cx = g.i(n), cy = g.i(m);
    cells(n, m, s, [&](int i, int j, F x, F y) { F r = s * (0.12 + 0.32 * std::abs(cos(std::hypot(i - cx, j - cy) * 0.42))); if (i == ox && j == oy) fill(box(x + s * 0.08, y + s * 0.08, s * 0.84, s * 0.84), C); else fill(circ(x + s / 2, y + s / 2, r), (i + j) % 5 == 0 ? B : A); }); }}},
  {"capsules", {"capsules", {216, 180, 270}, [](int n, int m, F s, RNG& g) {
    inside(box(0, 0, n * s, m * s), [&] { F w = s * 0.42; at(n * s / 2, m * s / 2, 1, -45, [&] {
      for (int k = -14; k <= 14; k++) { F x = -s * 9 + g.i(5) * s * 0.3; int q = g.i(4); while (x < s * 9) { F l = s * (0.9 + g.i(4) * 0.5), y = k * w * 1.32; line({{x, y}, {x + l, y}}, w, of({A, B, D, C}, q % 4), true); x += l + w * 1.42; q += 1 + g.i(2); } } }); }); }}},
  {"domes", {"ring", {216, 180, 270}, [](int n, int m, F s, RNG& g) {
    int oi = g.i(n), oj = g.i(m);
    cells(n, m, s, [&](int i, int j, F x, F y) {
      bool up = i % 2 == 0, e = i == oi && j == oj; F cx = x + s / 2, cy = up ? y + s * 0.75 : y + s * 0.25, a = up ? 180 : 0;   // a half ring in one piece, so no line shows along its flat side
      if (e) fill(pie(cx, cy, s / 4, a, a + 180), D); fill(Path().arc(cx, cy, s / 2, a, a + 180).back(cx, cy, s / 4, a + 180, a).close(), e ? C : of({A, B, D}, (i + j) % 3)); }); }}},
  {"phases", {"phases", {216, 180}, [](int n, int m, F s, RNG& g) {
    int oi = g.i(n), oj = g.i(m), st = g.i(4);
    cells(n, m, s, [&](int i, int j, F x, F y) {
      F r = s * 0.38, cx = x + s / 2, cy = y + s / 2; int k = (i + j + st) % 5, h = i == oi && j == oj ? C : A; fill(circ(cx, cy, r), k == 4 ? D : k == 3 ? B : h);
      inside(circ(cx, cy, r), [&] { if (k == 1) fill(circ(cx - r * 0.75, cy, r * 1.05), B); else if (k == 2) fill(box(cx - r, cy - r, r, 2 * r), B); else if (k == 3) fill(circ(cx + r * 0.75, cy, r * 1.05), h); }); }); }}},
  {"peaks", {"mountains", {180, 216, 135}, [](int n, int m, F s, RNG& g) {
    int oi = g.i(n), oj = g.i(m);
    cells(n, m, s, [&](int i, int j, F x, F y) { if (i == oi && j == oj) { fill(circ(x + s / 2, y + s / 2, s * 0.36), C); return; }
      int h = of({A, B, D, A, C}, (i + j * 2) % 5); fill(poly({{x, y + s}, {x + s / 2, y}, {x + s / 2, y + s}}), h); fill(poly({{x + s, y + s}, {x + s / 2, y}, {x + s / 2, y + s}}), mix(h, coal, 0.22)); }); }}},
  {"strings", {"strings", {360, 270}, [](int n, int m, F s, RNG& g) {   // straight lines that make a curve
    cells(n, m, s, [&](int i, int j, F x, F y) {
      bool k = (i + j) % 2 == 0; int h = of({A, B, D}, (i + j * 2) % 3), h2 = of({B, D, A}, (i + j * 2) % 3);
      for (int q = 0; q <= 12; q++) { F t = q / 12.0 * s; if (k) { line({{x, y + t}, {x + t, y + s}}, s * 0.02, h); line({{x + t, y}, {x + s, y + t}}, s * 0.02, h2); } else { line({{x + s, y + t}, {x + s - t, y + s}}, s * 0.02, h); line({{x + s - t, y}, {x, y + t}}, s * 0.02, h2); } }
      fill(circ(x + s / 2, y + s / 2, s * 0.13), g.i(3) == 0 ? C : h); }); }}},
  {"m-flower", motif("flower", 0.78)}, {"m-fish", motif("fish", 0.72, {270, 216})}, {"m-coffee", motif("coffee", 0.74)}, {"m-umbrella", motif("umbrella", 0.74)}, {"m-eclipse", motif("eclipse", 0.78, {270, 216})}, {"m-boat", motif("boat", 0.74)}, {"m-plane", motif("plane", 0.72)}};
  return all;
}
