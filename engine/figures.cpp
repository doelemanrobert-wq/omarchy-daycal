// One idea per figure, built from circles, squares, triangles and bars. Each fits a box from -500 to 500, y down.
#include "art.h"
#include <algorithm>

static void eye(F x, F y, F r, F look = 0.2) { fill(circ(x, y, r), cream); fill(circ(x + r * look, y, r * 0.48), coal); }
static void heart(F x, F y, F a, int h) { fill(poly({{x, y - a}, {x + 2 * a, y}, {x, y + 2 * a}, {x - 2 * a, y}}), h); fill(circ(x - a, y - a, a * 1.4143), h); fill(circ(x + a, y - a, a * 1.4143), h); }
void leaf(F x, F y, F s, F turn, int h) { at(x, y, s, turn, [&] { inside(circ(-1, 0, 1.4142), [&] { fill(circ(1, 0, 1.4142), h); }); line({{0, -0.6}, {0, 1.35}}, 0.05, G); }); }
void burst(F x, F y, F r, int n, int h, int tip) {
  for (int i = 0; i < n; i++) { F a = F(i) / n * 2 * PI, l = i % 2 == 0 ? r : r * 0.66; line({{x + r * 0.24 * cos(a), y + r * 0.24 * sin(a)}, {x + l * cos(a), y + l * sin(a)}}, r * 0.07, h); fill(circ(x + l * cos(a), y + l * sin(a), r * 0.085), tip); }
}
void crescent(F x, F y, F r, int h) { inside(circ(x, y, r), [&] { fill(box(x - 2 * r, y - 2 * r, 4 * r, 4 * r).add(circ(x + r * 0.5, y - r * 0.22, r * 0.9)), h, true); }); }
void star(F x, F y, F r, int h, int points, F waist) {
  std::vector<P> p; for (int i = 0; i < points * 2; i++) { F a = i * PI / points - PI / 2, l = i % 2 == 0 ? r : r * waist; p.push_back({x + l * cos(a), y + l * sin(a)}); }
  fill(poly(p), h);
}
#define DRAW [](RNG&)
#define DRAW_RANDOM [](RNG& g)

