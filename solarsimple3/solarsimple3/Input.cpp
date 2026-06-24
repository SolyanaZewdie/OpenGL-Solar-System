#include "Globals.h"
#include "Input.h"
#include <GL/glut.h>
#include <cstdlib>

void keyboard(unsigned char key, int x, int y) {
    if (key >= '1' && key <= '8') {
        int index = key - '1';
        selectedPlanet = (selectedPlanet == index) ? -1 : index;
    }
    else if (key == '0') {
        selectedPlanet = -1;
    }
    else if (key == '+' || key == '=') {
        if (selectedPlanet == -1) {
            camDistance -= 3.0f;
            if (camDistance < 12.0f) camDistance = 12.0f;
        } else {
            zoomAmount -= 0.15f;
            if (zoomAmount < 0.4f) zoomAmount = 0.4f;
        }
    }
    else if (key == '-' || key == '_') {
        if (selectedPlanet == -1) {
            camDistance += 3.0f;
            if (camDistance > 110.0f) camDistance = 110.0f;
        } else {
            zoomAmount += 0.15f;
            if (zoomAmount > 3.0f) zoomAmount = 3.0f;
        }
    }
    else if (key == 27) {
        exit(0);
    }

    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    if (key == GLUT_KEY_LEFT)  camAngleY -= 3.0f;
    if (key == GLUT_KEY_RIGHT) camAngleY += 3.0f;
    if (key == GLUT_KEY_UP)    camAngleX += 2.0f;
    if (key == GLUT_KEY_DOWN)  camAngleX -= 2.0f;

    if (camAngleX > 85.0f) camAngleX = 85.0f;
    if (camAngleX < 5.0f)  camAngleX = 5.0f;

    glutPostRedisplay();
}