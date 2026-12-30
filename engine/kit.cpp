#include "kit.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cairo-ft.h>
#include <hb-ft.h>
#include <jpeglib.h>
#include <thread>

F W = 2560, H = 1080, S = 1;
bool dark = false, showCount = true, showQuote = true;

void canvas(F pixels, F ratio) {
  if (ratio > 2.5) { H = 1080; W = 1080 * ratio; } else { W = 2560; H = W / ratio; }
  S = pixels / W;
}
F grow(F most) { return 1 + (most - 1) * std::min(1.0, E() / 520); }
void spreadLight(cairo_t* x) { F k = H / 1080; cairo_translate(x, -(k - 1) * W / 2, 0); cairo_scale(x, k * W / 2560, k); }

Color col(int h, F a) { return {(h >> 16 & 255) / 255.0, (h >> 8 & 255) / 255.0, (h & 255) / 255.0, a}; }
void ink(cairo_t* c, Color k) { cairo_set_source_rgba(c, k.r, k.g, k.b, k.a); }

Layer layer(const std::function<void(cairo_t*)>& draw) {
  Layer s(cairo_image_surface_create(CAIRO_FORMAT_RGBA128F, std::lround(W * S), std::lround(H * S)), cairo_surface_destroy);
  cairo_t* c = cairo_create(s.get());
  cairo_scale(c, S, S);
  cairo_set_antialias(c, CAIRO_ANTIALIAS_BEST);
  draw(c);
  if (cairo_status(c) != CAIRO_STATUS_SUCCESS) { fprintf(stderr, "drawing failed: %s\n", cairo_status_to_string(cairo_status(c))); exit(1); }
  cairo_destroy(c);
  cairo_surface_flush(s.get());
  return s;
}
void put(cairo_t* c, const Layer& i) {
  cairo_save(c); cairo_identity_matrix(c); cairo_set_source_surface(c, i.get(), 0, 0); cairo_paint(c); cairo_restore(c);
}

static void parallel(int n, const std::function<void(int, int)>& f) {
  int k = std::max(1u, std::min(16u, std::thread::hardware_concurrency()));
  std::vector<std::thread> t;
  for (int i = 0; i < k; i++) t.emplace_back(f, int(int64_t(n) * i / k), int(int64_t(n) * (i + 1) / k));
  for (auto& x : t) x.join();
}

