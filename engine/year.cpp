// Follows plan() in engine/year.swift of the Mac app and ../../engine/calendar.swift. Do not change the order
// in which random numbers are used: one more or one less changes every day after it.
#include "year.h"
#include "palettes.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <map>
#include <optional>
#include <stdexcept>
using std::string, std::vector, std::map;

string texts = ".";
const std::set<string> bands{"waves", "hill", "phases", "window", "skyline"};
const std::set<string> noFlip{"midnight", "letterS", "pi", "half", "radio", "clock"};
const std::set<string> ownLight{"pumpkin", "lamps", "candle", "lantern", "star", "fireworks", "longnight", "bigsun"};

static string key(int m, int d) { char b[16]; snprintf(b, sizeof b, "%02d-%02d", m, d); return b; }
string Day::date() const { return std::to_string(yr) + "-" + key(m, d); }

// ---------- the special days of any year (Dutch calendar and time) ----------
static int weekday(int y, int m, int d) {         // 1 is Sunday, 7 is Saturday
  using namespace std::chrono;
  return int(std::chrono::weekday(sys_days(year(y) / m / d)).c_encoding()) + 1;
}
static int nth(int y, int n, int wd, int m) { return 1 + (wd - weekday(y, m, 1) + 7) % 7 + (n - 1) * 7; }
static int lastSunday(int y, int m) { return 31 - (weekday(y, m, 31) - 1); }
static std::pair<int, int> easter(int y) {
  int a = y % 19, b = y / 100, c = y % 100, h = (19 * a + b - b / 4 - (b - (b + 8) / 25 + 1) / 3 + 15) % 30, l = (32 + 2 * (b % 4) + 2 * (c / 4) - h - c % 4) % 7,
      k = (a + 11 * h + 22 * l) / 451, n = h + l - 7 * k + 114;
  return {n / 31, n % 31 + 1};
}
// Meeus, Astronomical Algorithms, chapter 27; good to about a minute. 0 spring ... 3 winter.
static string seasonKey(int y, int i) {
  static const double q[4][5] = {{2451623.80984, 365242.37404, 0.05169, -0.00411, -0.00057}, {2451716.56767, 365241.62603, 0.00325, 0.00888, -0.00030},
    {2451810.21715, 365242.01767, -0.11575, 0.00337, 0.00078}, {2451900.05952, 365242.74049, -0.06223, -0.00823, 0.00032}};
  static const double s[][3] = {{485, 324.96, 1934.136}, {203, 337.23, 32964.467}, {199, 342.08, 20.186}, {182, 27.85, 445267.112}, {156, 73.14, 45036.886}, {136, 171.52, 22518.443},
    {77, 222.54, 65928.934}, {74, 296.72, 3034.906}, {70, 243.58, 9037.513}, {58, 119.81, 33718.147}, {52, 297.17, 150.678}, {50, 21.02, 2281.226}, {45, 247.54, 29929.562}, {44, 325.15, 31555.956},
    {29, 60.93, 4443.417}, {18, 155.12, 67555.328}, {17, 288.79, 4562.452}, {16, 198.04, 62894.029}, {14, 199.76, 31436.921}, {12, 95.39, 14577.848}, {12, 287.11, 31931.756}, {12, 320.81, 34777.259}, {9, 227.73, 1222.114}, {8, 15.45, 16859.074}};
  double t = double(y - 2000) / 1000, j0 = 0, rad = M_PI / 180, sum = 0;
  for (int k = 4; k >= 0; k--) j0 = j0 * t + q[i][k];
  double T = (j0 - 2451545) / 36525, w = (35999.373 * T - 2.47) * rad, dl = 1 + 0.0334 * cos(w) + 0.0007 * cos(2 * w);
  for (auto& e : s) sum += e[0] * cos((e[1] + e[2] * T) * rad);
  double unix = (j0 + 0.00001 * sum / dl - 2440587.5) * 86400 - 70;
  unix += (i == 1 || i == 2 ? 2 : 1) * 3600;      // Dutch time: spring starts before summer time does, winter after it
  using namespace std::chrono;
  year_month_day d{sys_days(days(long(std::floor(unix / 86400))))};
  return key(int(unsigned(d.month())), int(unsigned(d.day())));
}
/// date -> name of the special day, as used in specials.txt. Later lines win when two fall on one date.
static map<string, string> specials(int y, int total) {
  map<string, string> o; auto e = easter(y);
  for (int m = 1; m <= 12; m++) if (weekday(y, m, 13) == 6) { string n = "friday13-" + std::to_string(o.size() % 3); o[key(m, 13)] = n; }
  for (const char* k : {"02-14", "03-14", "04-01", "04-12", "05-18", "05-20", "07-20", "10-04", "11-11"}) o[k] = k;
  o[key(1, nth(y, 3, 2, 1))] = "bluemonday";
  const char* names[] = {"spring", "summer", "autumn", "winter"}; for (int i = 0; i < 4; i++) o[seasonKey(y, i)] = names[i];
  if (total == 365) o["07-02"] = "half"; else o["07-01"] = "half-leap";
  o[key(5, nth(y, 2, 1, 5))] = "mothersday"; o[key(6, nth(y, 3, 1, 6))] = "fathersday";
  o[weekday(y, 4, 27) == 1 ? "04-26" : "04-27"] = "kingsday";
  o[key(e.first, e.second)] = e.first == 3 && e.second == lastSunday(y, 3) ? "easter-clock" : "easter";
  o["10-31"] = lastSunday(y, 10) == 31 ? "halloween-clock" : "halloween";
  for (const char* k : {"01-01", "05-04", "05-05", "12-05", "12-24", "12-25", "12-26", "12-31"}) o[k] = k;
  if (y == 2027) for (const char* k : {"01-01", "03-20", "09-13"}) o[k] = string("2027-") + k;   // the three designs that were approved first
  return o;
}

