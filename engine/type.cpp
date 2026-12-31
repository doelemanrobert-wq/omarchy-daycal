// The fonts people can choose from. Sizes are matched on capital height, so every font takes up about the same room.
#include "kit.h"
#include <algorithm>
#include <cstdlib>
#include <hb-ot.h>
#include <hb.h>
#include <stdexcept>

// Nimbus Sans stands in for the Mac's Helvetica Neue. It comes with Arch (gsfonts); the others are in the fonts folder.
std::vector<Face> faces = {
  {.name = "Nimbus Sans", .file = "/usr/share/fonts/gsfonts/NimbusSans-Regular.otf", .small = "", .big = {}, .text = {}, .track = -0.02, .smallTrack = 0.014},
  {.name = "Questrial", .file = "questrial/Questrial-Regular.ttf", .small = "", .big = {}, .text = {}, .track = -0.035, .space = 0.06},
  {.name = "Plus Jakarta Sans", .file = "plusjakartasans/PlusJakartaSans[wght].ttf", .small = "", .big = {{"wght", 400}}, .text = {{"wght", 450}}, .track = -0.04, .space = 0.10},
  {.name = "Montserrat", .file = "montserrat/Montserrat[wght].ttf", .small = "", .big = {{"wght", 400}}, .text = {{"wght", 450}}, .scale = 0.96, .smallScale = 0.95, .track = -0.045, .space = 0.05},
  {.name = "Ubuntu", .file = "ubuntu/Ubuntu-Light.ttf", .small = "ubuntu/Ubuntu-Regular.ttf", .big = {}, .text = {}, .track = -0.03},
  {.name = "Lora", .file = "lora/Lora[wght].ttf", .small = "", .big = {{"wght", 400}}, .text = {{"wght", 430}}, .track = -0.025, .smallTrack = 0.005},
  {.name = "Merriweather", .file = "merriweather/Merriweather[opsz,wdth,wght].ttf", .small = "", .big = {{"wght", 300}, {"opsz", 144}}, .text = {{"wght", 380}, {"opsz", 18}}, .scale = 0.97, .smallScale = 0.95, .track = -0.032, .space = 0.10},
  {.name = "Poiret One", .file = "poiretone/PoiretOne-Regular.ttf", .small = "", .big = {}, .text = {}, .scale = 1.04, .smallScale = 1.24, .track = -0.02, .smallTrack = 0.02, .bolder = 2.6}};
const Face* face = &faces[0];
std::string fontFolder;

struct Loaded { hb_font_t* font; F units, capital; };
static const Loaded& load(const Face& f, bool small) {
  static std::map<std::string, Loaded> all; auto key = f.name + (small ? " small" : " big"); if (auto i = all.find(key); i != all.end()) return i->second;
  std::string file = small && !f.small.empty() ? f.small : f.file; if (file[0] != '/') file = fontFolder + "/" + file;
  hb_blob_t* blob = hb_blob_create_from_file(file.c_str()); hb_face_t* q = hb_face_create(blob, 0); hb_blob_destroy(blob);
  if (!hb_face_get_glyph_count(q)) throw std::runtime_error("cannot read the font " + file);
  hb_font_t* font = hb_font_create(q); int units = int(hb_face_get_upem(q)); hb_face_destroy(q); hb_font_set_scale(font, units * 64, units * 64);
  std::vector<hb_variation_t> v; for (auto& [axis, value] : small ? f.text : f.big) v.push_back({hb_tag_from_string(axis.c_str(), -1), float(value)});
  if (!v.empty()) hb_font_set_variations(font, v.data(), unsigned(v.size()));
  hb_position_t capital = 0; hb_ot_metrics_get_position_with_fallback(font, HB_OT_METRICS_TAG_CAP_HEIGHT, &capital);
  return all[key] = {font, units * 64.0, capital / (units * 64.0)};
}

