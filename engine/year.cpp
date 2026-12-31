// Chooses every day: one smaller image (half), a pattern (a third) or one large image (the rest).
#include "year.h"
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <set>
#include <stdexcept>

using Texts = std::map<std::string, std::vector<std::string>>;
template <class V, class T> static bool has(const V& v, const T& x) { return std::find(v.begin(), v.end(), x) != v.end(); }
template <class T, class Test> static std::vector<T> keep(const std::vector<T>& v, Test test) { std::vector<T> o; for (auto& x : v) if (test(x)) o.push_back(x); return o; }

std::string texts;
std::string Day::date() const { char s[16]; snprintf(s, sizeof s, "%04d-%02d-%02d", y, m, d); return s; }
static std::vector<std::string> lines(const std::string& f) {
  std::ifstream in(texts + "/" + f); if (!in) throw std::runtime_error("cannot read " + texts + "/" + f);
  std::vector<std::string> o; for (std::string l; std::getline(in, l);) if (!l.empty()) o.push_back(l); return o;
}
static const Texts& read(const std::string& f) {
  static std::map<std::string, Texts> all; if (auto i = all.find(f); i != all.end()) return i->second;
  Texts o; std::string now; for (auto& l : lines(f)) if (l[0] == '#') now = l.substr(1); else o[now].push_back(l); return all[f] = o;
}
/// Quotes or facts per subject. Takes one that was not used yet this year; when a subject has none left it uses the general ones.
struct Bank {
  const Texts& full; Texts left;
  Bank(const std::string& f, const std::vector<std::string>& general) : full(read(f)), left(full) {
    std::vector<std::string> any; for (auto& k : general) if (auto i = full.find(k); i != full.end()) any.insert(any.end(), i->second.begin(), i->second.end());
    for (auto& k : general) left.erase(k); left["any"] = any;
  }
  std::string take(const std::string& s, RNG& g) {
    std::string k = "any"; if (auto i = left.find(s); i != left.end() && !i->second.empty()) k = s; else if (left["any"].empty()) { k = left.begin()->first; for (auto& [n, v] : left) if (v.size() > left[k].size()) k = n; }
    auto& v = left[k]; if (v.empty()) v = full.at(k); int n = g.i(int(v.size())); std::string o = v[n]; v.erase(v.begin() + n); return o;
  }
};
static const std::vector<std::string> generalQuotes = {"any", "cradle", "radio"}, generalFacts = {"any"};

struct Special { std::string scene; std::vector<int> pals; std::string label, quote, fact; };
static const std::map<std::string, Special>& specialDays() {
  static const std::map<std::string, Special> all = [] {
    std::map<std::string, Special> o;
    for (auto& l : lines("specials.txt")) {
      std::vector<std::string> p(1); for (char ch : l) if (ch == '|') p.emplace_back(); else p.back() += ch;
      if (p.size() < 6) throw std::runtime_error("specials.txt: " + l);
      Special s{p[1], {}, p[3], p[4], p[5]}; std::string n; for (char ch : p[2] + " ") if (ch != ' ') n += ch; else { for (size_t i = 0; i < pals.size(); i++) if (pals[i].name == n) s.pals.push_back(int(i)); n.clear(); }
      o[p[0]] = s;
    }
    o["2027-01-01"] = o.at("01-01"); o["2027-03-20"] = o.at("spring"); return o;
  }();
  return all;
}
std::vector<std::string> everyText() {
  std::vector<std::string> o; for (auto* f : {"quotes.txt", "facts.txt"}) for (auto& [k, v] : read(f)) o.insert(o.end(), v.begin(), v.end());
  for (auto& [k, s] : specialDays()) { o.push_back(s.quote); o.push_back(s.fact); o.push_back(s.label); } return o;
}

