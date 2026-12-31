// DayCal's drawing kit: flat shapes on a flat ground. The Linux counterpart of kit.swift, palettes.swift and fonts.swift
// of the Mac app. Design units, y down; the short side is always at least 1080.
#pragma once
#include <cairo.h>
#include <cmath>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <map>
#include <string>
#include <vector>

using F = double;
using Fn = std::function<void()>;
constexpr F PI = 3.14159265358979323846;

/// The same random numbers as on the Mac, so the same settings give the same wallpaper.
/// Never use one twice in a single call: C++ may work out the arguments in any order.
struct RNG {
  uint64_t s;
  explicit RNG(uint64_t v);
  uint64_t next();
  int i(int n);                                   // with nothing to choose it gives 0
  F u();
  F f(F a, F b) { return a + (b - a) * u(); }
  template <class T> T pick(const std::vector<T>& a) { return a[i(int(a.size()))]; }
};

/// one item of a short list
template <class T> T of(std::initializer_list<T> l, int i) { return l.begin()[i]; }

struct P { F x, y; };
struct XYR { F x, y, r; };
struct XYH { F x, y; int h; };

// colors: ground G, ink K, three colors A B C and a neutral D
extern int G, K, A, B, C, D;
extern bool dark;
constexpr int cream = 0xF1E9DA, coal = 0x1B1A18;
struct Pal { std::string name; int bg, night, ink; std::vector<int> s; };
extern const std::vector<Pal> pals;
void use(const Pal& p, int turn);
int mix(int a, int b, F t);
F lum(int h);
F contrast(int a, int b);
inline int shade(int h) { return mix(h, coal, 0.22); }

// shapes; angles are in degrees and run clockwise on the screen: 0 is right, 270 is up
extern F W, H;
extern cairo_t* c;
struct Path {
  std::vector<std::function<void(cairo_t*)>> steps;
  Path& move(F x, F y); Path& to(F x, F y); Path& quad(F x, F y, F cx, F cy); Path& curve(F x, F y, F ax, F ay, F bx, F by);
  Path& arc(F x, F y, F r, F a, F b); Path& back(F x, F y, F r, F a, F b);   // back: the other way round
  Path& close(); Path& add(const Path& p);
  void trace(cairo_t* c) const;
};
Path box(F x, F y, F w, F h);
Path circ(F x, F y, F r);
Path oval(F x, F y, F a, F b);
Path poly(const std::vector<P>& p);
Path pie(F x, F y, F r, F a, F b);
Path rounded(F x, F y, F w, F h, F r);
void fill(const Path& p, int h, bool evenOdd = false);
void stroke(const Path& p, F w, int h, bool round = false);
void arc(F x, F y, F r, F a, F b, F w, int h, bool round = false);
void line(const std::vector<P>& p, F w, int h, bool round = false);
void inside(const Path& p, const Fn& f);
void at(F x, F y, F s, F turn, bool flip, const Fn& f);
inline void at(F x, F y, F s, F turn, const Fn& f) { at(x, y, s, turn, false, f); }
inline void at(F x, F y, F s, const Fn& f) { at(x, y, s, 0, false, f); }
inline void at(F x, F y, const Fn& f) { at(x, y, 1, 0, false, f); }
void lifted(const Path& p, int h);                // the only shadow in the system: one sheet lying on another

// type
struct Face {
  std::string name, file, small;                  // small: another file for the small text
  std::vector<std::pair<std::string, F>> big, text;   // settings of a variable font, for the large date and for the small text
  F scale = 1, smallScale = 1, track = -0.035, smallTrack = 0, bolder = 0, space = 0;   // bolder thickens small text, space widens the gap between words
};
extern std::vector<Face> faces;
extern const Face* face;
extern std::string fontFolder;
void text(const std::string& s, F x, F y, F size, F track = 0);
F width(const std::string& s, F size, F track);
bool canWrite(const std::string& s);              // false when the chosen font lacks a letter
