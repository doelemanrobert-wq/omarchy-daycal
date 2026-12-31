// draw <2027-01-31> <width> <height> <file.png> --mac <number> [options]   draws a day
//   --dark --noday --nodate --nocount --words quotes|facts|both|none --font "Lora" --again <times shuffled>
// draw --plan <year> --mac <number>     lists what every day gets
// draw --check <number>                 draws a whole random year, small, in every shape, and checks the letters in every font
#include "year.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <filesystem>

static int check(uint64_t mac) {
  int bad = 0, drawn = 0;
  for (auto& f : faces) { face = &f; for (auto& s : everyText()) { if (!canWrite(s)) { printf("%s lacks a letter: %s\n", f.name.c_str(), s.c_str()); bad++; } for (auto& l : wrap(s)) if (width(l, 27, 0) > 760) { printf("too wide in %s: %s\n", f.name.c_str(), l.c_str()); bad++; } } }
  int year = 2026 + int(mac % 40), n = 0; auto p = plan(year, mac); const int shapes[6][2] = {{96, 40}, {96, 27}, {96, 54}, {96, 60}, {96, 62}, {95, 76}};
  for (auto& q : shapes) { for (size_t i = 0; i < p.size(); i++, n++) {
    Day d = i % 3 == 0 ? remake(p, int(i), mac, 1 + int(i % 5)) : p[i]; int hide = n % 7; dark = n % 2; face = &faces[n % faces.size()]; words = Words(n / 2 % 4); showDate = hide > 1; showDay = hide != 0 && hide != 3; showCount = hide != 0 && hide != 4;
    cairo_surface_destroy(compose(d, q[0], q[1])); drawn++; } }
  printf("%d, number %llu: %d drawings, %d problems\n", year, (unsigned long long)mac, drawn, bad); return bad > 0;
}

int main(int n, char** v) try {
  std::vector<std::string> a; std::string mode; uint64_t mac = 1; int again = 0; namespace fs = std::filesystem; std::error_code none;
  auto here = fs::read_symlink("/proc/self/exe", none).parent_path(); if (none) here = fs::absolute(v[0]).parent_path(); texts = here / "texts"; fontFolder = here / "fonts";   // beside the program
  if (auto e = getenv("DAYCAL_FONT")) faces[0].file = e;
  if (auto e = getenv("DAYCAL_HOME")) { texts = std::string(e) + "/texts"; fontFolder = std::string(e) + "/fonts"; }
  auto wrong = [](const std::string& s) { fprintf(stderr, "%s\nusage: draw <2027-01-31> <width> <height> <file.png> --mac <number> [--dark] [--noday] [--nodate] [--nocount] [--words quotes|facts|both|none] [--font <name>] [--again <n>]\n", s.c_str()); exit(2); };
  for (int i = 1; i < n; i++) {
    std::string s = v[i]; auto next = [&]() -> std::string { if (++i >= n) wrong(s + " needs a value"); return v[i]; };
    if (s == "--mac") mac = strtoull(next().c_str(), nullptr, 0); else if (s == "--again") again = std::clamp(atoi(next().c_str()), 0, 1000);
    else if (s == "--dark") dark = true; else if (s == "--noday") showDay = false; else if (s == "--nodate") showDate = false; else if (s == "--nocount") showCount = false;
    else if (s == "--words") { auto w = next(); static const std::vector<std::string> all = {"quotes", "facts", "both", "none"}; auto k = std::find(all.begin(), all.end(), w); if (k == all.end()) wrong("unknown words: " + w); words = Words(k - all.begin()); }
    else if (s == "--font") { auto w = next(); auto k = std::find_if(faces.begin(), faces.end(), [&](const Face& f) { return f.name == w; }); if (k == faces.end()) wrong("unknown font: " + w); face = &*k; }
    else if (s == "--plan" || s == "--check") mode = s; else if (s.starts_with("--")) wrong("unknown option " + s); else a.push_back(s);
  }
  if (mode == "--check" && a.size() == 1) return check(strtoull(a[0].c_str(), nullptr, 0));
  if (mode == "--plan" && a.size() == 1) {
    auto p = plan(atoi(a[0].c_str()), mac);
    for (size_t i = 0; i < p.size(); i++) { Day d = remake(p, int(i), mac, again); printf("%d|%d-%d|%s|%s|%s|%d|%s|%s|%s\n", d.doy, d.m, d.d, of({"small", "pattern", "large"}, int(d.kind)), d.scene.c_str(), pals[d.pal].name.c_str(), d.layout, d.flip ? "true" : "false", d.quote.c_str(), d.fact.c_str()); }
    return 0;
  }
  int w = a.size() == 4 ? atoi(a[1].c_str()) : 0, h = a.size() == 4 ? atoi(a[2].c_str()) : 0; if (w < 1 || h < 1 || w > 16384 || h > 16384) wrong("");
  auto p = plan(atoi(a[0].substr(0, 4).c_str()), mac);
  for (size_t i = 0; i < p.size(); i++) if (p[i].date() == a[0]) {
    auto* s = compose(remake(p, int(i), mac, again), w, h); auto status = cairo_surface_write_to_png(s, a[3].c_str()); cairo_surface_destroy(s);
    if (status != CAIRO_STATUS_SUCCESS) { fprintf(stderr, "could not write %s: %s\n", a[3].c_str(), cairo_status_to_string(status)); return 1; } return 0;
  }
  fprintf(stderr, "no such day: %s\n", a[0].c_str()); return 1;
} catch (const std::exception& e) { fprintf(stderr, "%s\n", e.what()); return 1; }
