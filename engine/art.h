// The drawings, the patterns and the full-screen scenes. Each has a name, which quotes.txt, facts.txt and specials.txt use too.
#pragma once
#include "kit.h"

struct Figure { std::function<void(RNG&)> draw; bool ground = false, big = false; };   // ground: may stand on the lower edge; big: works as a large image
const std::map<std::string, Figure>& figures();
/// Fills a block of whole cells.
struct Pattern { std::string quotes; std::vector<F> sizes; std::function<void(int cols, int rows, F s, RNG& g)> draw; };
const std::map<std::string, Pattern>& patterns();
Pattern motif(const std::string& name, F scale, std::vector<F> sizes = {270});
void full(const std::string& name, RNG& g);       // the subject as a scene that fills the screen

void burst(F x, F y, F r, int n, int h, int tip);
void leaf(F x, F y, F s, F turn, int h);
void crescent(F x, F y, F r, int h);
void star(F x, F y, F r, int h, int points = 4, F waist = 0.32);
