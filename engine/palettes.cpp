// Follows engine/palettes.swift of the Mac app and dark.swift.
#include "palettes.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

static const Duo cream{0xFFFAF0, 0xF1E2C8};
//   name, background, ink, a, b, c, neutral, deep, shadow, light?
static const std::vector<Pal> palettes{
  {"cobalt", {0x1D3FB8, 0x3A66EE}, 0xFBF1DF, {0xFF5426, 0xFFA63F}, {0xFFC9D2, 0xF58CA6}, {0x8FD3FF, 0x4FA3F0}, cream, 0x101C5C, 0x0B1450, false},
  {"paper", {0xF6EBD6, 0xEFD9B8}, 0x1B1A1C, {0xF0402B, 0xC92A22}, {0xFFC22E, 0xF59A1B}, {0x2E55B8, 0x12235F}, {0xFFFDF8, 0xF6E6CC}, 0x1B1A1C, 0x8A5230, true},
  {"forest", {0x0C3A2D, 0x1E7A5A}, 0xFBF1DF, {0xF98DA0, 0xE85C7E}, {0xFFDA5E, 0xFB9F1E}, {0xBFE8C9, 0x7CC49A}, cream, 0x06231B, 0x03140F, false},
  {"vermilion", {0xAE2A14, 0xD4452A}, 0xFFF3E2, {0xFFD9A8, 0xF6AE6A}, {0x3B2350, 0x1A0E2B}, {0xFFA899, 0xF77F72}, cream, 0x3A0C0A, 0x3A0804, false},
  {"blush", {0xF9D5D0, 0xF2AFAF}, 0x3A0F24, {0xE0304A, 0xA3142E}, {0x2F4B9C, 0x1B2C66}, {0xFFC25A, 0xF39A2B}, {0xFFF6EA, 0xFBE3CF}, 0x3A0F24, 0x9A3F5A, true},
  {"butter", {0xFFE08A, 0xFFC44D}, 0x2A1B0A, {0xEE4E2F, 0xBE2C1E}, {0x1F7F88, 0x0F454E}, {0xF7A5B4, 0xEC7490}, {0xFFFBEF, 0xFFE9BE}, 0x2A1B0A, 0xA8620E, true},
  {"night", {0x0B1026, 0x1C2A5E}, 0xF3EEDF, {0xF9D66B, 0xF0A53A}, {0x7C8AFF, 0x3A45C8}, {0xFF8FA3, 0xE0567A}, cream, 0x050817, 0x02040E, false},
  {"sky", {0xC4E3F6, 0x8CC1EA}, 0x10244A, {0xFF6B3D, 0xE8431F}, {0x2C5FC9, 0x173A8A}, {0xFFD75F, 0xFBAA24}, {0xFFFFFF, 0xE2F0FA}, 0x17336B, 0x2F689E, true},
  {"mint", {0xCDEBDD, 0x9AD4BE}, 0x0E3B34, {0xFF7A59, 0xE4492F}, {0x1B7A6C, 0x0A3F38}, {0xFFE08A, 0xF9B93F}, {0xFFFFFF, 0xE3F4EC}, 0x0E3B34, 0x2D7A64, true},
  {"aubergine", {0x3A1240, 0x6A2468}, 0xFCE9E0, {0xFF9B54, 0xF2603A}, {0xF7B8D8, 0xD9719F}, {0x8BD0C4, 0x3E9C93}, cream, 0x1F0724, 0x14031A, false},
  {"terracotta", {0xEDA67F, 0xDA7F59}, 0x260D08, {0xFBEBD3, 0xF2CDA2}, {0x28506A, 0x10222E}, {0xFFCB66, 0xF2A02E}, cream, 0x2A100A, 0x6A2410, true},
  {"lilac", {0xDCD2F5, 0xB9A8EA}, 0x241546, {0xFF6F4E, 0xE6422E}, {0x5B3CC4, 0x2C1876}, {0xFFE27A, 0xFBBE3C}, {0xFFFFFF, 0xEEE8FB}, 0x241546, 0x5A44A6, true},
  {"stone", {0xE6E4DE, 0xCBC8BF}, 0x1A1A1A, {0xFF6426, 0xE23C0C}, {0x3A3A3D, 0x141415}, {0xA9B7B0, 0x7E9088}, {0xFFFFFF, 0xE9E6DE}, 0x1A1A1A, 0x5E5A50, true},
  {"olive", {0x4A5020, 0x71762F}, 0xFBF3D6, {0xF6C545, 0xE79A1E}, {0xF08A5D, 0xD1532F}, {0xE9EBC0, 0xC2C784}, cream, 0x23260B, 0x1C1F08, false},
  {"petrol", {0x07414D, 0x0F6E7C}, 0xFDF0DC, {0xFF8552, 0xEE4E2D}, {0xFFD37A, 0xF7A93B}, {0xA6E1DC, 0x5CB8B4}, cream, 0x03232B, 0x021A20, false},
  {"ice", {0xEAF2F8, 0xC4D9EA}, 0x12263F, {0x2E6BFF, 0x1740C4}, {0xFF6A52, 0xDE3B2B}, {0xFFD25E, 0xF6AC2C}, {0xFFFFFF, 0xE4EEF7}, 0x12263F, 0x4C7BA5, true},
  {"burgundy", {0x4A0E1F, 0x861F38}, 0xFCE8D9, {0xF7A6A0, 0xE46A70}, {0xF7CB6B, 0xE0912C}, {0xF9E3CC, 0xE9B894}, cream, 0x26050F, 0x1D030B, false},
  {"peach", {0xFFDCC0, 0xFFB48C}, 0x3B1420, {0xE6395F, 0xB3193F}, {0x4A4DB5, 0x23246B}, {0xFFC94F, 0xF89F22}, {0xFFFBF3, 0xFFEBD2}, 0x3B1420, 0xA84E2A, true},
  {"graphite", {0x17181B, 0x34373D}, 0xF4F1EA, {0xFF6A2E, 0xF03A10}, {0xE9E6DE, 0xBDB9AE}, {0x8D95A0, 0x545B66}, {0xF7F4ED, 0xD6D2C7}, 0x08090A, 0x000000, false},
  {"meadow", {0xC3E08C, 0x8FC663}, 0x10321F, {0xF4475C, 0xCB2341}, {0x1D7449, 0x0B3B25}, {0xFFE98A, 0xFFC93C}, {0xFFFFFF, 0xF0F6DC}, 0x10321F, 0x37702C, true},
  {"ultraviolet", {0x2B1B8F, 0x5A3BE0}, 0xFFF2E2, {0xFF7BB0, 0xF0407F}, {0xFFD84F, 0xFFA62E}, {0x9CC8FF, 0x5B8FF5}, cream, 0x140B4D, 0x0D0740, false},
  {"dusk", {0xF9CDA6, 0xEE9A94}, 0x2B1030, {0x6B3399, 0x341257}, {0xFFEBAE, 0xFFC857}, {0xDD3B60, 0xA11C45}, {0xFFF8EC, 0xFFE3CB}, 0x2B1030, 0x8A3650, true},
  {"rust", {0x2A1410, 0x6B2A18}, 0xFBE8D2, {0xFF8A3C, 0xF05A1E}, {0xF2C9A0, 0xD99A66}, {0x6FBBB2, 0x2F7470}, cream, 0x140806, 0x120705, false},
  {"snow", {0xF7F5F0, 0xDCE2EA}, 0x14302B, {0xD92F35, 0xA81C28}, {0x1E6B50, 0x0E4434}, {0xF5C34B, 0xE0992A}, {0xFFFFFF, 0xECEFF3}, 0x14302B, 0x6C829C, true},
  {"vermilion-orange", {0xFF8A1F, 0xF26A0A}, 0x2A0E04, {0xFFE08A, 0xFFC23A}, {0x2E55B8, 0x12235F}, {0xD92F35, 0xA81C28}, cream, 0x2A0E04, 0x8A2E00, true},
};
const Pal& palette(const std::string& name) {
  for (auto& q : palettes) if (q.name == name) return q;
  throw std::runtime_error("no palette called " + name);
}
const std::vector<std::string> seasons[12]{
  {"cobalt", "ice", "graphite", "night", "petrol", "lilac", "snow", "stone", "paper"},
  {"blush", "burgundy", "ice", "aubergine", "cobalt", "paper", "peach", "stone", "night"},
  {"mint", "paper", "sky", "butter", "forest", "lilac", "meadow", "cobalt", "peach"},
  {"meadow", "blush", "sky", "mint", "butter", "lilac", "ultraviolet", "paper", "vermilion"},
  {"sky", "meadow", "butter", "peach", "forest", "ultraviolet", "blush", "cobalt", "mint"},
  {"sky", "butter", "petrol", "peach", "vermilion", "mint", "cobalt", "ultraviolet", "dusk"},
  {"butter", "cobalt", "vermilion", "sky", "dusk", "petrol", "peach", "ultraviolet", "meadow"},
  {"terracotta", "dusk", "butter", "petrol", "cobalt", "olive", "vermilion", "sky", "peach"},
  {"forest", "terracotta", "olive", "paper", "burgundy", "butter", "petrol", "dusk", "stone"},
  {"olive", "vermilion", "rust", "aubergine", "terracotta", "paper", "burgundy", "forest", "graphite"},
  {"rust", "graphite", "burgundy", "night", "stone", "aubergine", "olive", "paper", "petrol"},
  {"night", "snow", "forest", "burgundy", "ice", "graphite", "cobalt", "vermilion", "aubergine"},
};

