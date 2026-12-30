// draw <2027-01-31> <width> <height> <file.jpg> [--dark] [--nocount] [--noquote]   draws a day
// draw --plan <year>                                                               lists what every day gets
// Options: --font <file> (Nimbus Sans Regular), --texts <folder with quotes.txt and specials.txt>
#include "art.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <filesystem>

int main(int n, char** v) try {
  std::vector<std::string> a; std::string font = "/usr/share/fonts/gsfonts/NimbusSans-Regular.otf"; bool list = false;
  texts = (std::filesystem::read_symlink("/proc/self/exe").parent_path() / "texts");   // beside the program
  if (auto e = getenv("DAYCAL_FONT")) font = e;
  if (auto e = getenv("DAYCAL_TEXTS")) texts = e;
  for (int i = 1; i < n; i++) {
    std::string s = v[i]; auto next = [&]() -> std::string { if (++i >= n) { fprintf(stderr, "%s needs a value\n", s.c_str()); exit(2); } return v[i]; };
    if (s == "--font") font = next(); else if (s == "--texts") texts = next(); else if (s == "--plan") list = true;
    else if (s == "--dark") dark = true; else if (s == "--nocount") showCount = false; else if (s == "--noquote") showQuote = false;
    else if (s.starts_with("--")) { fprintf(stderr, "unknown option %s\n", s.c_str()); return 2; } else a.push_back(s);
  }
  if (list && a.size() == 1) {
    for (auto& d : plan(atoi(a[0].c_str()))) printf("%d|%s|%s|%s|%s|%d|%s|%d|%s|%s\n", d.doy, d.date().c_str(), d.wd.c_str(), d.scene.c_str(), d.pal.c_str(), d.layout, d.flip ? "flip" : "-", d.light, d.label.c_str(), d.quote.c_str());
    return 0;
  }
  F w = a.size() == 4 ? atoi(a[1].c_str()) : 0, h = a.size() == 4 ? atoi(a[2].c_str()) : 0;
  if (w < 1 || h < 1) { fprintf(stderr, "usage: draw <2027-01-31> <width> <height> <file.jpg> [--dark] [--nocount] [--noquote]\n       draw --plan <year>\n"); return 2; }
  if (!loadFace(font)) { fprintf(stderr, "cannot read the font %s (Arch package: gsfonts)\n", font.c_str()); return 1; }
  canvas(w, w / h);
  for (auto& d : plan(atoi(a[0].substr(0, 4).c_str()))) if (d.date() == a[0]) {
    if (!save(art(d), d.doy, a[3])) { fprintf(stderr, "could not write %s\n", a[3].c_str()); return 1; }
    return 0;
  }
  fprintf(stderr, "no such day: %s\n", a[0].c_str()); return 1;
} catch (const std::exception& e) { fprintf(stderr, "%s\n", e.what()); return 1; }