// A real Gaussian over K channels. Wide ones are done on a reduced copy, which looks the same and is much faster.
// Edges continue outwards, so nothing darkens along the border.
template <int K> static void gauss(const float* src, int st, int w, int h, float* dst, int dt, F sigma) {
  auto run = [&](int n, const std::function<void(int, int)>& fn) { if (size_t(w) * h > 100000) parallel(n, fn); else fn(0, n); };
  int f = 1; while (sigma / (f * 2) >= 6) f *= 2;
  int sw = (w + f - 1) / f, sh = (h + f - 1) / f;
  std::vector<float> a(size_t(sw) * sh * K), b(a.size());
  run(sh, [&](int y0, int y1) {
    for (int y = y0; y < y1; y++) for (int x = 0; x < sw; x++) {
      float v[K] = {};
      for (int j = 0; j < f; j++) for (int i = 0; i < f; i++) {
        const float* q = src + size_t(std::min(h - 1, y * f + j)) * st + std::min(w - 1, x * f + i) * K;
        for (int k = 0; k < K; k++) v[k] += q[k];
      }
      for (int k = 0; k < K; k++) a[(size_t(y) * sw + x) * K + k] = v[k] / (f * f);
    }
  });
  // the reducing and enlarging blur a little too: take that off
  F s = std::sqrt(std::max(0.01, sigma * sigma / (f * f) - (f > 1 ? 1 / 12.0 + 1 / 6.0 : 0)));
  int n = std::ceil(s * 3.5);
  std::vector<float> g(n + 1); F sum = 0;
  for (int i = 0; i <= n; i++) { g[i] = std::exp(-i * i / (2 * s * s)); sum += i ? 2 * g[i] : g[i]; }
  for (auto& v : g) v /= sum;
  auto pass = [&](std::vector<float>& from, std::vector<float>& to, bool across) {
    run(sh, [&](int y0, int y1) {
      for (int y = y0; y < y1; y++) for (int x = 0; x < sw; x++) {
        float v[K] = {};
        for (int i = -n; i <= n; i++) {
          int xx = across ? std::clamp(x + i, 0, sw - 1) : x, yy = across ? y : std::clamp(y + i, 0, sh - 1);
          const float* q = &from[(size_t(yy) * sw + xx) * K]; float m = g[std::abs(i)];
          for (int k = 0; k < K; k++) v[k] += q[k] * m;
        }
        for (int k = 0; k < K; k++) to[(size_t(y) * sw + x) * K + k] = v[k];
      }
    });
  };
  pass(a, b, true); pass(b, a, false);
  run(h, [&](int y0, int y1) {
    for (int y = y0; y < y1; y++) {
      float v = std::clamp((y + 0.5f) / f - 0.5f, 0.f, float(sh - 1)); int j = std::min(int(v), std::max(0, sh - 2)), j2 = std::min(j + 1, sh - 1); v -= j;
      for (int x = 0; x < w; x++) {
        float u = std::clamp((x + 0.5f) / f - 0.5f, 0.f, float(sw - 1)); int i = std::min(int(u), std::max(0, sw - 2)), i2 = std::min(i + 1, sw - 1); u -= i;
        for (int k = 0; k < K; k++) {
          auto at = [&](int yy, int xx) { return a[(size_t(yy) * sw + xx) * K + k]; };
          dst[size_t(y) * dt + x * K + k] = (at(j, i) * (1 - u) + at(j, i2) * u) * (1 - v) + (at(j2, i) * (1 - u) + at(j2, i2) * u) * v;
        }
      }
    }
  });
}
Layer blur(const Layer& in, F r) {
  int w = cairo_image_surface_get_width(in.get()), h = cairo_image_surface_get_height(in.get()), st = cairo_image_surface_get_stride(in.get()) / 4;
  Layer out(cairo_image_surface_create(CAIRO_FORMAT_RGBA128F, w, h), cairo_surface_destroy);
  gauss<4>((const float*)cairo_image_surface_get_data(in.get()), st, w, h, (float*)cairo_image_surface_get_data(out.get()), st, r * S);
  cairo_surface_mark_dirty(out.get());
  return out;
}

void fillPath(cairo_t* c, const Path& q) {
  cairo_new_path(c); q(c);
  if (q.width > 0) { cairo_set_line_width(c, q.width); cairo_set_line_cap(c, q.cap); cairo_set_line_join(c, CAIRO_LINE_JOIN_ROUND); cairo_stroke(c); } else cairo_fill(c);
}
Pt boundsMin(cairo_t* c, const Path& q, Pt& hi) {
  Pt lo; cairo_new_path(c); q(c);
  if (q.width > 0) { cairo_set_line_width(c, q.width); cairo_set_line_cap(c, q.cap); cairo_set_line_join(c, CAIRO_LINE_JOIN_ROUND); cairo_stroke_extents(c, &lo.x, &lo.y, &hi.x, &hi.y); }
  else cairo_path_extents(c, &lo.x, &lo.y, &hi.x, &hi.y);
  cairo_new_path(c);
  return lo;
}
void shadow(cairo_t* c, const Path& q, Color k, F dx, F dy, F sigma) {
  Pt hi, lo = boundsMin(c, q, hi); F s = sigma * S, x0 = 1e9, y0 = 1e9, x1 = -1e9, y1 = -1e9; dx *= S; dy *= S;
  for (Pt v : {lo, hi, Pt{lo.x, hi.y}, Pt{hi.x, lo.y}}) { cairo_user_to_device(c, &v.x, &v.y); x0 = std::min(x0, v.x); y0 = std::min(y0, v.y); x1 = std::max(x1, v.x); y1 = std::max(y1, v.y); }
  // only the part that can reach the canvas
  int m = std::ceil(s * 3.6) + 2; F cw = std::round(W * S), ch = std::round(H * S);
  int ox = std::floor(std::max(x0 - m, -dx - m)), oy = std::floor(std::max(y0 - m, -dy - m)), w = std::ceil(std::min(x1 + m, cw - dx + m)) - ox, h = std::ceil(std::min(y1 + m, ch - dy + m)) - oy;
  if (w <= 0 || h <= 0) return;
  cairo_surface_t* mask = cairo_image_surface_create(CAIRO_FORMAT_A8, w, h); cairo_t* a = cairo_create(mask);
  cairo_matrix_t t; cairo_get_matrix(c, &t); t.x0 -= ox; t.y0 -= oy; cairo_set_matrix(a, &t);
  fillPath(a, q); cairo_destroy(a); cairo_surface_flush(mask);
  const unsigned char* px = cairo_image_surface_get_data(mask); int st = cairo_image_surface_get_stride(mask);
  std::vector<float> v(size_t(w) * h); for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) v[size_t(y) * w + x] = px[size_t(y) * st + x] / 255.f;
  cairo_surface_destroy(mask);
  gauss<1>(v.data(), w, w, h, v.data(), w, s);
  cairo_surface_t* out = cairo_image_surface_create(CAIRO_FORMAT_RGBA128F, w, h); float* o = (float*)cairo_image_surface_get_data(out); int ot = cairo_image_surface_get_stride(out) / 4;
  for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { float e = v[size_t(y) * w + x] * k.a, *z = o + size_t(y) * ot + x * 4; z[0] = e * k.r; z[1] = e * k.g; z[2] = e * k.b; z[3] = e; }
  cairo_surface_mark_dirty(out);
  cairo_save(c); cairo_identity_matrix(c); cairo_set_source_surface(c, out, ox + dx, oy + dy); cairo_paint(c); cairo_restore(c); cairo_surface_destroy(out);
}

