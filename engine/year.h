// The random year of this computer, and the wallpaper of each day.
#pragma once
#include "art.h"

struct Year {                                     // finds the special days of any year (Dutch calendar and time)
  int y;
  int total() const { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0 ? 366 : 365; }
  int weekday(int m, int d) const;                // 1 is Sunday, 7 is Saturday
  std::pair<int, int> easter() const;
  std::string season(int i) const;                // the date a season starts: 0 spring ... 3 winter
  std::map<std::string, std::string> specials() const;   // date -> name used in specials.txt
};
std::string key(int m, int d);                    // "03-20"

enum class Kind { small, pattern, large };
struct Day {
  int y, m, d, doy, total; std::string wd, mon;
  Kind kind = Kind::small; std::string scene; int pal = 0, turn = 0; std::string label, quote, fact; bool coin = false, special = false; int layout = 0; bool flip = false; uint64_t seed = 0;
  std::string date() const;
};
extern std::string texts;                         // the folder with quotes.txt, facts.txt and specials.txt
std::vector<std::string> everyText();
std::string subject(const std::string& scene);
/// `mac` is the random number this computer made for itself; the same number always gives the same year.
std::vector<Day> plan(int year, uint64_t mac);
/// Day `i` made anew `n` times. Everything changes, also on a special day; only its name stays.
Day remake(const std::vector<Day>& year, int i, uint64_t mac, int n);

enum class Words { quotes, facts, both, none };
extern Words words;
extern bool showDay, showDate, showCount;
std::vector<std::string> wrap(const std::string& s);
/// The finished drawing; the caller destroys it.
cairo_surface_t* compose(const Day& t, int width, int height);
