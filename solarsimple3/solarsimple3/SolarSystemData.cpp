#include "Globals.h"
#include "SolarSystemData.h"
#include "Texture.h"
#include <cstdlib>
#include <ctime>
#include <cmath>

// =====================================================
//  SolarSystemData.cpp
// =====================================================

static void makeMoonDust(int i, int howManyReal, float innerRadius, float outerRadius) {
    planets[i].extraMoonCount = howManyReal;

    int dotsToDraw = howManyReal;
    if (dotsToDraw > MAX_DOTS) dotsToDraw = MAX_DOTS;
    planets[i].dotCount = dotsToDraw;

    for (int d = 0; d < dotsToDraw; d++) {
        float t = (float)rand() / RAND_MAX;
        planets[i].dotRadius[d] = innerRadius + t * (outerRadius - innerRadius);
        planets[i].dotAngle[d]  = (float)(rand() % 360);
        planets[i].dotSpeed[d]  = 0.2f + (float)(rand() % 50) / 100.0f;
    }
}

void setupPlanets() {

    // ---- Mercury: no moons ----
    // Orbit radius bumped from 3.0 -> 3.8 to give it more clearance
    // from the Sun (radius 1.5), so its orbit guide line doesn't
    // visually cross the Sun's disk from an elevated camera angle.
    planets[0].name = "Mercury";
    planets[0].orbitRadius = 3.8f;  planets[0].orbitSpeed = 4.15f;
    planets[0].spinSpeed = 0.6f;    planets[0].size = 0.25f;
    planets[0].r = 0.65f; planets[0].g = 0.62f; planets[0].b = 0.58f;
    planets[0].orbitAngle = 0.0f;   planets[0].spinAngle = 0.0f;
    planets[0].hasRing = false;     planets[0].viewDistance = 2.0f;
    planets[0].moonCount = 0;       planets[0].extraMoonCount = 0; planets[0].dotCount = 0;

    // ---- Venus: no moons ----
    planets[1].name = "Venus";
    planets[1].orbitRadius = 5.2f;  planets[1].orbitSpeed = 1.62f;
    planets[1].spinSpeed = 0.3f;    planets[1].size = 0.35f;
    planets[1].r = 0.85f; planets[1].g = 0.7f; planets[1].b = 0.4f;
    planets[1].orbitAngle = 0.0f;   planets[1].spinAngle = 0.0f;
    planets[1].hasRing = false;     planets[1].viewDistance = 2.5f;
    planets[1].moonCount = 0;       planets[1].extraMoonCount = 0; planets[1].dotCount = 0;

    // ---- Earth + the Moon ----
    planets[2].name = "Earth";
    planets[2].orbitRadius = 6.5f;  planets[2].orbitSpeed = 1.0f;
    planets[2].spinSpeed = 1.2f;    planets[2].size = 0.4f;
    planets[2].r = 0.2f; planets[2].g = 0.4f; planets[2].b = 0.9f;
    planets[2].orbitAngle = 0.0f;   planets[2].spinAngle = 0.0f;
    planets[2].hasRing = false;     planets[2].viewDistance = 3.0f;
    planets[2].moonCount = 1;       planets[2].extraMoonCount = 0; planets[2].dotCount = 0;
    planets[2].moons[0] = { "Moon", 0.7f, 4.0f, 0.1f, 0.8f, 0.8f, 0.8f, 0.0f };

    // ---- Mars + Phobos & Deimos ----
    planets[3].name = "Mars";
    planets[3].orbitRadius = 8.0f;  planets[3].orbitSpeed = 0.53f;
    planets[3].spinSpeed = 1.0f;    planets[3].size = 0.3f;
    planets[3].r = 0.8f; planets[3].g = 0.3f; planets[3].b = 0.2f;
    planets[3].orbitAngle = 0.0f;   planets[3].spinAngle = 0.0f;
    planets[3].hasRing = false;     planets[3].viewDistance = 2.5f;
    planets[3].moonCount = 2;       planets[3].extraMoonCount = 0; planets[3].dotCount = 0;
    planets[3].moons[0] = { "Phobos", 0.5f,  5.0f, 0.06f, 0.6f,  0.55f, 0.5f,  0.0f   };
    planets[3].moons[1] = { "Deimos", 0.75f, 3.2f, 0.05f, 0.65f, 0.6f,  0.55f, 120.0f };

    // ---- Jupiter + 4 Galilean moons (101 confirmed moons total) ----
    planets[4].name = "Jupiter";
    planets[4].orbitRadius = 10.5f; planets[4].orbitSpeed = 0.084f;
    planets[4].spinSpeed = 2.4f;    planets[4].size = 0.9f;
    planets[4].r = 0.8f; planets[4].g = 0.6f; planets[4].b = 0.4f;
    planets[4].orbitAngle = 0.0f;   planets[4].spinAngle = 0.0f;
    planets[4].hasRing = false;     planets[4].viewDistance = 6.0f;
    planets[4].moonCount = 4;
    planets[4].moons[0] = { "Io",       1.2f,  3.0f, 0.12f, 0.9f,  0.85f, 0.4f,  0.0f   };
    planets[4].moons[1] = { "Europa",   1.5f,  2.4f, 0.10f, 0.85f, 0.8f,  0.75f, 70.0f  };
    planets[4].moons[2] = { "Ganymede", 1.85f, 1.8f, 0.15f, 0.6f,  0.58f, 0.55f, 150.0f };
    planets[4].moons[3] = { "Callisto", 2.2f,  1.3f, 0.13f, 0.5f,  0.48f, 0.45f, 230.0f };
    makeMoonDust(4, 97, 3.0f, 5.0f);

    // ---- Saturn + ring + 5 moons (285 confirmed moons total - the most of any planet) ----
    planets[5].name = "Saturn";
    planets[5].orbitRadius = 13.5f; planets[5].orbitSpeed = 0.034f;
    planets[5].spinSpeed = 2.2f;    planets[5].size = 0.8f;
    planets[5].r = 0.9f; planets[5].g = 0.8f; planets[5].b = 0.6f;
    planets[5].orbitAngle = 0.0f;   planets[5].spinAngle = 0.0f;
    planets[5].hasRing = true;      planets[5].viewDistance = 7.0f;
    planets[5].moonCount = 5;
    planets[5].moons[0] = { "Titan",   1.6f, 1.8f, 0.16f, 0.85f, 0.7f,  0.45f, 0.0f   };
    planets[5].moons[1] = { "Rhea",    1.3f, 2.2f, 0.09f, 0.8f,  0.78f, 0.75f, 90.0f  };
    planets[5].moons[2] = { "Iapetus", 2.0f, 1.1f, 0.08f, 0.6f,  0.58f, 0.55f, 180.0f };
    planets[5].moons[3] = { "Dione",   1.1f, 2.6f, 0.07f, 0.82f, 0.8f,  0.78f, 260.0f };
    planets[5].moons[4] = { "Tethys",  1.0f, 3.0f, 0.07f, 0.78f, 0.78f, 0.78f, 320.0f };
    makeMoonDust(5, 280, 2.8f, 5.5f);

    // ---- Uranus + 5 moons (29 confirmed moons total) ----
    planets[6].name = "Uranus";
    planets[6].orbitRadius = 16.0f; planets[6].orbitSpeed = 0.012f;
    planets[6].spinSpeed = 1.4f;    planets[6].size = 0.6f;
    planets[6].r = 0.6f; planets[6].g = 0.8f; planets[6].b = 0.9f;
    planets[6].orbitAngle = 0.0f;   planets[6].spinAngle = 0.0f;
    planets[6].hasRing = false;     planets[6].viewDistance = 4.5f;
    planets[6].moonCount = 5;
    planets[6].moons[0] = { "Miranda", 0.85f, 3.4f, 0.05f, 0.7f,  0.7f,  0.72f, 0.0f   };
    planets[6].moons[1] = { "Ariel",   1.05f, 2.8f, 0.07f, 0.75f, 0.75f, 0.78f, 80.0f  };
    planets[6].moons[2] = { "Umbriel", 1.25f, 2.3f, 0.07f, 0.5f,  0.5f,  0.52f, 160.0f };
    planets[6].moons[3] = { "Titania", 1.5f,  1.7f, 0.09f, 0.7f,  0.68f, 0.7f,  240.0f };
    planets[6].moons[4] = { "Oberon",  1.75f, 1.3f, 0.08f, 0.65f, 0.63f, 0.65f, 300.0f };
    makeMoonDust(6, 24, 2.2f, 3.5f);

    // ---- Neptune + Triton & Nereid (18 confirmed moons total) ----
    planets[7].name = "Neptune";
    planets[7].orbitRadius = 18.5f; planets[7].orbitSpeed = 0.006f;
    planets[7].spinSpeed = 1.4f;    planets[7].size = 0.58f;
    planets[7].r = 0.3f; planets[7].g = 0.4f; planets[7].b = 0.9f;
    planets[7].orbitAngle = 0.0f;   planets[7].spinAngle = 0.0f;
    planets[7].hasRing = false;     planets[7].viewDistance = 4.5f;
    planets[7].moonCount = 2;
    planets[7].moons[0] = { "Triton", 1.1f, 2.0f, 0.12f, 0.85f, 0.8f, 0.75f, 0.0f   };
    planets[7].moons[1] = { "Nereid", 1.9f, 0.8f, 0.05f, 0.6f,  0.6f, 0.6f,  200.0f };
    makeMoonDust(7, 16, 2.3f, 3.8f);
}