struct Glyph { hb_font_t* font; hb_codepoint_t id; F x, y, scale; };
struct Run { std::vector<Glyph> glyphs; F left = 1e9, right = -1e9; bool complete = true; };
static Run shape(const std::string& s, F size, F track) {
  bool small = size < 60; const Face* f = face; Run r;
  for (int attempt = 0; attempt < 2; attempt++) {   // a letter this font lacks: the whole line in the standard font
    const Loaded& l = load(*f, small); F k = size * 0.714 / l.capital * (small ? f->smallScale : f->scale) / l.units, wide = small ? f->smallTrack : track;
    hb_buffer_t* b = hb_buffer_create(); hb_buffer_add_utf8(b, s.c_str(), -1, 0, -1); hb_buffer_guess_segment_properties(b);
    hb_feature_t off[2]; hb_feature_from_string("-liga", -1, &off[0]); hb_feature_from_string("-calt", -1, &off[1]); hb_shape(l.font, b, off, 2);
    unsigned n; auto* info = hb_buffer_get_glyph_infos(b, &n); auto* pos = hb_buffer_get_glyph_positions(b, &n);
    size_t ry = small ? std::string::npos : s.find("ry"); F x = 0; Run o; o.complete = attempt == 0;   // r and y would touch
    for (unsigned i = 0; i < n; i++) {
      if (!info[i].codepoint) o.complete = false;
      F gx = x + pos[i].x_offset * k; o.glyphs.push_back({l.font, info[i].codepoint, gx, -pos[i].y_offset * k, k}); hb_glyph_extents_t e;
      if (hb_font_get_glyph_extents(l.font, info[i].codepoint, &e) && e.width) { o.left = std::min(o.left, gx + e.x_bearing * k); o.right = std::max(o.right, gx + (e.x_bearing + e.width) * k); }
      F more = wide; if (s[info[i].cluster] == ' ') more += f->space * (small ? 0.4 : 1); else if (info[i].cluster == ry) more += 0.018;
      x += pos[i].x_advance * k + more * size;
    }
    hb_buffer_destroy(b); bool ok = o.complete; r = std::move(o); if (ok || f == &faces[0]) break; f = &faces[0];
  }
  return r;
}
bool canWrite(const std::string& s) { return shape(s, 27, 0).complete && shape(s, 200, 0).complete; }
F width(const std::string& s, F size, F track) { Run r = shape(s, size, track); return std::max(0.0, r.right - r.left); }

/// Large text is lined up on the visible ink, not on the letter box.
void text(const std::string& s, F x, F y, F size, F track) {
  static hb_draw_funcs_t* pen = [] {
    auto* p = hb_draw_funcs_create();
    hb_draw_funcs_set_move_to_func(p, [](hb_draw_funcs_t*, void* c, hb_draw_state_t*, float x, float y, void*) { cairo_move_to((cairo_t*)c, x, y); }, nullptr, nullptr);
    hb_draw_funcs_set_line_to_func(p, [](hb_draw_funcs_t*, void* c, hb_draw_state_t*, float x, float y, void*) { cairo_line_to((cairo_t*)c, x, y); }, nullptr, nullptr);
    hb_draw_funcs_set_quadratic_to_func(p, [](hb_draw_funcs_t*, void* c, hb_draw_state_t* s, float cx, float cy, float x, float y, void*) {
      F u = s->current_x, v = s->current_y; cairo_curve_to((cairo_t*)c, u + (cx - u) * 2 / 3, v + (cy - v) * 2 / 3, x + (cx - x) * 2 / 3, y + (cy - y) * 2 / 3, x, y); }, nullptr, nullptr);
    hb_draw_funcs_set_cubic_to_func(p, [](hb_draw_funcs_t*, void* c, hb_draw_state_t*, float ax, float ay, float bx, float by, float x, float y, void*) { cairo_curve_to((cairo_t*)c, ax, ay, bx, by, x, y); }, nullptr, nullptr);
    hb_draw_funcs_set_close_path_func(p, [](hb_draw_funcs_t*, void* c, hb_draw_state_t*, void*) { cairo_close_path((cairo_t*)c); }, nullptr, nullptr);
    return p;
  }();
  Run r = shape(s, size, track); F x0 = x - (size > 60 && r.left < 1e9 ? r.left : 0);
  cairo_save(c); cairo_new_path(c);
  for (auto& g : r.glyphs) { cairo_matrix_t m; cairo_get_matrix(c, &m); cairo_translate(c, x0 + g.x, y + g.y); cairo_scale(c, g.scale, -g.scale); hb_font_draw_glyph(g.font, g.id, pen, c); cairo_set_matrix(c, &m); }
  cairo_set_source_rgb(c, (K >> 16 & 255) / 255.0, (K >> 8 & 255) / 255.0, (K & 255) / 255.0); cairo_set_fill_rule(c, CAIRO_FILL_RULE_WINDING);
  if (size < 60 && face->bolder > 0) { cairo_fill_preserve(c); cairo_set_line_width(c, size * face->bolder / 100); cairo_set_line_join(c, CAIRO_LINE_JOIN_ROUND); cairo_stroke(c); } else cairo_fill(c);
  cairo_restore(c);
}