void lin(cairo_t* c, Pt a, Pt b, const std::vector<Stop>& s) {
  cairo_pattern_t* p = cairo_pattern_create_linear(a.x, a.y, b.x, b.y);
  for (auto& q : s) cairo_pattern_add_color_stop_rgba(p, q.at, q.c.r, q.c.g, q.c.b, q.c.a);
  cairo_pattern_set_extend(p, CAIRO_EXTEND_PAD);
  cairo_set_source(c, p); cairo_paint(c); cairo_pattern_destroy(p);
}

Path circ(F x, F y, F r) { return {[=](cairo_t* c) { cairo_new_sub_path(c); cairo_arc(c, x, y, r, 0, 2 * M_PI); cairo_close_path(c); }}; }
Path box(F x, F y, F w, F h) { return {[=](cairo_t* c) { cairo_rectangle(c, x, y, w, h); }}; }
Path poly(std::vector<Pt> v) {
  return {[=](cairo_t* c) { cairo_new_sub_path(c); for (auto& q : v) cairo_line_to(c, q.x, q.y); cairo_close_path(c); }};
}

// type
Face face{"", 0.985, 0.015, 0.014};               // measured against the Mac's Helvetica Neue
static FT_Library ft; static FT_Face ftFace, drawFace; static hb_font_t* hb; static cairo_font_face_t* cf;
bool loadFace(const std::string& file) {
  // Cairo resizes its copy of the font, so it gets its own
  if (FT_Init_FreeType(&ft) || FT_New_Face(ft, file.c_str(), 0, &ftFace) || FT_New_Face(ft, file.c_str(), 0, &drawFace)) return false;
  FT_Set_Char_Size(ftFace, ftFace->units_per_EM * 64, 0, 72, 72);   // shape in font units, so nothing is rounded to pixels
  hb = hb_ft_font_create_referenced(ftFace); hb_ft_font_set_load_flags(hb, FT_LOAD_NO_HINTING);
  cf = cairo_ft_font_face_create_for_ft_face(drawFace, FT_LOAD_NO_HINTING);
  face.file = file;
  return true;
}
struct Run { std::vector<cairo_glyph_t> g; F left = 1e9, right = -1e9; };
static Run shape(const std::string& t, F size, F kern, bool big) {
  F z = size * face.scale, u = z / ftFace->units_per_EM / 64, track = kern + (big ? face.big : face.small) * size;
  hb_buffer_t* b = hb_buffer_create();
  hb_buffer_add_utf8(b, t.c_str(), -1, 0, -1); hb_buffer_guess_segment_properties(b);
  hb_feature_t off[2]; hb_feature_from_string("-liga", -1, &off[0]); hb_feature_from_string("-calt", -1, &off[1]);
  hb_shape(hb, b, off, 2);
  unsigned n; auto* info = hb_buffer_get_glyph_infos(b, &n); auto* pos = hb_buffer_get_glyph_positions(b, &n);
  Run r; F x = 0;
  for (unsigned i = 0; i < n; i++) {
    F gx = x + pos[i].x_offset * u; r.g.push_back({info[i].codepoint, gx, 0});
    hb_glyph_extents_t e;
    if (hb_font_get_glyph_extents(hb, info[i].codepoint, &e) && e.width) { r.left = std::min(r.left, gx + e.x_bearing * u); r.right = std::max(r.right, gx + (e.x_bearing + e.width) * u); }
    x += pos[i].x_advance * u + track;
  }
  hb_buffer_destroy(b);
  return r;
}
static void drawRun(cairo_t* c, Run r, F x, F base, F size, Color k) {
  for (auto& g : r.g) { g.x += x; g.y = base; }
  cairo_save(c); cairo_new_path(c);
  cairo_set_font_face(c, cf); cairo_set_font_size(c, size * face.scale);
  cairo_font_options_t* o = cairo_font_options_create(); cairo_font_options_set_hint_style(o, CAIRO_HINT_STYLE_NONE); cairo_font_options_set_hint_metrics(o, CAIRO_HINT_METRICS_OFF);
  cairo_set_font_options(c, o); cairo_font_options_destroy(o);
  // one glyph at a time: tightly set letters may touch, and must not cut holes in each other
  ink(c, k); cairo_set_fill_rule(c, CAIRO_FILL_RULE_WINDING);
  for (auto& g : r.g) cairo_glyph_path(c, &g, 1);
  cairo_fill(c); cairo_restore(c);
}
void text(cairo_t* c, const std::string& t, F x, F base, F size, Color k, F kern) { drawRun(c, shape(t, size, kern, false), x, base, size, k); }
void inkLeft(cairo_t* c, const std::string& t, F x, F base, F size, Color k, F kern) { Run r = shape(t, size, kern, true); drawRun(c, r, x - r.left, base, size, k); }
void inkRight(cairo_t* c, const std::string& t, F x, F base, F size, Color k, F kern) { Run r = shape(t, size, kern, true); drawRun(c, r, x - r.right, base, size, k); }
Pt inkSpan(const std::string& t, F size, F kern, bool big) { Run r = shape(t, size, kern, big); return {r.left, r.right}; }