// ---------- the plan ----------
static vector<string> lines(const string& name) {
  std::ifstream f(texts + "/" + name); if (!f) throw std::runtime_error("cannot read " + texts + "/" + name);
  vector<string> o; string l; while (std::getline(f, l)) if (!l.empty()) o.push_back(l);
  return o;
}
static vector<string> split(const string& s, char by) {
  vector<string> o; size_t a = 0; for (;;) { size_t b = s.find(by, a); o.push_back(s.substr(a, b - a)); if (b == s.npos) return o; a = b + 1; }
}
template <class T, class Fn> static vector<T> keep(const vector<T>& v, Fn f) { vector<T> o; std::copy_if(v.begin(), v.end(), std::back_inserter(o), f); return o; }

/// the last days of 2026, when it all started
static vector<Day> eve() {
  auto d = [](int day, const char* wd, const char* scene, const char* pal, const char* label, const char* quote, int layout, bool flip, int light) {
    Day x; x.yr = 2026; x.m = 12; x.d = day; x.doy = 334 + day; x.wd = wd; x.mon = "December"; x.scene = scene; x.pal = pal; x.label = label; x.quote = quote; x.layout = layout; x.flip = flip; x.light = light; return x; };
  return {d(29, "Tuesday", "hill", "petrol", "", "Nearly there. It is all downhill from here.", 0, false, 2),
          d(30, "Wednesday", "record", "vermilion", "", "Last song of the album. Turn it up.", 1, true, 5),
          d(31, "Thursday", "midnight", "cobalt", "New Year's Eve", "Two minutes to go. Find your glass.", 2, false, 5)};
}

