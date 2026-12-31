#include "year.h"
#include <cstdio>
#include <ctime>

std::string key(int m, int d) { char s[16]; snprintf(s, sizeof s, "%02d-%02d", m, d); return s; }
static long days(int y, int m, int d) { y -= m <= 2; long e = (y >= 0 ? y : y - 399) / 400, o = y - e * 400, n = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1; return e * 146097 + o * 365 + o / 4 - o / 100 + n - 719468; }   // since 1970
int Year::weekday(int m, int d) const { return int((days(y, m, d) + 4) % 7 + 7) % 7 + 1; }
static int nth(const Year& y, int n, int wd, int m) { return 1 + (wd - y.weekday(m, 1) + 7) % 7 + (n - 1) * 7; }
static int lastSunday(const Year& y, int m) { return 31 - (y.weekday(m, 31) - 1); }   // for months of 31 days
std::pair<int, int> Year::easter() const {
  int a = y % 19, b = y / 100, c = y % 100, h = (19 * a + b - b / 4 - (b - (b + 8) / 25 + 1) / 3 + 15) % 30, l = (32 + 2 * (b % 4) + 2 * (c / 4) - h - c % 4) % 7, k = (a + 11 * h + 22 * l) / 451, n = h + l - 7 * k + 114;
  return {n / 31, n % 31 + 1};
}
/// Meeus, Astronomical Algorithms, chapter 27; good to about a minute.
std::string Year::season(int i) const {
  F t = (y - 2000) / 1000.0;
  static const F q[4][5] = {{2451623.80984, 365242.37404, 0.05169, -0.00411, -0.00057}, {2451716.56767, 365241.62603, 0.00325, 0.00888, -0.00030}, {2451810.21715, 365242.01767, -0.11575, 0.00337, 0.00078}, {2451900.05952, 365242.74049, -0.06223, -0.00823, 0.00032}};
  F j = 0; for (int k = 4; k >= 0; k--) j = j * t + q[i][k];
  F T = (j - 2451545) / 36525, w = (35999.373 * T - 2.47) * PI / 180, dl = 1 + 0.0334 * cos(w) + 0.0007 * cos(2 * w), sum = 0;
  static const F s[24][3] = {{485, 324.96, 1934.136}, {203, 337.23, 32964.467}, {199, 342.08, 20.186}, {182, 27.85, 445267.112}, {156, 73.14, 45036.886}, {136, 171.52, 22518.443}, {77, 222.54, 65928.934}, {74, 296.72, 3034.906}, {70, 243.58, 9037.513}, {58, 119.81, 33718.147}, {52, 297.17, 150.678}, {50, 21.02, 2281.226},
    {45, 247.54, 29929.562}, {44, 325.15, 31555.956}, {29, 60.93, 4443.417}, {18, 155.12, 67555.328}, {17, 288.79, 4562.452}, {16, 198.04, 62894.029}, {14, 199.76, 31436.921}, {12, 95.39, 14577.848}, {12, 287.11, 31931.756}, {12, 320.81, 34777.259}, {9, 227.73, 1222.114}, {8, 15.45, 16859.074}};
  for (auto& r : s) sum += r[0] * cos((r[1] + r[2] * T) * PI / 180);
  // Dutch time: spring starts before the clocks change in March and winter after October, so both are in winter time
  time_t at = time_t(std::floor((j + 0.00001 * sum / dl - 2440587.5) * 86400 - 70)) + (i == 1 || i == 2 ? 7200 : 3600); tm d; gmtime_r(&at, &d);
  return key(d.tm_mon + 1, d.tm_mday);
}
/// Later lines win when two fall on one date.
std::map<std::string, std::string> Year::specials() const {
  std::map<std::string, std::string> o; auto e = easter();
  for (int m = 1; m <= 12; m++) if (weekday(m, 13) == 6) { std::string n = "friday13-" + std::to_string(o.size() % 3); o[key(m, 13)] = n; }
  for (auto* k : {"02-14", "03-14", "04-01", "04-12", "05-18", "05-20", "07-20", "10-04", "11-11"}) o[k] = k;
  o[key(1, nth(*this, 3, 2, 1))] = "bluemonday"; for (int i = 0; i < 4; i++) o[season(i)] = of({"spring", "summer", "autumn", "winter"}, i);
  if (total() == 365) o["07-02"] = "half"; else o["07-01"] = "half-leap";
  o[key(5, nth(*this, 2, 1, 5))] = "mothersday"; o[key(6, nth(*this, 3, 1, 6))] = "fathersday";
  o[weekday(4, 27) == 1 ? "04-26" : "04-27"] = "kingsday"; o[key(e.first, e.second)] = e.first == 3 && e.second == lastSunday(*this, 3) ? "easter-clock" : "easter";
  o["10-31"] = lastSunday(*this, 10) == 31 ? "halloween-clock" : "halloween";
  for (auto* k : {"01-01", "05-04", "05-05", "12-05", "12-24", "12-25", "12-26", "12-31"}) o[k] = k;
  if (y == 2027) { o["01-01"] = "2027-01-01"; o["03-20"] = "2027-03-20"; o["09-13"] = "2027-09-13"; }
  return o;
}
