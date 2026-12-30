// What the scenes and the layout share. One picture is drawn at a time, so these are simply globals, as on the Mac.
#pragma once
#include "kit.h"
#include "palettes.h"
#include "year.h"

extern cairo_t* c;                                // current canvas
extern Pal p;                                     // current palette
extern RNG g;                                     // seeded per day
extern F mirror, alpha;                           // mirror: -1 while the art is flipped
extern int doy, yearDays; extern bool level;      // level: the seesaw on the first day of spring
extern F top, bot, zoom, slide;                   // the screen, in the coordinates of the scene being drawn

Layer art(const Day& d);                          // draws a day for the current canvas() and dark
Layer approved(const std::string& scene);
void drawScene(const std::string& name);          // throws if there is no such scene
