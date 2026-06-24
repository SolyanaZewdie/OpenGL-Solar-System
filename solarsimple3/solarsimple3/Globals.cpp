#include "Globals.h"

// =====================================================
//  Globals.cpp
//  This is the ONE place every shared variable is actually
//  defined. Every other file just declares "extern" and reads
//  these same variables - no duplicate copies anywhere.
// =====================================================

Planet planets[NUM_PLANETS];
float starX[NUM_STARS], starY[NUM_STARS], starZ[NUM_STARS];

GLUquadric* quadric = nullptr;
GLuint sunTexture  = 0;
GLuint ringTexture = 0;

int selectedPlanet = -1;

// Lowered from 32 to 18 degrees. A flatter view angle means the
// orbit rings no longer dip down in front of the Sun's disk - see
// the comment above drawOrbitCircle() in Draw.cpp for why that
// was happening.
float camAngleY   = 0.0f;
float camAngleX   = 18.0f;
float camDistance = 48.0f;
float zoomAmount  = 1.0f;

float camX, camY, camZ;
float lookX, lookY, lookZ;
float camTargetX, camTargetY, camTargetZ;
float lookTargetX, lookTargetY, lookTargetZ;