// Fine noise against banding, with the same random numbers as the Mac version.
bool save(const Layer& i, int seed, const std::string& file) {
  int w = cairo_image_surface_get_width(i.get()), h = cairo_image_surface_get_height(i.get()), st = cairo_image_surface_get_stride(i.get()) / 4;
  const float* src = (const float*)cairo_image_surface_get_data(i.get());
  FILE* f = fopen(file.c_str(), "wb"); if (!f) return false;
  jpeg_compress_struct j; jpeg_error_mgr e; j.err = jpeg_std_error(&e); jpeg_create_compress(&j); jpeg_stdio_dest(&j, f);
  j.image_width = w; j.image_height = h; j.input_components = 3; j.in_color_space = JCS_RGB;
  jpeg_set_defaults(&j); jpeg_set_quality(&j, 97, TRUE);
  for (int k = 0; k < 3; k++) j.comp_info[k].h_samp_factor = j.comp_info[k].v_samp_factor = 1;   // full color detail
  jpeg_start_compress(&j, TRUE);
  std::vector<unsigned char> row(w * 3); unsigned char* p = row.data();
  uint64_t s = uint64_t(seed) * 0x9E3779B97F4A7C15ull | 1;
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      s ^= s << 13; s ^= s >> 7; s ^= s << 17;
      float n = (float(s & 0xFFFF) + float(s >> 16 & 0xFFFF)) / 65535 - 1;
      for (int k = 0; k < 3; k++) row[x * 3 + k] = std::clamp(src[size_t(y) * st + x * 4 + k] * 255 + n * 2.6f + 0.5f, 0.f, 255.f);
    }
    jpeg_write_scanlines(&j, &p, 1);
  }
  jpeg_finish_compress(&j); jpeg_destroy_compress(&j);
  return fclose(f) == 0;
}
