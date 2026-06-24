#pragma once
#include <GL/glut.h>

// =====================================================
//  Globals.h
//  Shared data structures and shared global variables.
//  Every other file includes this so they're all looking
//  at the exact same planet array, camera state, etc.
// =====================================================

const float PI = 3.14159265f;
const int   NUM_PLANETS = 8;
const int   NUM_STARS   = 800;
const int   MAX_MOONS   = 5;
const int   MAX_DOTS    = 80;

struct Moon {
    const char* name;
    float orbitRadius;
    float orbitSpeed;
    float size;
    float r, g, b;
    float angle;
};

struct Planet {
    const char* name;
    float orbitRadius;
    float orbitSpeed;
    float spinSpeed;
    float size;
    float r, g, b;
    float orbitAngle;
    float spinAngle;
    bool  hasRing;
    float viewDistance;
    GLuint textureID;

    int  moonCount;
    Moon moons[MAX_MOONS];

    int   extraMoonCount;
    int   dotCount;
    float dotRadius[MAX_DOTS];
    float dotAngle[MAX_DOTS];
    float dotSpeed[MAX_DOTS];
};

// ---------- Shared global state (the actual variables live in Globals.cpp) ----------
extern Planet planets[NUM_PLANETS];
extern float starX[NUM_STARS], starY[NUM_STARS], starZ[NUM_STARS];

extern GLUquadric* quadric;
extern GLuint sunTexture;
extern GLuint ringTexture;

extern int selectedPlanet;

extern float camAngleY;
extern float camAngleX;
extern float camDistance;
extern float zoomAmount;

extern float camX, camY, camZ;
extern float lookX, lookY, lookZ;
extern float camTargetX, camTargetY, camTargetZ;
extern float lookTargetX, lookTargetY, lookTargetZ;