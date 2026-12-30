// Plans the year: which scene, colors, quote and layout each day gets. The same on every computer.
#pragma once
#include <cstdint>
#include <set>
#include <string>
#include <vector>

struct RNG {                                      // xorshift64, exactly as on the Mac
  uint64_t s;
  uint64_t next() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s; }
  double u() { return double(next() % 100000) / 100000; }
  double r(double a, double b) { return a + (b - a) * u(); }
  int i(int n) { return int((next() >> 7) % uint64_t(n)); }
};
struct Day {
  int yr = 2027, total = 365; long seed = 0;
  int m = 1, d = 1, doy = 1;
  std::string wd, mon, scene, pal, label, quote;
  int layout = 0; bool flip = false; int light = 0;
  std::string date() const;                       // 2027-01-31
};
extern std::string texts;                         // the folder with quotes.txt and specials.txt
std::vector<Day> plan(int year);                  // throws if the texts cannot be read
extern const std::set<std::string> bands, noFlip, ownLight;