std::string subject(const std::string& s) { auto i = patterns().find(s); return i == patterns().end() ? s : i->second.quotes; }
static const std::vector<std::string>& scenes(Kind k) {
  // drawings that only belong to a special day
  static const std::set<std::string> only = {"heart", "pi", "egg", "odd", "crown", "candle", "birds", "shapes", "less", "bigsun", "half", "ladder", "leaves", "pumpkin", "lantern", "letterS", "longnight", "star", "tree", "gift", "fireworks", "equinox"};
  static std::vector<std::string> small, pattern, large;
  if (small.empty()) { for (auto& [n, f] : figures()) if (!only.count(n)) { if (n != "owl") small.push_back(n); if (f.big) large.push_back(n); } for (auto& [n, p] : patterns()) pattern.push_back(n); }
  return k == Kind::small ? small : k == Kind::pattern ? pattern : large;
}

std::vector<Day> plan(int year, uint64_t mac) {
  Year info{year}; RNG g(mac * 1000003 + uint64_t(year)); Bank quotes("quotes.txt", generalQuotes), facts("facts.txt", generalFacts); auto names = info.specials();
  static const char* weekdays[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"}, *months[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
  std::vector<Day> days; std::map<int, const Special*> special; std::map<int, int> theirs; std::map<int, std::string> known;   // special days choose their colors first, so the days around them can avoid those
  for (int m = 1, i = 0; m <= 12; m++) for (int d = 1, n = m == 2 ? info.total() - 337 : 30 + (m + m / 8) % 2; d <= n; d++, i++) {
    Day x; x.y = year; x.m = m; x.d = d; x.doy = i + 1; x.total = info.total(); x.wd = weekdays[info.weekday(m, d) - 1]; x.mon = months[m - 1]; days.push_back(x);
    auto k = names.find(key(m, d)); if (k == names.end()) continue; auto s = specialDays().find(k->second); if (s == specialDays().end()) continue;
    const Special& sp = s->second; special[i] = &sp; auto free = keep(sp.pals, [&](int p) { for (int b = 1; b <= 4; b++) if (theirs.count(i - b) && theirs[i - b] == p) return false; return true; }); theirs[i] = g.pick(free.empty() ? sp.pals : free);
    if (!sp.fact.empty()) known[i] = sp.fact; else if (facts.full.count(sp.scene)) known[i] = facts.take(sp.scene, g);
  }
  std::map<std::string, int> last; std::map<int, int> palLast; std::vector<Day> o; int count = int(days.size());
  auto light = [](int p) { return lum(pals[p].bg) > 0.3; };
  for (int i = 0; i < count; i++) {
    Day x = days[i]; const Special* sp = special.count(i) ? special[i] : nullptr;
    // never the same kind three days in a row, and large ones stay apart
    int n = g.i(20); x.kind = n < 11 ? Kind::small : n < 16 ? Kind::pattern : Kind::large;
    if (x.kind == Kind::large) for (int b = 1; b <= 3 && b <= i; b++) if (o[i - b].kind == Kind::large) { x.kind = n % 2 == 0 ? Kind::pattern : Kind::small; break; }
    auto thrice = [&](Kind k) { return (i > 1 && o[i - 1].kind == k && o[i - 2].kind == k) || (k == Kind::small && special.count(i + 1) && ((i > 0 && o[i - 1].kind == Kind::small) || special.count(i + 2))); };
    if (thrice(x.kind)) { x.kind = x.kind == Kind::small ? Kind::pattern : Kind::small; if (thrice(x.kind)) x.kind = Kind::large; } if (sp) x.kind = Kind::small;
    if (sp) {
      x.scene = sp->scene; x.label = sp->label; x.quote = sp->quote; x.special = true;
      for (size_t p; (p = x.quote.find("{total}")) != std::string::npos;) x.quote.replace(p, 7, std::to_string(x.total)); x.fact = known.count(i) ? known[i] : x.quote;
    } else {
      std::set<std::string> coming; for (int b = 1; b <= 21; b++) if (special.count(i + b)) coming.insert(subject(special[i + b]->scene)); std::vector<std::string> ok;
      for (int gap = 21; ok.empty(); gap -= 3) ok = keep(scenes(x.kind), [&](const std::string& s) { auto q = last.find(subject(s)); return i - (q == last.end() ? -99 : q->second) > gap && !coming.count(subject(s)); });
      x.scene = g.pick(ok); x.quote = quotes.take(subject(x.scene), g); x.fact = facts.take(subject(x.scene), g);
    }
    last[subject(x.scene)] = i; bool was = i > 0 && light(o[i - 1].pal); std::vector<int> free, want;
    for (int p = 0; p < int(pals.size()); p++) { bool soon = false; for (int b = 1; b <= 5; b++) soon |= theirs.count(i + b) && theirs[i + b] == p; if (i - (palLast.count(p) ? palLast[p] : -99) > 6 && !soon) { free.push_back(p); if (light(p) != was) want.push_back(p); } }
    if (theirs.count(i)) x.pal = theirs[i]; else { bool any = want.empty() || g.i(4) == 0; x.pal = g.pick(any ? free : want); } palLast[x.pal] = i;
    x.turn = g.i(6); x.layout = g.i(4); if (i > 0 && o[i - 1].layout == x.layout) x.layout = (x.layout + 1 + g.i(3)) % 4; x.flip = g.i(5) < 2; x.coin = g.i(2) == 0; x.seed = g.next(); o.push_back(x);
  }
  return o;
}

Day remake(const std::vector<Day>& year, int i, uint64_t mac, int n) {
  Day x = year[i]; std::vector<Day> seen = {x}; if (n < 1) return x;
  std::set<std::string> near, used; for (int b = std::max(0, i - 7); b <= std::min(int(year.size()) - 1, i + 7); b++) near.insert(subject(year[b].scene)); for (auto& d : year) { used.insert(d.quote); used.insert(d.fact); }
  for (int v = 1; v <= n; v++) {
    RNG g(mac * 7368787 + uint64_t(x.y * 1000 + i) * 104729 + uint64_t(v)); Day was = x;
    auto choose = [&](const Texts& b, std::string Day::*what) {
      std::vector<std::string> own, all; if (auto q = b.find(subject(x.scene)); q != b.end()) own = q->second; all = own; all.insert(all.end(), b.at("any").begin(), b.at("any").end());
      auto old = [&](const std::string& s) { return std::any_of(seen.begin(), seen.end(), [&](const Day& d) { return d.*what == s; }); }; auto fresh = [&](const std::string& s) { return !used.count(s) && !old(s); };
      for (auto& c : {keep(own, fresh), keep(all, fresh), keep(all, [&](const std::string& s) { return !old(s); }), all}) if (!c.empty()) return g.pick(c); return was.quote; };
    x.layout = (was.layout + 1 + g.i(3)) % 4; x.flip = g.i(2) == 0; x.turn = (was.turn + 1 + g.i(5)) % 6; x.coin = !x.coin; x.seed = g.next(); int k = g.i(20); x.kind = k < 10 ? Kind::small : k < 17 ? Kind::pattern : Kind::large;
    std::set<std::string> recent; for (size_t b = seen.size() > 12 ? seen.size() - 12 : 0; b < seen.size(); b++) recent.insert(subject(seen[b].scene)); std::set<int> colors; for (size_t b = seen.size() > 5 ? seen.size() - 5 : 0; b < seen.size(); b++) colors.insert(seen[b].pal);
    auto& all = scenes(x.kind); auto fresh = keep(all, [&](const std::string& s) { return !recent.count(subject(s)); }), best = keep(fresh, [&](const std::string& s) { return !near.count(subject(s)); });
    x.scene = g.pick(!best.empty() ? best : !fresh.empty() ? fresh : keep(all, [&](const std::string& s) { return s != was.scene; }));
    std::vector<int> p; for (int q = 0; q < int(pals.size()); q++) if (!colors.count(q)) p.push_back(q); x.pal = g.pick(p);
    x.quote = choose(read("quotes.txt"), &Day::quote); x.fact = choose(read("facts.txt"), &Day::fact); seen.push_back(x);
  }
  return x;
}
