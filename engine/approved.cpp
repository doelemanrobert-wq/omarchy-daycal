// The three designs that were approved first: 1 January, 20 March and 13 September 2027.
// Follows engine/approved.swift of the Mac app step by step. Big type is placed by its ink, at the spot
// where the ink sits in the Mac version, so it works for any font.
#include "art.h"
#include "palettes.h"
#include <cmath>

static const F L = 110;
static F R() { return W - 110; }
static F colW() { return (W - 220) / 6; }
static int k(int day, int night) { return dark ? night : day; }

static void fill(cairo_t* c, const Path& q, Color h) { cairo_new_path(c); q(c); ink(c, h); cairo_fill(c); }
static void clip(cairo_t* c, const Path& q) { cairo_new_path(c); q(c); cairo_clip(c); }
static void paper(cairo_t* c, const Path& q, Color a, Color b, Pt from, Pt to, Color shadow, F dx, F dy, F soft) {
  put(c, blur(layer([&](cairo_t* m) { cairo_translate(m, dx, dy); fill(m, q, shadow); }), soft));
  cairo_save(c); clip(c, q); lin(c, from, to, {{0, a}, {1, b}}); cairo_restore(c);
}
static void captions(cairo_t* c, const std::vector<std::vector<std::string>>& rows, Color h) {
  for (size_t i = 0; i < rows.size(); i++) if (i == 0 || showCount)
    for (size_t j = 0; j < rows[i].size(); j++) text(c, rows[i][j], L + colW() * i, 118 + capY() + j * 34, 27, h, -0.3);
}

static Layer swiss() {
  Color cream = col(k(0xFBF1DF, 0xEFE7D8));
  F base = 560 + E() * 0.2, sunR = 530 * grow(1.3); Pt sun{L + colW() * 4.5, H + 160 * grow(1.3)};
  Path disc = circ(sun.x, sun.y, sunR);
  Layer panes = blur(layer([&](cairo_t* c) {
    spreadLight(c); F s = -1.55;
    for (auto [x, w] : std::vector<std::pair<F, F>>{{1230, 170}, {1480, 430}, {2000, 430}, {2520, 700}, {3310, 420}})
      for (auto [a, b] : std::vector<std::pair<F, F>>{{-80, 470}, {520, 1200}})
        poly({{x + a * s, a}, {x + w + a * s, a}, {x + w + b * s, b}, {x + b * s, b}})(c);
    ink(c, col(0xFFFFFF)); cairo_fill(c);
  }), 32);
  auto shade = [&](Color h) { return layer([&](cairo_t* m) { ink(m, h); cairo_paint(m); cairo_set_operator(m, CAIRO_OPERATOR_DEST_OUT); put(m, panes); }); };
  Layer print = layer([&](cairo_t* c) {
    inkLeft(c, "1", L + 4, base, 440, cream, 0);
    inkLeft(c, "January", L + colW() + 5, base, 226, cream, -7.5);
    inkRight(c, "2027", R() - 6, base, 226, cream, -11);
    captions(c, {{"Friday"}, {"Day 1", "of 365"}, {"364", "to go"}}, cream);
    F q = H - 174 - E() * 0.2;
    if (showQuote) { text(c, "Day one.", L, q - 56, 46, cream, -1); text(c, "Nothing has gone wrong yet.", L, q, 46, cream, -1); }
    cairo_set_operator(c, CAIRO_OPERATOR_ATOP); put(c, shade(col(0x3E58C8, 0.20)));
  });
  return layer([&](cairo_t* c) {
    lin(c, {0, 0}, {W, H}, {{0, col(k(0x1D3FB8, 0x060C24))}, {1, col(k(0x3A66EE, 0x16265C))}});
    ink(c, col(k(0xFBF1DF, 0xEFE7D8), 0.13)); cairo_set_line_width(c, 1.2);
    for (int i = 0; i <= 6; i++) { F x = L + colW() * i; cairo_move_to(c, x, 0); cairo_line_to(c, x, H); }
    for (F y : {base - 318, base}) { cairo_move_to(c, 0, y); cairo_line_to(c, W, y); }
    cairo_stroke(c);
    cairo_save(c); cairo_set_operator(c, CAIRO_OPERATOR_MULTIPLY); put(c, shade(col(0x0B1450, 0.48))); cairo_restore(c);
    put(c, blur(layer([&](cairo_t* m) { cairo_translate(m, -46, 34); fill(m, disc, col(k(0x050B33, 0), dark ? 0.8 : 0.75)); }), 34));
    cairo_save(c); clip(c, disc);
    lin(c, {0, sun.y - sunR}, {0, H}, {{0, col(k(0xFF5426, 0xEC4E25))}, {1, col(k(0xFFA63F, 0xE8983C))}});
    put(c, shade(col(0xC4203A, 0.50))); cairo_restore(c);
    Layer glow = layer([&](cairo_t* m) { lin(m, {0, 0}, {W, 0}, {{0, col(0xFFD9A0, 0.06)}, {1, col(0xFFD9A0, 0.24)}}); cairo_set_operator(m, CAIRO_OPERATOR_DEST_IN); put(m, panes); });
    cairo_save(c); cairo_set_operator(c, CAIRO_OPERATOR_SOFT_LIGHT); put(c, glow); cairo_restore(c);
    put(c, print);
  });
}

