// Drawing kit, the Linux counterpart of engine/kit.swift of the Mac app and fit.swift.
// Design space 2560x1080, y down. S = 2 gives 5120x2160. See canvas() for other shapes.
#pragma once
#include <cairo.h>
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

using F = double;
struct Pt { F x, y; };
struct Color { F r, g, b, a; };
using Layer = std::shared_ptr<cairo_surface_t>;   // the whole canvas, 32-bit float per channel, sRGB
/// A shape. With a width it is a stroke of that width (a wire, a ring), otherwise it is filled.
struct Path {
  std::function<void(cairo_t*)> add; F width = 0; cairo_line_cap_t cap = CAIRO_LINE_CAP_ROUND;
  void operator()(cairo_t* c) const { add(c); }   // adds itself to the current path
};
struct Stop { F at; Color c; };

extern F W, H, S;
extern bool dark, showCount, showQuote;
void canvas(F pixels, F ratio);
inline F X() { return W - 2560; }                 // extra width (32:9)
inline F E() { return H - 1080; }                 // extra height (16:9, 16:10)
F grow(F most);
inline F capY() { return E() * 0.06; }
inline F textBottom() { return H - 88 - E() * 0.2; }
void spreadLight(cairo_t* x);

Color col(int hex, F a = 1);
void ink(cairo_t* c, Color k);
Layer layer(const std::function<void(cairo_t*)>& draw);
void put(cairo_t* c, const Layer& i);
Layer blur(const Layer& i, F sigma);              // sigma in design units
void fillPath(cairo_t* c, const Path& q);         // fills or strokes with the current color
Pt boundsMin(cairo_t* c, const Path& q, Pt& max); // the visible extent of a shape
/// The shadow a shape throws: dx, dy and sigma are in design units on the screen, whatever the scene's own scale.
void shadow(cairo_t* c, const Path& q, Color k, F dx, F dy, F sigma);
void lin(cairo_t* c, Pt a, Pt b, const std::vector<Stop>& s);

Path circ(F x, F y, F r);
Path box(F x, F y, F w, F h);
Path poly(std::vector<Pt> v);

// Type. Helvetica Neue is the original; a Face says how to set another font so it takes the same room.
struct Face {
  std::string file;
  F scale;                                        // makes the capitals as tall as Helvetica Neue's
  F big, small;                                   // extra letter spacing, in em
};
extern Face face;                                 // Nimbus Sans
bool loadFace(const std::string& file);
void text(cairo_t* c, const std::string& t, F x, F base, F size, Color k, F kern = 0);
/// Big type is lined up on the visible ink, not on the letter box.
void inkLeft(cairo_t* c, const std::string& t, F x, F base, F size, Color k, F kern);
void inkRight(cairo_t* c, const std::string& t, F x, F base, F size, Color k, F kern);
Pt inkSpan(const std::string& t, F size, F kern, bool big);   // left and right edge of the ink when drawn at 0

bool save(const Layer& i, int seed, const std::string& file);  // paper grain, then JPEG