struct HSV { double h, s, v; };
static HSV hsv(int k) {
  double r = (k >> 16 & 255) / 255.0, g = (k >> 8 & 255) / 255.0, b = (k & 255) / 255.0, hi = std::max({r, g, b}), lo = std::min({r, g, b}), d = hi - lo, h = 0;
  if (d > 0) { h = hi == r ? (g - b) / d : hi == g ? 2 + (b - r) / d : 4 + (r - g) / d; h /= 6; if (h < 0) h += 1; }
  return {h, hi > 0 ? d / hi : 0, hi};
}
static int hex(double h, double s, double v) {
  s = std::min(1.0, s); v = std::min(1.0, v); h = (h - std::floor(h)) * 6;
  int i = int(h); double f = h - i, p = v * (1 - s), q = v * (1 - s * f), t = v * (1 - s * (1 - f));
  double c[6][3] = {{v, t, p}, {q, v, p}, {p, v, t}, {p, q, v}, {t, p, v}, {v, p, q}}; auto& k = c[i % 6];
  return int(std::lround(k[0] * 255)) << 16 | int(std::lround(k[1] * 255)) << 8 | int(std::lround(k[2] * 255));
}
int mix(int a, int b, double t) { int o = 0; for (int s : {16, 8, 0}) { double x = a >> s & 255, y = b >> s & 255; o |= int(std::lround(x + (y - x) * t)) << s; } return o; }
static double lum(int h) { auto f = [](int v) { double x = v / 255.0; return x <= 0.03928 ? x / 12.92 : std::pow((x + 0.055) / 1.055, 2.4); }; return 0.2126 * f(h >> 16 & 255) + 0.7152 * f(h >> 8 & 255) + 0.0722 * f(h & 255); }
double contrast(int a, int b) { double x = lum(a), y = lum(b); return (std::max(x, y) + 0.05) / (std::min(x, y) + 0.05); }
static int toLum(double h, double s, double target) { double lo = 0, hi = 1; for (int i = 0; i < 24; i++) { double m = (lo + hi) / 2; (lum(hex(h, s, m)) < target ? lo : hi) = m; } return hex(h, s, hi); }

/// The same design at night: a deep background in its own hue and softened, still colorful shapes.
Pal night(const Pal& q) {
  auto [h, s, v] = hsv(q.bg.second); if (q.name == "peach") { h = 0.90; s = 0.42; }   // mulberry, so not every warm day turns brown
  double sat = q.light ? std::min(0.78, s * 1.55) : std::min(0.85, s);
  int b0 = toLum(h, sat, 0.0045), b1 = toLum(h, sat * 0.92, 0.0175), ink = 0xEFE7D8;
  auto up = [&](int k, double need) { int x = mix(k, b0, 0.10); for (int n = 0; contrast(x, b1) < need && n < 40; n++) { HSV z = hsv(x); x = z.v < 0.97 ? hex(z.h, z.s, z.v + 0.04) : mix(x, 0xFFFFFF, 0.06); } return x; };
  auto duo = [&](Duo d) { return Duo{up(d.first, 3.6), up(d.second, 2.3)}; };
  return {q.name, {b0, b1}, ink, duo(q.a), duo(q.b), duo(q.c), {0xDDD4C3, 0xAFA594}, mix(b1, ink, 0.17), 0x000000, false};
}