static Layer balance() {
  Color tone = col(k(0x1B1A1C, 0xEFE7D8)), sh = dark ? col(0, 0.6) : col(0x6B4A2C, 0.42);
  F piv = 1735 + X() / 2, beam = 676 + E() * 0.72, r = 196, arm = 500;
  Layer dusk = blur(layer([&](cairo_t* c) {
    F s = -0.62;
    for (auto [x, w] : std::vector<std::pair<F, F>>{{1810 + X() / 2, 150}, {2040 + X() / 2, 900 + X()}})
      poly({{x + (-80 - beam) * s, -80}, {x + w + (-80 - beam) * s, -80}, {x + w + (H + 80 - beam) * s, H + 80}, {x + (H + 80 - beam) * s, H + 80}})(c);
    ink(c, col(0xA9683F, 0.40)); cairo_fill(c);
  }), 30);
  return layer([&](cairo_t* c) {
    lin(c, {0, 0}, {W, H}, {{0, col(k(0xF6EBD6, 0x0E0B08))}, {1, col(k(0xEFD9B8, 0x2A2119))}});
    for (int i = 0; i < 7; i++) {
      cairo_new_path(c); cairo_arc(c, piv, beam, 254 + i * 82, M_PI, 2 * M_PI);
      ink(c, dark ? col(0xEFE7D8, 0.24) : col(0x1B1A1C, 0.20)); cairo_set_line_width(c, 1.5); cairo_stroke(c);
    }
    auto pap = [&](const Path& q, Duo s, Pt a, Pt b) { paper(c, q, col(s.first), col(s.second), a, b, sh, -34, 40, 24); };
    pap(poly({{piv, beam + 34}, {piv + 300, H + 60}, {piv - 300, H + 60}}), dark ? Duo{0xDE3E2B, 0xB42820} : Duo{0xF0402B, 0xC92A22}, {0, beam}, {0, H});
    pap(box(piv - arm - 215, beam, (arm + 215) * 2, 34), dark ? Duo{0x6A6055, 0x4C443B} : Duo{0x2B2A2E, 0x1B1A1C}, {0, beam}, {0, beam + 34});
    Pt d{piv - arm, beam - r}, n{piv + arm, beam - r};
    pap(circ(d.x, d.y, r), dark ? Duo{0xEEB532, 0xDE8D1E} : Duo{0xFFC22E, 0xF59A1B}, {d.x + 140, d.y - 180}, {d.x - 140, d.y + 180});
    pap(circ(n.x, n.y, r), {0xFBF1DF, 0xFBF1DF}, {n.x + 140, n.y - 180}, {n.x - 140, n.y + 180});
    Path moon = circ(n.x - 74, n.y + 46, r);
    cairo_save(c); clip(c, circ(n.x, n.y, r + 1)); clip(c, moon);
    lin(c, {n.x + 100, n.y - 150}, {n.x - 140, n.y + 180}, {{0, col(k(0x2E55B8, 0x4A74E0))}, {1, col(k(0x12235F, 0x24429A))}}); cairo_restore(c);
    cairo_save(c); cairo_set_operator(c, CAIRO_OPERATOR_MULTIPLY); put(c, dusk); cairo_restore(c);
    cairo_save(c); clip(c, circ(n.x, n.y, r)); cairo_set_fill_rule(c, CAIRO_FILL_RULE_EVEN_ODD);
    cairo_new_path(c); box(0, 0, W, H)(c); moon(c); cairo_clip(c);
    ink(c, dark ? col(0xE6DDCB, 0.9) : col(0xFFF6E4, 0.85)); cairo_paint(c); cairo_restore(c);
    int i = 0; for (const char* t : {"20", "March", "2027"}) inkLeft(c, t, L + 1, 420 + E() * 0.1 + i++ * 204, 226, tone, -7);
    captions(c, {{"Saturday"}, {"Day 79", "of 365"}, {"286", "to go"}}, tone);
    if (showQuote) { text(c, "Day and night, finally", L, textBottom() - 48, 40, tone, -0.8); text(c, "agreeing on something.", L, textBottom(), 40, tone, -0.8); }
  });
}

