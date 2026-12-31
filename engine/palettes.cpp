// Flat color sets. Every set has a day and a night ground; at night the shapes keep their hue and stay readable.
#include "kit.h"
#include <algorithm>

int G, K, A, B, C, D;
bool dark = false;
const std::vector<Pal> pals = {   // three colors that take turns, then a neutral
  {"paper",  0xEFE8DA, 0x1A1814, coal,     {0xD8352A, 0x1F4FA8, 0xF2B21B, 0xB9B2A2}},
  {"cobalt", 0x16357F, 0x0A1636, cream,    {0xEE6B2D, 0xF4B63A, 0xF0A9B4, cream}},
  {"yellow", 0xF3B61F, 0x261B05, coal,     {0xD8352A, 0x1F4FA8, 0x1B1A18, cream}},
  {"teal",   0x0E4A4C, 0x072325, cream,    {0xF0A9B4, 0xEE6B2D, 0xF4B63A, cream}},
  {"red",    0xC8352B, 0x2C0B0A, 0xF8EFE0, {0x1A2A5C, 0xF6BC3C, 0xF3B3BB, cream}},
  {"pink",   0xF2B8C0, 0x2B1219, 0x2A1620, {0xC9252B, 0x1F4FA8, 0xF6C445, cream}},
  {"coal",   0x1C1D20, 0x0D0E10, cream,    {0xE0412F, 0xF2B21B, 0x3F74DB, cream}},
  {"sky",    0xBCD7E9, 0x0C1B29, 0x14233F, {0x1F4FA8, 0xE4472F, 0xF6C445, cream}},
  {"orange", 0xEE7034, 0x2A1006, 0x260E04, {0x1B2A63, 0xFFD166, 0xB3261E, cream}},
  {"green",  0x1D6447, 0x082418, cream,    {0xF6BC3C, 0xF0A9B4, 0xEE6B2D, cream}},
  {"mint",   0xBFDFCB, 0x0B211A, 0x0F332B, {0x1C6B4C, 0xE8562E, 0x1F4FA8, 0xFBF5E9}},
  {"stone",  0xD3D0C9, 0x161719, coal,     {0xE8562E, 0x26282C, 0x1F6F6B, 0xF7F3EA}},
  {"violet", 0x46378F, 0x171033, cream,    {0xF6BC3C, 0xF0A9B4, 0xEE6B2D, cream}},
  {"clay",   0xD98C6A, 0x27120B, 0x2A1109, {0x7A1F1B, 0x1B2A63, 0xF9D27A, 0xF8EEDD}}};

/// more light in the same hue; only when a color is at full light does it move toward white
static int brighter(int h) {
  int r = h >> 16 & 255, g = h >> 8 & 255, b = h & 255; if (std::max({r, g, b}) >= 224) return mix(h, 0xFFFFFF, 0.05);
  auto up = [](int v) { return std::min(255, int(v * 1.05 + 1)); }; return up(r) << 16 | up(g) << 8 | up(b);
}
void use(const Pal& p, int turn) {
  G = dark ? p.night : p.bg; K = dark ? 0xEBE3D4 : p.ink; std::vector<int> s = p.s;
  if (dark) for (int& x : s) { x = x == coal ? 0x9A9384 : mix(x, p.night, 0.07); for (int n = 0; contrast(x, p.night) < 2.9 && n < 60; n++) x = brighter(x); }
  static const int o[6][3] = {{0, 1, 2}, {1, 2, 0}, {2, 0, 1}, {0, 2, 1}, {1, 0, 2}, {2, 1, 0}}; auto& q = o[turn % 6];
  A = s[q[0]]; B = s[q[1]]; C = s[q[2]]; D = s[3];
}
