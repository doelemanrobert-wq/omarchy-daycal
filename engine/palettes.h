// The 24 palettes, King's Day orange, and the dark version of each.
#pragma once
#include <string>
#include <utility>
#include <vector>
using Duo = std::pair<int, int>;
struct Pal { std::string name; Duo bg; int ink; Duo a, b, c, n; int d, shade; bool light; };
const Pal& palette(const std::string& name);
extern const std::vector<std::string> seasons[12];   // the palettes of each month
Pal night(const Pal& q);
int mix(int a, int b, double t);
double contrast(int a, int b);
