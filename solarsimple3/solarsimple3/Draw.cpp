#include "Draw.h"
#include <cmath>
#include <cstdio>

// =====================================================
//  Draw.cpp
// =====================================================

void drawStars() {
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(1.5f);

    glBegin(GL_POINTS);
        for (int i = 0; i < NUM_STARS; i++) {
            glVertex3f(starX[i], starY[i], starZ[i]);
        }
    glEnd();

    glEnable(GL_LIGHTING);
}

void drawSun() {
    glDisable(GL_LIGHTING);

    if (sunTexture != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, sunTexture);
        glColor3f(1.0f, 1.0f, 1.0f);
        gluSphere(quadric, 1.5, 48, 48);
        glDisable(GL_TEXTURE_2D);
    } else {
        glColor3f(1.0f, 0.85f, 0.0f);
        gluSphere(quadric, 1.5, 48, 48);
    }

    // Fake "glow" using a few bigger, see-through spheres drawn with
    // ADDITIVE blending instead of normal transparency, so overlapping
    // colors get brighter rather than just more see-through.
    glDepthMask(GL_FALSE);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    glColor4f(1.0f, 0.75f, 0.3f, 0.35f);
    gluSphere(quadric, 1.5f * 1.15f, 24, 24);

    glColor4f(1.0f, 0.75f, 0.3f, 0.22f);
    gluSphere(quadric, 1.5f * 1.35f, 24, 24);

    glColor4f(1.0f, 0.75f, 0.3f, 0.12f);
    gluSphere(quadric, 1.5f * 1.65f, 24, 24);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_TRUE);
    glEnable(GL_LIGHTING);
}

// NOTE on why orbit lines used to cross the Sun's disk:
// these lines sit flat at y=0. From an elevated camera, a ring's
// NEAR edge can genuinely be closer to the camera than the Sun's
// far surface at that screen position - so the depth buffer was
// correctly drawing it in front. It only LOOKED like a bug. The
// real fix (already applied in SolarSystemData.cpp and Globals.cpp)
// is giving the inner planets more distance from the Sun and using
// a flatter default camera angle, so the rings don't dip across
// the Sun's silhouette in the first place.
void drawOrbitCircle(float radius, bool highlighted) {
    glDisable(GL_LIGHTING);
    if (highlighted)
        glColor3f(0.9f, 0.85f, 0.4f);
    else
        glColor3f(0.25f, 0.25f, 0.3f);

    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 120; i++) {
            float angle = 2.0f * PI * i / 120;
            glVertex3f(radius * cosf(angle), 0.0f, radius * sinf(angle));
        }
    glEnd();
    glEnable(GL_LIGHTING);
}

void drawMoonOrbitCircle(float radius) {
    glDisable(GL_LIGHTING);
    glColor3f(0.4f, 0.55f, 0.65f);

    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 80; i++) {
            float angle = 2.0f * PI * i / 80;
            glVertex3f(radius * cosf(angle), 0.0f, radius * sinf(angle));
        }
    glEnd();
    glEnable(GL_LIGHTING);
}

void drawRing(float innerRadius, float outerRadius) {
    glDisable(GL_LIGHTING);
    bool textured = (ringTexture != 0);

    if (textured) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, ringTexture);
        glColor4f(1.0f, 1.0f, 1.0f, 0.9f);
    } else {
        glColor4f(0.8f, 0.75f, 0.6f, 0.55f);
    }

    glBegin(GL_TRIANGLE_STRIP);
        for (int i = 0; i <= 100; i++) {
            float angle = 2.0f * PI * i / 100;
            float c = cosf(angle), s = sinf(angle);

            if (textured) glTexCoord2f(0.0f, 0.5f);
            glVertex3f(innerRadius * c, 0.0f, innerRadius * s);

            if (textured) glTexCoord2f(1.0f, 0.5f);
            glVertex3f(outerRadius * c, 0.0f, outerRadius * s);
        }
    glEnd();

    if (textured) glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
}

