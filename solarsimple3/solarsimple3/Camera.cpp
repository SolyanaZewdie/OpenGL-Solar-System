#include "Globals.h"
#include "Camera.h"
#include <cmath>

// =====================================================
//  Camera.cpp
//
//  Every frame we figure out where the camera WANTS to be
//  (camTargetX/Y/Z, looking at lookTargetX/Y/Z), then nudge the
//  camera's ACTUAL position a little bit closer to that target.
//  Because the target itself keeps moving (the planet keeps
//  orbiting, or the keys keep changing the free camera), this one
//  simple rule gives us smooth fly-in, continuous tracking, and
//  smooth fly-out, with no separate animation code needed.
// =====================================================

void updateCameraTarget() {
    if (selectedPlanet == -1) {
        // No planet selected: free camera orbiting the Sun.
        lookTargetX = 0.0f;
        lookTargetY = 0.0f;
        lookTargetZ = 0.0f;

        float angY = camAngleY * PI / 180.0f;
        float angX = camAngleX * PI / 180.0f;

        camTargetX = camDistance * cosf(angX) * sinf(angY);
        camTargetY = camDistance * sinf(angX);
        camTargetZ = camDistance * cosf(angX) * cosf(angY);
    } else {
        // A planet is selected: look at its CURRENT position.
        // (Same math used to draw it in Draw.cpp, so the camera
        // always points at exactly where the planet really is.)
        Planet &p = planets[selectedPlanet];
        float a = p.orbitAngle * PI / 180.0f;

        float planetX = p.orbitRadius * cosf(a);
        float planetZ = -p.orbitRadius * sinf(a);

        lookTargetX = planetX;
        lookTargetY = 0.0f;
        lookTargetZ = planetZ;

        float dist = p.viewDistance * zoomAmount;

        float angY = camAngleY * PI / 180.0f;
        float angX = camAngleX * PI / 180.0f;

        camTargetX = planetX + dist * cosf(angX) * sinf(angY);
        camTargetY =           dist * sinf(angX);
        camTargetZ = planetZ + dist * cosf(angX) * cosf(angY);
    }
}

void moveCameraTowardTarget() {
    float speed = 0.04f; // 4% closer every frame

    camX += (camTargetX - camX) * speed;
    camY += (camTargetY - camY) * speed;
    camZ += (camTargetZ - camZ) * speed;

    lookX += (lookTargetX - lookX) * speed;
    lookY += (lookTargetY - lookY) * speed;
    lookZ += (lookTargetZ - lookZ) * speed;
}

void snapCameraToTarget() {
    updateCameraTarget();
    camX = camTargetX;   camY = camTargetY;   camZ = camTargetZ;
    lookX = lookTargetX; lookY = lookTargetY; lookZ = lookTargetZ;
}