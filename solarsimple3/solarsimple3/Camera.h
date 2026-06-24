#pragma once

// =====================================================
//  Camera.h
//  Works out where the camera should be, and moves it there
//  smoothly. See Camera.cpp for the explanation.
// =====================================================

void updateCameraTarget();
void moveCameraTowardTarget();
void snapCameraToTarget(); // called once at startup, no smoothing