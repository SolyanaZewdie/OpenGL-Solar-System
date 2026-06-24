#pragma once
#include "Globals.h"

// =====================================================
//  Draw.h
//  Everything that actually draws something to the screen.
// =====================================================

void drawStars();
void drawSun();
void drawOrbitCircle(float radius, bool highlighted);
void drawMoonOrbitCircle(float radius);
void drawRing(float innerRadius, float outerRadius);
void drawMoonDust(Planet &p);
void drawPlanetAndMoons(int index);
void drawHUD();