static Layer stairs() {
  Color cream = col(0xFBF1DF), green = col(k(0x0B3328, 0x04160F)), sh = col(0x03140F, 0.55);
  F size = 212, kn = -6, t = E() * 0.6, br = 62, x4 = X() / 4, x2 = X() / 2;
  std::vector<Pt> steps{{0, 880 + t}, {600 + x4, 712 + t}, {1800 + x2, 544 + t}}, hits{{500 + x4, 880 + t}, {1729 + x2, 712 + t}, {2412 + x2, 544 + t}};
  std::vector<std::pair<std::string, F>> marks{{"13", L + 11}, {"September", 648 + x4}, {"2027", 1852 + x2}};
  return layer([&](cairo_t* c) {
    lin(c, {0, H}, {W, 0}, {{0, col(k(0x0C3A2D, 0x03110C))}, {0.55, col(k(0x14624A, 0x08251B))}, {1, col(k(0x2A9470, 0x0F382B))}});
    put(c, blur(layer([&](cairo_t* m) {
      spreadLight(m); poly({{-100, -60}, {420, -60}, {2100, 1140}, {1100, 1140}})(m); poly({{560, -60}, {760, -60}, {2620, 1140}, {2320, 1140}})(m);
      ink(m, col(0xD9FFD0, dark ? 0.07 : 0.20)); cairo_fill(m);
    }), 30));
    ink(c, col(0xFBF1DF, 0.75)); cairo_set_line_width(c, 2.5);
    auto hop = [&](Pt a, Pt b, F pk) {
      cairo_new_path(c); cairo_move_to(c, a.x, a.y - br);
      cairo_curve_to(c, a.x + (b.x - a.x) * 0.12, pk + t, a.x + (b.x - a.x) * 0.80, pk + t, b.x, b.y - br); cairo_stroke(c);
    };
    hop({-160, 1000 + t}, hits[0], 300); hop(hits[0], hits[1], 170); hop(hits[1], hits[2], 60);
    const int a[2][3] = {{0xF5718A, 0xF98DA0, 0xFFB0BA}, {0xD85C76, 0xE0778C, 0xE896A3}}, b[2][3] = {{0xD9436A, 0xE85C7E, 0xF27F97}, {0xAE3454, 0xBE4866, 0xCC6A80}};
    for (int i = 2; i >= 0; i--) {
      F x = steps[i].x, y = steps[i].y, next = i < 2 ? steps[i + 1].x : W + 80, o = i == 0 ? 80 : 0;
      paper(c, box(x - o, y, next - x + o, H - y + 80), col(a[dark][i]), col(b[dark][i]), {0, y}, {0, H}, col(0x7A0F3C, 0.55), 26, 22, 24);
    }
    for (int i = 0; i < 2; i++) { cairo_new_path(c); circ(hits[i].x, hits[i].y - br, br)(c); ink(c, col(0xFFC53A, 0.55 + i * 0.3)); cairo_set_line_width(c, 2.5); cairo_stroke(c); }
    Pt q{hits[2].x, hits[2].y - br};
    paper(c, circ(q.x, q.y, br), col(0xFFDA5E), col(0xFB9F1E), {q.x - 40, q.y - 50}, {q.x + 40, q.y + 55}, sh, 16, 14, 12);
    put(c, blur(layer([&](cairo_t* m) {
      for (int i = 0; i < 3; i++) inkLeft(m, marks[i].first, marks[i].second + 9, steps[i].y + 7, size, col(0x03140F, 0.32), kn);
      cairo_set_operator(m, CAIRO_OPERATOR_CLEAR); for (auto& s : steps) { cairo_rectangle(m, s.x, s.y, W, H); cairo_fill(m); }
    }), 11));
    for (int i = 0; i < 3; i++) inkLeft(c, marks[i].first, marks[i].second, steps[i].y, size, cream, kn);
    captions(c, {{"Monday"}, {"Day 256", "of 365"}, {"109", "to go"}}, cream);
    if (showQuote) { text(c, "It\u2019s Monday.", 1846 + x2, 640 + t, 46, green, -1); text(c, "Bounce anyway.", 1846 + x2, 696 + t, 46, green, -1); }
  });
}

Layer approved(const std::string& scene) {
  if (scene == "approved-swiss") return swiss();
  if (scene == "approved-balance") return balance();
  return stairs();
}