vector<Day> plan(int year) {
  static const char* wds[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
  static const char* mons[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
  const int total = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0) ? 366 : 365;
  vector<Day> days(total);
  std::chrono::sys_days start = std::chrono::year(year) / 1 / 1;
  for (int i = 0; i < total; i++) {
    std::chrono::year_month_day t{start + std::chrono::days(i)}; Day& d = days[i];
    d.yr = year; d.total = total; d.seed = long(year - 2027) * 104729; d.m = int(unsigned(t.month())); d.d = int(unsigned(t.day())); d.doy = i + 1;
    d.wd = wds[weekday(year, d.m, d.d) - 1]; d.mon = mons[d.m - 1];
  }
  map<string, vector<string>> bank; vector<string> order; string cur;
  for (auto& l : lines("quotes.txt")) if (l[0] == '#') { cur = l.substr(1); order.push_back(cur); } else bank[cur].push_back(l);
  const auto full = bank;
  map<string, vector<string>> spec; for (auto& l : lines("specials.txt")) { auto f = split(l, '|'); if (f.size() < 5) throw std::runtime_error("specials.txt: " + l); spec[f[0]] = f; }
  const auto named = specials(year, total);
  for (auto& d : days) if (auto n = named.find(key(d.m, d.d)); n != named.end()) if (auto f = spec.find(n->second); f != spec.end()) {
    auto& v = f->second; d.scene = v[1]; d.pal = v[2]; d.label = v[3]; d.quote = v[4];
    for (size_t at; (at = d.quote.find("{total}")) != string::npos;) d.quote.replace(at, 7, std::to_string(total));
  }

  RNG r{uint64_t(20270101 + int64_t(year - 2027) * 7368787)};
  map<string, int> last, palLast; std::set<string> combo; int prevLayout = -1; bool prevFlip = false;
  auto since = [](const map<string, int>& m, const string& k, int i) { auto f = m.find(k); return i - (f == m.end() ? -99 : f->second); };
  for (int i = 0; i < total; i++) {
    Day& day = days[i];
    if (day.scene.empty()) {
      // most quotes left first, never within 20 days of the last or next use
      auto twoBands = [&](const string& s) { return bands.count(s) && i > 0 && bands.count(days[i - 1].scene); };
      auto ok = keep(order, [&](const string& s) {
        if (bank[s].empty() || since(last, s, i) <= 20 || twoBands(s)) return false;
        for (int k = 1; k <= 12; k++) if (i + k < total && days[i + k].scene == s) return false;
        return true; });
      if (ok.empty()) {
        ok = keep(order, [&](const string& s) { return since(last, s, i) > 12 && !twoBands(s); });
        for (auto& s : ok) if (bank[s].empty()) bank[s] = full.at(s);
      }
      size_t most = 0; for (auto& s : ok) most = std::max(most, bank[s].size());
      auto best = keep(ok, [&](const string& s) { return bank[s].size() >= most; });
      day.scene = best[r.i(int(best.size()))];
      auto& b = bank[day.scene]; int q = r.i(int(b.size())); day.quote = b[q]; b.erase(b.begin() + q);
    }
    const string s = day.scene; last[s] = i;
    if (day.pal.empty() && !s.starts_with("approved")) {
      const auto& set = seasons[day.m - 1]; string next = i + 1 < total ? days[i + 1].pal : "";
      std::optional<bool> before; if (i > 0 && !days[i - 1].pal.empty()) before = palette(days[i - 1].pal).light;
      auto f = keep(set, [&](const string& k) { return since(palLast, k, i) > 4 && k != next && !combo.count(s + k); });
      auto use = f.empty() ? keep(set, [&](const string& k) { return since(palLast, k, i) > 2; }) : f;
      auto want = keep(use, [&](const string& k) { return !before || palette(k).light != *before; });
      const auto& z = want.empty() || r.u() < 0.25 ? use : want; day.pal = z[r.i(int(z.size()))];
    }
    palLast[day.pal] = i; combo.insert(s + day.pal);
    int l = r.i(4); while (l == prevLayout) l = r.i(4);
    prevLayout = day.layout = l;
    prevFlip = noFlip.count(s) || bands.count(s) ? false : (r.u() < 0.7 ? !prevFlip : prevFlip); day.flip = prevFlip;
    day.light = r.i(6);
  }
  if (year == 2026) { auto e = eve(); std::copy(e.begin(), e.end(), days.begin() + 362); }
  return days;
}