const std::map<std::string, Figure>& figures() {
  static const std::map<std::string, Figure> all = {
  {"coffee", {DRAW {
    arc(330, 104, 104, 0, 360, 58, B); fill(pie(0, 0, 300, 0, 180), A); fill(pie(0, 0, 300, 90, 180), mix(A, coal, 0.24)); fill(box(-400, 300, 800, 38), K);
    arc(0, -118, 62, 90, 270, 36, K); arc(0, -242, 62, 270, 450, 36, K); fill(circ(-100, -372, 66), C); }}},
  {"boat", {DRAW {
    fill(circ(300, -330, 80), C); fill(pie(-22, 110, 330, 180, 270), B); fill(poly({{22, -420}, {22, 110}, {330, 110}}), D); line({{0, -440}, {0, 160}}, 24, K);
    fill(poly({{-370, 150}, {370, 150}, {240, 320}, {-240, 320}}), A); for (int i = -3; i <= 3; i++) fill(pie(i * 130, 356, 65, 0, 180), i % 2 == 0 ? B : K); }}},
  {"fish", {DRAW {
    fill(poly({{210, 0}, {480, -230}, {480, 230}}), B); fill(circ(-60, 0, 310), A);
    inside(circ(-60, 0, 310), [] { fill(box(-400, -400, 270, 800), C); for (int k = 0; k < 4; k++) for (int j = -4; j <= 4; j++) fill(pie(-130 + k * 104, j * 104 + (k % 2 == 0 ? 0 : 52), 52, -90, 90), k % 2 == 0 ? D : B); });
    eye(-225, -50, 54, -0.2); arc(-440, -230, 26, 0, 360, 12, K); arc(-390, -330, 40, 0, 360, 12, K); }}},
  {"balance", {DRAW {
    fill(poly({{0, 60}, {190, 400}, {-190, 400}}), A); fill(poly({{0, 60}, {190, 400}, {0, 400}}), mix(A, coal, 0.2)); fill(box(-470, 20, 940, 40), K);
    fill(circ(-300, -140, 160), B); fill(box(180, -200, 220, 220), C); fill(pie(290, -200, 110, 180, 360), D); }}},
  {"planet", {DRAW {
    at(0, 0, 1, -20, [] {
      stroke(oval(0, 0, 440, 130), 40, C); fill(circ(0, 0, 270), A); inside(circ(0, 0, 270), [] { fill(box(-300, -90, 600, 64), B); fill(box(-300, 20, 600, 30), D); });
      inside(box(-600, 0, 1200, 400), [] { stroke(oval(0, 0, 440, 130), 40, C); }); });
    fill(circ(360, -330, 70), D); }, false, true}},
  {"flower", {DRAW {
    fill(box(-17, -120, 34, 610), K); fill(pie(17, 450, 230, 270, 360), B); fill(pie(-17, 340, 190, 180, 270), B);
    for (int i = 0; i < 8; i++) { F a = i * PI / 4; fill(circ(185 * cos(a), -190 + 185 * sin(a), 98), i % 2 == 0 ? A : C); } fill(circ(0, -190, 112), D); }, true, true}},
  {"tower", {DRAW {
    fill(box(-280, 310, 560, 140), A); fill(pie(0, 310, 210, 180, 360), B); fill(box(-250, 60, 500, 40), K); fill(box(-95, -130, 190, 190), C); fill(poly({{-145, -130}, {145, -130}, {0, -350}}), D); fill(circ(0, -408, 62), A); }, true}},
  {"mobile", {DRAW {
    line({{-30, -4000}, {-30, -360}}, 10, K); line({{-360, -360}, {300, -360}}, 16, K); line({{-360, -360}, {-360, -120}}, 10, K); fill(circ(-360, 20, 140), A);
    line({{-110, -360}, {-110, 60}}, 10, K); fill(box(-190, 60, 160, 160), D); line({{300, -360}, {300, -140}}, 10, K); line({{130, -140}, {460, -140}}, 16, K);
    line({{130, -140}, {130, 110}}, 10, K); fill(pie(130, 110, 120, 0, 180), B); line({{460, -140}, {460, 180}}, 10, K); fill(poly({{460, 180}, {560, 370}, {360, 370}}), C); }}},
  {"record", {DRAW {
    int disc = contrast(G, coal) < 1.7 ? 0x3A3D44 : coal; fill(circ(-60, 0, 400), disc); fill(pie(-60, 0, 400, -80, -35), A); fill(pie(-60, 0, 400, 100, 145), A); for (F r : {330, 270, 210}) arc(-60, 0, r, 0, 360, 4, mix(disc, cream, 0.25));
    fill(circ(-60, 0, 140), C); fill(pie(-60, 0, 140, 90, 270), D); fill(circ(-60, 0, 20), disc); line({{430, -350}, {430, 90}, {230, 250}}, 30, K); fill(circ(430, -350, 62), B); }, false, true}},
  {"fan", {DRAW { for (int i = 0; i < 8; i++) fill(pie(0, 260, of({500., 460.}, i % 2), 180 + i * 22.5, 202.6 + i * 22.5), of({A, D, B, C}, i % 4)); fill(pie(0, 260, 120, 180, 360), K); }, false, true}},
  {"dominoes", {DRAW {
    for (int i = 0; i < 6; i++) at(-260 + i * 140, 290, 1, of({36., 31., 24., 13., 0., 0.}, i), [&] { fill(box(-54, -400, 54, 400), of({A, B, D, C}, i % 4)); });
    fill(circ(-405, 215, 75), C); fill(box(-490, 290, 980, 34), K); }}},
  {"bars", {DRAW_RANDOM {
    int top = g.i(2) == 0 ? 5 : 1;
    for (int i = 0; i < 7; i++) { F h = i == top ? 620 : 620 - std::abs(i - top) * 92 - g.i(2) * 36, x = -455 + i * 130; int k = of({A, B, C}, i % 3); fill(rounded(x, 400 - h, 110, h + 20, 55), k); fill(box(x, 340, 110, 80), k); }
    fill(circ(-400 + top * 130, 400 - 620 - 62, 62), D); fill(box(-490, 400, 980, 34), K); }}},
  {"arches", {DRAW {
    for (int i = 0; i < 4; i++) { F r = 430 - i * 98; fill(Path().move(-r, 450).to(-r, -20).arc(0, -20, r, 180, 360).to(r, 450).close(), of({A, D, B, C}, i)); } fill(pie(0, 450, 70, 180, 360), K); }, true, true}},
  {"hill", {DRAW {
    fill(pie(60, 440, 500, 180, 360), A); fill(pie(60, 440, 500, 270, 360), B); fill(circ(60 - 412, 440 - 412, 82), C); line({{-352, -130}, {-352, -330}}, 10, K); fill(poly({{-352, -330}, {-352, -230}, {-230, -280}}), D); }, true, true}},
  {"eclipse", {DRAW { fill(circ(-165, 0, 320), A); fill(circ(165, 0, 320), B); inside(circ(-165, 0, 320), [] { fill(circ(165, 0, 320), C); }); }}},
  {"kite", {DRAW {
    at(80, -60, 1, 24, [] {
      fill(poly({{0, -420}, {240, -130}, {0, -130}}), A); fill(poly({{0, -420}, {-240, -130}, {0, -130}}), B); fill(poly({{0, 260}, {240, -130}, {0, -130}}), C); fill(poly({{0, 260}, {-240, -130}, {0, -130}}), D);
      line({{0, 260}, {0, 570}}, 10, K); for (int i = 0; i < 2; i++) { F y = i ? 490 : 370; int h = i ? B : A; fill(poly({{0, y}, {-66, y - 38}, {-66, y + 38}}), h); fill(poly({{0, y}, {66, y - 38}, {66, y + 38}}), h); } }); }}},
  {"umbrella", {DRAW {
    line({{0, -440}, {0, 330}}, 26, K); arc(-70, 330, 70, 0, 180, 26, K);
    inside(pie(0, 0, 400, 180, 360), [] { fill(box(-400, -400, 800, 401), A); fill(oval(0, 0, 268, 400), B); fill(oval(0, 0, 134, 400), D); }); for (int i = 0; i < 3; i++) fill(pie(-267 + i * 267, 2, 134, 180, 360), G); line({{0, -60}, {0, 40}}, 26, K);
    for (P p : {P{-330, 160}, P{-210, 330}, P{190, 180}, P{330, 320}}) fill(circ(p.x, p.y, 26), C); }}},
  {"lamps", {DRAW {
    line({{0, -4000}, {0, -200}}, 12, K); fill(poly({{-250, 0}, {250, 0}, {430, 470}, {-430, 470}}), C); fill(pie(0, 0, 92, 0, 180), D); fill(pie(0, 0, 250, 180, 360), A); fill(pie(0, 0, 250, 270, 360), mix(A, coal, 0.2)); fill(box(-34, -270, 68, 50), K); }}},
  {"clock", {DRAW_RANDOM {
    F h = g.i(10) + 1; fill(circ(0, 0, 410), A); fill(pie(0, 0, 410, -90, -90 + h * 30), B); for (int i = 0; i < 12; i++) { F a = i * 30 * PI / 180; fill(circ(340 * cos(a), 340 * sin(a), i % 3 == 0 ? 26 : 12), D); }
    int hand = contrast(A, coal) > 3 && contrast(B, coal) > 2.2 ? coal : cream; line({{0, 0}, {0, -285}}, 30, hand); F a = (h * 30 - 90) * PI / 180; line({{0, 0}, {200 * cos(a), 200 * sin(a)}}, 44, hand); fill(circ(0, 0, 46), C); }}},
  {"window", {DRAW {
    fill(box(-330, -400, 318, 368), A); fill(box(12, -400, 318, 368), B); fill(box(-330, -8, 318, 368), B); fill(box(12, -8, 318, 368), D);
    inside(box(-330, -400, 318, 760), [] { fill(circ(0, -16, 210), C); }); inside(box(12, -400, 318, 760), [] { fill(circ(0, -16, 210), C); });
    fill(box(-12, -400, 24, 760), G); fill(box(-330, -32, 660, 24), G); fill(box(-400, 360, 800, 40), K); }}},
  {"sunrise", {DRAW {
    fill(pie(0, 80, 400, 180, 360), A); fill(pie(0, 80, 230, 180, 360), C); for (int i = 0; i < 5; i++) { F w = 800 - i * 140, h = 56 - i * 8; fill(box(-w / 2, 112 + i * 74, w, h), i % 2 == 0 ? B : D); } }, false, true}},
  {"balloon", {DRAW {
    fill(poly({{-250, 40}, {250, 40}, {66, 270}, {-66, 270}}), B); fill(circ(0, -140, 310), A); fill(oval(0, -140, 200, 310), B); fill(oval(0, -140, 82, 310), D);
    line({{-60, 268}, {-50, 360}}, 10, K); line({{60, 268}, {50, 360}}, 10, K); fill(box(-66, 356, 132, 104), K);
    fill(pie(330, 250, 90, 180, 360), C); fill(pie(440, 250, 60, 180, 360), C); fill(pie(-380, 130, 80, 180, 360), C); }}},
  {"skyline", {DRAW_RANDOM {
    F hs[6] = {420, 640, 340, 760, 520, 280}; for (F& h : hs) h += g.i(3) * 40;
    for (int i = 0; i < 6; i++) {
      F x = -480 + i * 160, y = 450 - hs[i]; int k = of({A, B, D, C, A, B}, i); fill(box(x, y, 160.6, hs[i]), k); if (i == 1) fill(pie(x + 80, y + 1, 80, 180, 360), k); if (i == 4) fill(poly({{x, y + 1}, {x + 160, y + 1}, {x + 160, y - 110}}), k);
      int lit = g.i(8); for (int q = 0; q < 8; q++) if (y + 60 + (q / 2) * 92 < 380) fill(box(x + 34 + (q % 2) * 56, y + 44 + (q / 2) * 92, 36, 48), q == lit ? mix(cream, 0xF6C445, 0.5) : mix(k, coal, 0.35)); } }, true, true}},
  {"bicycle", {DRAW {
    for (F x : {-280, 280}) arc(x, 140, 190, 0, 360, 36, A); line({{-280, 140}, {-110, -170}, {170, -170}, {0, 140}, {-280, 140}}, 28, B, true); line({{-110, -170}, {0, 140}}, 28, B); line({{280, 140}, {160, -250}, {270, -250}}, 28, K, true);
    line({{-110, -170}, {-130, -240}}, 28, B); fill(box(-220, -270, 170, 38), K); fill(circ(0, 140, 54), C); for (F x : {-280, 280}) fill(circ(x, 140, 26), K); }}},
  {"plane", {DRAW {
    P t{450, -330}; fill(poly({t, {-150, 70}, {-90, 330}, {10, 130}}), C); fill(poly({t, {-460, -80}, {-150, 70}}), A); fill(poly({t, {10, 130}, {230, 270}}), B); fill(poly({{-90, 330}, {10, 130}, {60, 168}}), D);
    for (int i = 0; i < 3; i++) fill(circ(-250 - i * 85, 340 + i * 50, 17), K); }}},
  {"stairs", {DRAW { for (int i = 0; i < 4; i++) { F y = 290 - i * 165; fill(box(-460 + i * 230, y, 230.6, 450 - y), of({B, A, D, C}, i)); } fill(circ(-115, 125 - 78, 78), K); }, true, true}},
  {"mountains", {DRAW {
    fill(circ(300, -230, 110), C); fill(poly({{-490, 440}, {-80, -300}, {330, 440}}), A); fill(poly({{-80, -300}, {330, 440}, {-80, 440}}), mix(A, coal, 0.22)); fill(poly({{-80, -300}, {31, -100}, {-80, -100}, {-191, -100}}), D);
    fill(poly({{40, 440}, {270, 30}, {500, 440}}), B); fill(poly({{270, 30}, {500, 440}, {270, 440}}), mix(B, coal, 0.2)); }, true, true}},
  {"spiral", {DRAW {
    at(-483, -299, 46, [] {
      static const F q[6][6] = {{0, 0, 13, 13, 13, 180}, {13, 0, 8, 13, 8, 270}, {16, 8, 5, 16, 8, 0}, {13, 10, 3, 16, 10, 90}, {13, 8, 2, 15, 10, 180}, {15, 8, 1, 15, 9, 270}}; const int p[6][2] = {{D, A}, {A, C}, {B, D}, {C, A}, {D, B}, {A, C}};
      for (int i = 0; i < 6; i++) { auto& s = q[i]; fill(box(s[0], s[1], s[2], s[2]), p[i][0]); fill(pie(s[3], s[4], s[2], s[5], s[5] + 90), p[i][1]); } fill(box(15, 9, 1, 1), K); }); }}},
  {"owl", {DRAW {
    F y = -40; fill(box(-500, y, 1000, 490), A); fill(circ(-250, y, 250), cream); fill(circ(250, y, 250), cream); fill(pie(-250, y, 250, 180, 360), B);
    for (F x : {-250, 250}) { fill(circ(x, y, 112), coal); fill(circ(x + 38, y - 38, 28), cream); }
    for (int i = 0; i < 5; i++) fill(pie(-400 + i * 200, 330, 100, 0, 180), i % 2 == 0 ? mix(A, coal, 0.24) : B); lifted(poly({{-80, 80}, {80, 80}, {0, 260}}), C); }, true, true}},

  // special days
  {"heart", {DRAW { heart(0, -30, 190, A); inside(box(0, -600, 700, 1200), [] { heart(0, -30, 190, B); }); }}},
  {"pi", {DRAW { fill(circ(0, 0, 410), A); arc(0, 0, 345, 0, 360, 22, B); fill(box(-230, -150, 460, 74), D); fill(box(-130, -80, 74, 290), D); fill(box(66, -80, 74, 290), D); }}},
  {"egg", {DRAW {
    Path e = Path().arc(0, 110, 300, 0, 180).curve(0, -420, -300, -160, -170, -420).curve(300, 110, 170, -420, 300, -160).close();
    fill(e, A); inside(e, [] { fill(box(-400, -200, 800, 130), B); fill(box(-400, 180, 800, 90), C); for (int i = 0; i < 6; i++) { F x = i * 100; fill(poly({{x - 300, 90}, {x - 200, 90}, {x - 250, -10}}), D); fill(circ(x - 250, -135, 30), D); } }); }}},
  {"odd", {DRAW_RANDOM {
    int a = g.i(5), b = g.i(4); for (int j = 0; j < 4; j++) for (int i = 0; i < 5; i++) { F x = -360 + i * 180, y = -270 + j * 180; if (i == a && j == b) at(x, y, 1, 12, [] { fill(box(-70, -70, 140, 140), B); }); else fill(circ(x, y, 72), A); } }}},
  {"rocket", {DRAW {
    at(0, 0, 1, 32, [] {
      Path b = Path().move(0, -440).quad(130, 190, 210, -150).to(-130, 190).quad(0, -440, -210, -150);
      fill(poly({{-110, 0}, {-270, 260}, {-110, 190}}), B); fill(poly({{110, 0}, {270, 260}, {110, 190}}), B); fill(poly({{-90, 214}, {90, 214}, {0, 450}}), C); fill(b, D);
      inside(b, [] { fill(box(-300, -500, 600, 250), A); fill(box(-300, 120, 600, 80), A); }); fill(circ(0, -120, 68), A); fill(circ(0, -120, 42), C); });
    star(-380, -250, 34, K); star(-300, 40, 34, K); star(400, 180, 34, K); }}},
  {"crown", {DRAW {
    fill(poly({{-380, -190}, {-190, 60}, {0, -300}, {190, 60}, {380, -190}, {310, 210}, {-310, 210}}), A); fill(poly({{0, -300}, {190, 60}, {380, -190}, {310, 210}, {0, 210}}), shade(A)); fill(box(-310, 240, 620, 80), B);
    fill(circ(-380, -235, 50), C); fill(circ(0, -345, 50), C); fill(circ(380, -235, 50), C); for (F x : {-190, 0, 190}) fill(circ(x, 120, 34), D); }}},
  {"candle", {DRAW {
    int glow = 0xF4B63A; Path f = Path().move(0, -350).quad(0, -90, 130, -120).quad(0, -350, -130, -120);
    fill(circ(0, -190, 260), mix(G, glow, 0.18)); fill(circ(0, -190, 170), mix(G, glow, 0.36)); fill(f, glow); line({{0, -110}, {0, -50}}, 8, K); fill(box(-52, -50, 104, 450), D); fill(box(-180, 400, 360, 26), K); }}},
  {"birds", {DRAW {
    struct Bird { F x, y, s; int h; };
    for (Bird b : {Bird{-300, 160, 0.9, A}, Bird{-60, -40, 1.2, B}, Bird{240, -250, 1.0, C}, Bird{260, 130, 0.8, D}, Bird{-330, -230, 0.7, C}}) at(b.x, b.y, b.s, [&] { fill(pie(0, 0, 150, 180, 270), b.h); fill(pie(0, 0, 150, 0, 90), b.h); fill(pie(0, 0, 60, 270, 360), K); }); }}},
  {"shapes", {DRAW { fill(circ(-355, 0, 145), A); fill(box(-150, -145, 290, 290), B); fill(poly({{200, 145}, {355, -145}, {510, 145}}), C); }}},
  {"less", {DRAW { fill(box(-330, -330, 660, 660), D); fill(circ(0, -40, 190), K == cream || dark ? coal : K); line({{0, -40}, {0, -190}}, 16, D); fill(circ(250, 250, 30), A); }}},
  {"bigsun", {DRAW {
    for (int i = 0; i < 24; i++) at(0, 0, 1, i * 15, [&] { if (i % 2 == 0) fill(poly({{-34, -330}, {34, -330}, {0, -480}}), B); else fill(box(-9, -420, 18, 90), K); }); fill(circ(0, 0, 290), A); fill(pie(0, 0, 290, 90, 270), C); }}},
  {"half", {DRAW { fill(pie(-6, -70, 330, 90, 270), A); fill(pie(6, 70, 330, 270, 450), B); }}},
  {"moon", {DRAW {
    fill(circ(0, 60, 350), D); for (XYR p : {XYR{-150, -50, 70}, XYR{90, 40, 44}, XYR{-60, 200, 90}, XYR{170, 210, 56}, XYR{-240, 130, 34}}) fill(circ(p.x, p.y, p.r), mix(D, coal, 0.16));
    line({{60, -290}, {60, -470}}, 12, K); fill(box(60, -470, 160, 100), A); fill(circ(-390, -330, 60), B); fill(circ(430, -200, 34), C); }}},
  {"ladder", {DRAW {
    fill(circ(290, -270, 110), C); at(-60, 0, 1, 14, [] { fill(box(-120, -440, 34, 860), A); fill(box(86, -440, 34, 860), A); for (int i = 0; i < 7; i++) fill(box(-90, -360 + i * 115, 180, 28), A); });
    int k = contrast(G, coal) < 2 ? D : coal; fill(pie(300, 420, 110, 180, 360), k); fill(circ(230, 270, 66), k); fill(poly({{172, 250}, {182, 160}, {236, 212}}), k); fill(poly({{288, 250}, {278, 160}, {224, 212}}), k);
    fill(circ(208, 266, 11), C); fill(circ(252, 266, 11), C); arc(410, 330, 60, -10, 140, 24, k, true); fill(box(-430, 416, 900, 26), K); }}},
  {"leaves", {DRAW { leaf(-300, -210, 130, 40, A); leaf(20, -300, 110, -30, D); leaf(290, -120, 150, 65, B); leaf(-120, 60, 150, -50, C); leaf(190, 250, 120, 20, A); leaf(-330, 290, 110, 75, B); }}},
  {"cat", {DRAW {
    arc(300, 230, 130, -100, 90, 56, A, true); fill(pie(0, 130, 240, 180, 360), A); fill(box(-240, 124, 480, 326), A); fill(circ(0, -150, 210), A);
    for (F q : {-1, 1}) { fill(poly({{q * 205, -170}, {q * 190, -420}, {q * 20, -330}}), A); fill(poly({{q * 165, -260}, {q * 158, -360}, {q * 80, -315}}), B); }
    for (F x : {-85, 85}) { fill(circ(x, -160, 46), cream); fill(oval(x, -160, 14, 40), coal); } fill(poly({{-28, -88}, {28, -88}, {0, -56}}), C); fill(pie(0, 450, 130, 180, 360), D); }, true, true}},
  {"pumpkin", {DRAW {
    fill(box(-34, -360, 68, 140), B); int o = contrast(G, 0xEE7A2B) > 1.6 ? 0xEE7A2B : 0xF6B23C; fill(oval(-190, 60, 230, 300), shade(o)); fill(oval(190, 60, 230, 300), shade(o)); fill(oval(0, 60, 240, 320), o);
    for (F x : {-150, 150}) fill(poly({{x - 70, 20}, {x + 70, 20}, {x, -100}}), coal); fill(poly({{-30, 90}, {30, 90}, {0, 40}}), coal); fill(pie(0, 130, 210, 0, 180), coal); fill(box(-110, 129, 56, 56), o); fill(box(50, 129, 56, 56), o); fill(box(-30, 270, 56, 80), o); }}},
  {"lantern", {DRAW {
    struct Lamp { F x, y, r; int h; };
    for (Lamp l : {Lamp{-300, 60, 130, A}, Lamp{20, 190, 170, B}, Lamp{320, -20, 120, C}}) { auto [x, y, r, h] = l;
      line({{x, -4000}, {x, y - r}}, 8, K); fill(circ(x, y, r), h); inside(circ(x, y, r), [&] { for (int k = -2; k <= 2; k++) fill(box(l.x - l.r, l.y + k * l.r * 0.42 - 5, 2 * l.r, 10), shade(l.h)); fill(oval(l.x, l.y, l.r * 0.34, l.r), mix(l.h, cream, 0.35)); });
      fill(box(x - r * 0.4, y - r - 12, r * 0.8, 24), K); fill(box(x - r * 0.4, y + r - 12, r * 0.8, 24), K); line({{x, y + r}, {x, y + r + 70}}, 8, K); } }}},
  {"letterS", {DRAW {
    int ch = contrast(G, 0x5A2C1C) > 1.7 ? 0x5A2C1C : 0xA86A45; arc(0, -160, 160, 90, 335, 130, ch); arc(0, 160, 160, 270, 515, 130, ch);
    for (XYH p : {XYH{-330, -300, A}, XYH{330, -60, B}, XYH{-350, 90, C}, XYH{300, 330, D}, XYH{-260, 370, B}, XYH{310, -370, C}}) fill(circ(p.x, p.y, 24), p.h); }}},
  {"longnight", {DRAW { crescent(0, -30, 370, 0xF4C95D); for (XYR p : {XYR{180, -230, 60}, XYR{300, 40, 36}, XYR{80, 60, 28}, XYR{400, -330, 30}, XYR{-400, 330, 34}}) star(p.x, p.y, p.r, D); }}},
  {"star", {DRAW {
    star(0, -150, 330, C, 4, 0.2); at(0, -150, 1, 45, [] { star(0, 0, 200, D, 4, 0.24); });
    for (int i = 0; i < 5; i++) { F x = -450 + i * 180, h = of({120., 170., 110., 150., 130.}, i); fill(box(x, 400 - h, 160, h), of({A, B, A, B, A}, i)); fill(poly({{x - 14, 401 - h}, {x + 174, 401 - h}, {x + 80, 400 - h - 80}}), K); fill(box(x + 60, 400 - h + 40, 40, 46), C); } }}},
  {"tree", {DRAW {
    fill(box(-40, 330, 80, 110), K); for (int i = 0; i < 3; i++) { F w = of({170., 250., 330.}, i), y = -330 + i * 190; int h = of({A, B, A}, i); fill(poly({{0, y}, {w, y + 290}, {-w, y + 290}}), h); fill(poly({{0, y}, {w, y + 290}, {0, y + 290}}), shade(h)); }
    star(0, -350, 76, C, 5, 0.45); for (XYH p : {XYH{-60, -110, C}, XYH{80, 60, D}, XYH{-130, 90, D}, XYH{190, 280, C}, XYH{-30, 260, C}, XYH{-230, 290, D}}) fill(circ(p.x, p.y, 26), p.h); }}},
  {"gift", {DRAW {
    fill(box(-300, -80, 600, 480), A); fill(box(0, -80, 300, 480), shade(A)); fill(box(-350, -190, 700, 120), B); fill(box(-50, -190, 100, 590), D); fill(pie(-4, -190, 190, 180, 270), C); fill(pie(4, -190, 190, 270, 360), C); fill(circ(0, -210, 50), D); }}},
  {"fireworks", {DRAW { burst(-180, 60, 260, 20, A, D); burst(230, -190, 210, 16, B, C); burst(270, 270, 140, 14, C, A); burst(-330, -330, 110, 12, D, B); }}},
  {"equinox", {DRAW {
    fill(pie(0, 0, 380, 90, 270), C); fill(pie(0, 0, 380, 270, 450), contrast(G, 0x1B2A63) < 1.5 ? 0x5A74D8 : 0x1B2A63); inside(box(0, -500, 500, 1000), [] { fill(circ(0, 0, 150), D); }); inside(box(-500, -500, 500, 1000), [] { fill(circ(0, 0, 150), A); });
    star(200, -190, 34, D); star(270, 80, 34, D); star(170, 230, 34, D); }}},

  // more subjects
  {"octopus", {DRAW {
    F w = 52, gap = 34, R = 4 * w;
    for (int side : {-1, 1}) for (int i = 0; i < 4; i++) { F off = (i + 0.5) * w, r = R + gap - off, ax = side * (R + gap); Path q = Path().move(side * off, -110).to(side * off, 90); if (side > 0) q.back(ax, 90, r, 180, 90); else q.arc(ax, 90, r, 0, 90);
      stroke(q.to(ax + side * of({150., 40., 110., 20.}, i), 90 + r), w, (i % 2 == 0) == (side > 0) ? A : B, true); }
    fill(pie(0, -110, R, 180, 360), A); fill(box(-R, -111, 2 * R, 130), A); for (F k : {-1, 1}) eye(k * 82, -170, 48); int red = contrast(A, 0xC9252B) > 1.6 ? 0xC9252B : cream; for (F k : {-1, 0, 1}) heart(k * 104, -36, 14, red); }}},
  {"bee", {DRAW {
    for (P p : {P{-330, -230}, P{-330, 0}, P{-130, -345}}) { std::vector<P> v; for (int i = 0; i < 6; i++) { F a = i * PI / 3; v.push_back({p.x + 124 * cos(a), p.y + 124 * sin(a)}); } fill(poly(v), A); }
    fill(oval(60, -100, 90, 170), D); fill(oval(210, -80, 80, 150), mix(D, G, 0.3)); fill(oval(120, 120, 300, 180), C); inside(oval(120, 120, 300, 180), [] { for (F x : {20, 170, 310}) fill(box(x, -100, 74, 440), coal); });
    eye(-80, 90, 34, -0.2); fill(poly({{415, 90}, {415, 150}, {490, 120}}), coal == G ? K : coal); }}},
  {"snail", {DRAW {
    fill(box(-400, 230, 760, 110), B); fill(pie(-400, 340, 110, 180, 270), B); fill(poly({{360, 230}, {360, 340}, {500, 340}}), B); fill(box(-400, -20, 110, 300), B); fill(pie(-345, -19, 55, 180, 360), B);
    line({{-370, -50}, {-410, -190}}, 16, K); line({{-320, -50}, {-300, -190}}, 16, K); fill(circ(-410, -190, 24), K); fill(circ(-300, -190, 24), K);
    for (int i = 0; i < 4; i++) { F r = 280 - i * 68; fill(circ(60, 290 - r - i * 12, r), of({A, D, C, K}, i)); } }}},
  {"whale", {DRAW {
    fill(pie(-60, -40, 380, 0, 180), A); inside(pie(-60, -40, 380, 0, 180), [] { fill(box(-500, 190, 900, 200), D); for (int i = 0; i < 9; i++) fill(box(-420 + i * 90, 190, 12, 200), shade(D)); });
    fill(poly({{250, -40}, {320, -40}, {420, -230}, {360, -230}}), A); fill(pie(390, -230, 120, 180, 270), B); fill(pie(390, -230, 120, 270, 360), B); eye(-280, 60, 36, -0.2);
    arc(-160, -190, 70, 270, 360, 24, C); arc(-20, -190, 70, 180, 270, 24, C); line({{-90, -190}, {-90, -90}}, 24, C); }}},
  {"giraffe", {DRAW {
    fill(box(-250, 130, 470, 170), A); for (F x : {-250, -130, 60, 160}) fill(box(x, 299, 60, 160), A); fill(box(130, -330, 90, 500), A); fill(box(130, -390, 230, 100), A); fill(pie(360, -340, 50, 270, 450), A);
    line({{160, -390}, {160, -450}}, 14, K); line({{205, -390}, {205, -450}}, 14, K); fill(circ(160, -455, 16), K); fill(circ(205, -455, 16), K); fill(circ(265, -350, 13), coal);
    for (XYR p : {XYR{-210, 160, 70}, XYR{-110, 210, 60}, XYR{-20, 150, 76}, XYR{90, 210, 60}, XYR{145, 60, 46}, XYR{170, -60, 40}, XYR{142, -160, 46}, XYR{175, -250, 36}}) fill(box(p.x, p.y, p.r, p.r), B);
    line({{-250, 150}, {-320, 290}}, 14, K); fill(circ(-322, 296, 22), K); fill(circ(-330, -300, 90), C); }}},
  {"dice", {DRAW_RANDOM {
    auto die = [](F x, F y, F t, int n, int h, int d) { at(x, y, 1, t, [&] {
      static const std::vector<std::vector<P>> m = {{{0, 0}}, {{-1, -1}, {1, 1}}, {{-1, -1}, {0, 0}, {1, 1}}, {{-1, -1}, {1, -1}, {-1, 1}, {1, 1}}, {{-1, -1}, {1, -1}, {0, 0}, {-1, 1}, {1, 1}}, {{-1, -1}, {1, -1}, {-1, 0}, {1, 0}, {-1, 1}, {1, 1}}};
      fill(rounded(-170, -170, 340, 340, 46), h); for (P q : m[n]) fill(circ(q.x * 92, q.y * 92, 34), d); }); };
    die(-190, 90, -12, g.i(6), A, D); die(210, -110, 18, g.i(6), D, B); fill(circ(230, 250, 50), C); }}},
  {"bulb", {DRAW {
    for (int i = 0; i < 9; i++) at(0, -110, 1, -100 + i * 25, [&] { fill(box(-10, -430, 20, i % 2 == 0 ? 90 : 60), B); }); fill(circ(0, -110, 260), C); fill(poly({{-170, 60}, {170, 60}, {110, 220}, {-110, 220}}), C);
    line({{-50, 220}, {-50, -40}, {-90, -110}, {-30, -80}, {0, -140}, {30, -80}, {90, -110}, {50, -40}, {50, 220}}, 14, coal, true); fill(box(-120, 220, 240, 50), A); fill(box(-120, 282, 240, 50), K); fill(pie(0, 344, 90, 0, 180), A); }}},
  {"pyramid", {DRAW {
    fill(circ(300, -270, 110), C); for (int i = 0; i < 6; i++) { F y = -330 + i * 120, v = i * 80, w = (i + 1) * 80; int h = i % 2 == 0 ? A : D; fill(poly({{-60 - v, y}, {-60 + v, y}, {-60 + w, y + 120.6}, {-60 - w, y + 120.6}}), h); fill(poly({{-60, y}, {-60 + v, y}, {-60 + w, y + 120.6}, {-60, y + 120.6}}), shade(h)); }
    fill(poly({{200, 390}, {350, 170}, {500, 390}}), B); fill(box(-560, 390, 1080, 28), K); }}},
  {"lighthouse", {DRAW {
    fill(poly({{0, -290}, {490, -400}, {490, -180}}), C); fill(poly({{0, -290}, {-490, -400}, {-490, -180}}), C); Path t = poly({{-90, -220}, {90, -220}, {150, 380}, {-150, 380}}); fill(t, D); inside(t, [] { for (int i = 0; i < 3; i++) fill(box(-200, -120 + i * 200, 400, 100), A); });
    fill(box(-120, -240, 240, 26), K); fill(box(-66, -350, 132, 112), K); fill(circ(0, -294, 38), C); fill(pie(0, -350, 84, 180, 360), A); for (int i = -3; i <= 3; i++) fill(pie(i * 130, 380, 65, 180, 360), i % 2 == 0 ? B : K); }}},
  {"penguin", {DRAW {
    at(0, -60, 0.84, [] {
      int k = contrast(G, coal) < 2 ? 0x3E4654 : coal; auto pill = [](F r, F top, F low, int h) { fill(rounded(-r, top - r, 2 * r, low - top + 2 * r, r), h); }; pill(230, -150, 288, k); pill(160, 0, 300, cream); eye(-78, -170, 48); eye(78, -170, 48);
      int o = contrast(A, k) > 1.8 ? A : C; fill(poly({{-50, -110}, {50, -110}, {0, -30}}), o); fill(pie(-230, -40, 110, 90, 180), k); fill(pie(230, -40, 110, 0, 90), k); fill(pie(-90, 520, 80, 180, 360), o); fill(pie(90, 520, 80, 180, 360), o); }); }}},
  {"snowflake", {DRAW {
    for (int i = 0; i < 6; i++) at(0, 0, 1, i * 60, [] { fill(box(-17, -420, 34, 420), A); line({{-130, -370}, {0, -240}, {130, -370}}, 30, B); line({{-86, -230}, {0, -144}, {86, -230}}, 30, D); fill(circ(0, -440, 38), C); }); fill(circ(0, 0, 62), C); }}},
  {"volcano", {DRAW {
    fill(circ(-40, -330, 90), D); fill(circ(80, -390, 60), D); fill(circ(170, -300, 44), D); fill(poly({{-130, -180}, {130, -180}, {460, 400}, {-460, 400}}), A); fill(poly({{0, -180}, {130, -180}, {460, 400}, {0, 400}}), shade(A));
    fill(poly({{-130, -181}, {130, -181}, {180, -92}, {120, 60}, {60, -60}, {0, 150}, {-60, -40}, {-110, 40}, {-180, -92}}), C); fill(box(-520, 400, 1040, 28), K); }}}};
  return all;
}