void drawMoonDust(Planet &p) {
    if (p.dotCount == 0) return;

    glDisable(GL_LIGHTING);
    glColor3f(0.55f, 0.55f, 0.6f);
    glPointSize(1.8f);

    glBegin(GL_POINTS);
        for (int d = 0; d < p.dotCount; d++) {
            float angleRad = p.dotAngle[d] * PI / 180.0f;
            float x = p.dotRadius[d] * cosf(angleRad);
            float z = p.dotRadius[d] * sinf(angleRad);
            glVertex3f(x, 0.0f, z);
        }
    glEnd();

    glEnable(GL_LIGHTING);
}

void drawPlanetAndMoons(int index) {
    Planet &p = planets[index];
    bool isSelected = (index == selectedPlanet);

    drawOrbitCircle(p.orbitRadius, isSelected);

    glPushMatrix();
        glRotatef(p.orbitAngle, 0.0f, 1.0f, 0.0f);
        glTranslatef(p.orbitRadius, 0.0f, 0.0f);

        glPushMatrix();
            glRotatef(p.spinAngle, 0.0f, 1.0f, 0.0f);

            if (p.textureID != 0) {
                glEnable(GL_TEXTURE_2D);
                glBindTexture(GL_TEXTURE_2D, p.textureID);
                GLfloat white[] = { 1.0f, 1.0f, 1.0f, 1.0f };
                glMaterialfv(GL_FRONT, GL_DIFFUSE, white);
                glMaterialfv(GL_FRONT, GL_AMBIENT, white);
                gluSphere(quadric, p.size, 40, 40);
                glDisable(GL_TEXTURE_2D);
            } else {
                GLfloat diffuse[] = { p.r, p.g, p.b, 1.0f };
                glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
                glMaterialfv(GL_FRONT, GL_AMBIENT, diffuse);
                gluSphere(quadric, p.size, 40, 40);
            }
        glPopMatrix();

        if (p.hasRing) {
            drawRing(p.size + 0.25f, p.size + 0.65f);
        }

        if (isSelected) {
            for (int m = 0; m < p.moonCount; m++) {
                Moon &moon = p.moons[m];
                drawMoonOrbitCircle(moon.orbitRadius);

                glPushMatrix();
                    glRotatef(moon.angle, 0.0f, 1.0f, 0.0f);
                    glTranslatef(moon.orbitRadius, 0.0f, 0.0f);
                    GLfloat moonColor[] = { moon.r, moon.g, moon.b, 1.0f };
                    glMaterialfv(GL_FRONT, GL_DIFFUSE, moonColor);
                    glMaterialfv(GL_FRONT, GL_AMBIENT, moonColor);
                    gluSphere(quadric, moon.size, 20, 20);
                glPopMatrix();
            }

            drawMoonDust(p);
        }

    glPopMatrix();
}

static void drawText(float x, float y, const char* text) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }
}

void drawHUD() {
    int viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    int w = viewport[2];
    int h = viewport[3];

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, w, 0, h);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glColor3f(1.0f, 1.0f, 1.0f);

    char line[160];
    if (selectedPlanet >= 0) {
        Planet &p = planets[selectedPlanet];
        if (p.extraMoonCount > 0)
            sprintf(line, "Tracking: %s - %d named moons shown, %d more (tiny, unnamed)",
                    p.name, p.moonCount, p.extraMoonCount);
        else if (p.moonCount > 0)
            sprintf(line, "Tracking: %s - %d moon(s)", p.name, p.moonCount);
        else
            sprintf(line, "Tracking: %s (no moons)", p.name);
    } else {
        sprintf(line, "Selected: None (free camera)");
    }
    drawText(15, h - 20, line);
    drawText(15, h - 38, "1-8 Select Planet   0 Deselect   +/- Zoom   Arrow Keys Rotate View");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}