void loadAllTextures() {
    sunTexture = loadTexture("textures/sun.jpg");
    ringTexture = loadTexture("textures/saturn_ring.png");

    planets[0].textureID = loadTexture("textures/mercury.jpg");
    planets[1].textureID = loadTexture("textures/venus.jpg");
    planets[2].textureID = loadTexture("textures/earth.jpg");
    planets[3].textureID = loadTexture("textures/mars.jpg");
    planets[4].textureID = loadTexture("textures/jupiter.jpg");
    planets[5].textureID = loadTexture("textures/saturn.jpg");
    planets[6].textureID = loadTexture("textures/uranus.jpg");
    planets[7].textureID = loadTexture("textures/neptune.jpg");
}

void makeStars() {
    srand((unsigned int)time(0));
    for (int i = 0; i < NUM_STARS; i++) {
        float theta = ((float)rand() / RAND_MAX) * 2.0f * PI;
        float phi   = ((float)rand() / RAND_MAX) * PI;
        float r     = 55.0f + ((float)rand() / RAND_MAX) * 30.0f;

        starX[i] = r * sinf(phi) * cosf(theta);
        starY[i] = r * cosf(phi);
        starZ[i] = r * sinf(phi) * sinf(theta);
    }
}

void updateSimulation() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].orbitAngle += planets[i].orbitSpeed;
        if (planets[i].orbitAngle > 360.0f) planets[i].orbitAngle -= 360.0f;

        planets[i].spinAngle += planets[i].spinSpeed;
        if (planets[i].spinAngle > 360.0f) planets[i].spinAngle -= 360.0f;

        for (int m = 0; m < planets[i].moonCount; m++) {
            planets[i].moons[m].angle += planets[i].moons[m].orbitSpeed;
            if (planets[i].moons[m].angle > 360.0f) planets[i].moons[m].angle -= 360.0f;
        }

        for (int d = 0; d < planets[i].dotCount; d++) {
            planets[i].dotAngle[d] += planets[i].dotSpeed[d];
            if (planets[i].dotAngle[d] > 360.0f) planets[i].dotAngle[d] -= 360.0f;
        }
    }
}