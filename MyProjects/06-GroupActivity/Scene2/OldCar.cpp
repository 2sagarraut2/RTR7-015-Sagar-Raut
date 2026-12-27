#include <windows.h>
#include <math.h>
#include <gl\GL.h>
#include <gl\GLU.h>
#include "OldCar.h"

#ifndef CYL_PI
#define CYL_PI 3.14159265358979f
#endif

// wheel spin angle
float SR_fWheelRotation = 0.0f;

void renderOldCar()
{
	void drawCylinder(float baseRadius, float topRadius, float height, int slices = 32, bool caps = true);

	// car lighting switch
	const int SR_bCarLighting = 1;

	if (SR_bCarLighting)
	{
		glEnable(GL_LIGHTING);
		glEnable(GL_LIGHT0);
		glEnable(GL_COLOR_MATERIAL);
		glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
		glEnable(GL_NORMALIZE);
	}
	glDisable(GL_TEXTURE_2D);

	glBegin(GL_QUADS);

	// ============ LOWER BODY ============
	glColor3f(0.0f, 1.0f, 0.0f); // body green

	// right side lower
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(-3.5f, -1.0f, 2.0f);
	glVertex3f(5.5f, -1.0f, 2.0f);
	glVertex3f(5.5f, 0.0f, 2.0f);
	glVertex3f(-3.5f, 0.0f, 2.0f);

	// right side upper
	glVertex3f(-3.5f, 0.0f, 2.0f);
	glVertex3f(5.5f, 0.0f, 2.0f);
	glVertex3f(5.0f, 0.5f, 2.0f);
	glVertex3f(-3.5f, 0.5f, 2.0f);

	// left side lower
	glNormal3f(0.0f, 0.0f, -1.0f);
	glVertex3f(-3.5f, -1.0f, -2.0f);
	glVertex3f(5.5f, -1.0f, -2.0f);
	glVertex3f(5.5f, 0.0f, -2.0f);
	glVertex3f(-3.5f, 0.0f, -2.0f);

	// left side upper
	glVertex3f(-3.5f, 0.0f, -2.0f);
	glVertex3f(5.5f, 0.0f, -2.0f);
	glVertex3f(5.0f, 0.5f, -2.0f);
	glVertex3f(-3.5f, 0.5f, -2.0f);

	// front
	glNormal3f(1.0f, 0.0f, 0.0f);
	glVertex3f(5.5f, -1.0f, 2.0f);
	glVertex3f(5.5f, -1.0f, -2.0f);
	glVertex3f(5.5f, 0.0f, -2.0f);
	glVertex3f(5.5f, 0.0f, 2.0f);

	// front bevel
	glNormal3f(0.707f, 0.707f, 0.0f);
	glVertex3f(5.5f, 0.0f, 2.0f);
	glVertex3f(5.5f, 0.0f, -2.0f);
	glVertex3f(5.0f, 0.5f, -2.0f);
	glVertex3f(5.0f, 0.5f, 2.0f);

	// back
	glNormal3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(-3.5f, -1.0f, 2.0f);
	glVertex3f(-3.5f, -1.0f, -2.0f);
	glVertex3f(-3.5f, 0.5f, -2.0f);
	glVertex3f(-3.5f, 0.5f, 2.0f);

	glEnd();

	// ============ BONNET + LOAD DECK ============
	glBegin(GL_QUADS);
	glColor3f(0.28f, 0.30f, 0.33f); // grey deck
	glNormal3f(0.0f, 1.0f, 0.0f);
	// bonnet top
	glVertex3f(2.0f, 0.5f, 2.0f);
	glVertex3f(5.0f, 0.5f, 2.0f);
	glVertex3f(5.0f, 0.5f, -2.0f);
	glVertex3f(2.0f, 0.5f, -2.0f);
	// load deck top
	glVertex3f(-3.5f, 0.5f, 2.0f);
	glVertex3f(-2.0f, 0.5f, 2.0f);
	glVertex3f(-2.0f, 0.5f, -2.0f);
	glVertex3f(-3.5f, 0.5f, -2.0f);
	glEnd();

	// ============ UNDERBODY ============
	glBegin(GL_QUADS);
	glColor3f(0.0f, 0.0f, 0.0f); // black
	glNormal3f(0.0f, -1.0f, 0.0f);
	// bottom
	glVertex3f(-3.5f, -1.0f, 2.0f);
	glVertex3f(5.5f, -1.0f, 2.0f);
	glVertex3f(5.5f, -1.0f, -2.0f);
	glVertex3f(-3.5f, -1.0f, -2.0f);
	glEnd();

	// ============ CABIN SIDES + ROOF ============
	glBegin(GL_QUADS);

	glColor3f(0.0f, 1.0f, 0.0f); // body green

	// right cabin side (z = +2)
	glNormal3f(0.0f, 0.0f, 1.0f);

	// right belt band
	glVertex3f(-2.0f, 0.5f, 2.0f);
	glVertex3f(2.0f, 0.5f, 2.0f);
	glVertex3f(2.0f, 0.6f, 2.0f);
	glVertex3f(-2.0f, 0.6f, 2.0f);

	// right header band
	glVertex3f(-2.0f, 1.95f, 2.0f);
	glVertex3f(2.0f, 1.95f, 2.0f);
	glVertex3f(2.0f, 2.0f, 2.0f);
	glVertex3f(-2.0f, 2.0f, 2.0f);

	// AC PILLER - right A pillar (front)
	glVertex3f(1.95f, 0.6f, -2.0f);
	glVertex3f(2.0f, 0.6f, -2.0f);
	glVertex3f(2.0f, 1.95f, -2.0f);
	glVertex3f(1.75f, 1.95f, -2.0f);

	// right B pillar (middle)
	glVertex3f(-0.25f, 0.6f, 2.0f);
	glVertex3f(0.25f, 0.6f, 2.0f);
	glVertex3f(0.25f, 1.95f, 2.0f);
	glVertex3f(-0.25f, 1.95f, 2.0f);

	// AC PILLER - right C pillar (rear)
	glVertex3f(-2.0f, 0.6f, -2.0f);
	glVertex3f(-1.95f, 0.6f, -2.0f);
	glVertex3f(-1.75f, 1.95f, -2.0f);
	glVertex3f(-2.0f, 1.95f, -2.0f);

	// left cabin side (z = -2)
	glNormal3f(0.0f, 0.0f, -1.0f);

	// left belt band
	glVertex3f(-2.0f, 0.5f, -2.0f);
	glVertex3f(2.0f, 0.5f, -2.0f);
	glVertex3f(2.0f, 0.6f, -2.0f);
	glVertex3f(-2.0f, 0.6f, -2.0f);

	// left header band
	glVertex3f(-2.0f, 1.95f, -2.0f);
	glVertex3f(2.0f, 1.95f, -2.0f);
	glVertex3f(2.0f, 2.0f, -2.0f);
	glVertex3f(-2.0f, 2.0f, -2.0f);

	// AC PILLER - left A pillar (front)
	glVertex3f(1.95f, 0.6f, 2.0f);
	glVertex3f(2.0f, 0.6f, 2.0f);
	glVertex3f(2.0f, 1.95f, 2.0f);
	glVertex3f(1.75f, 1.95f, 2.0f);

	// left B pillar (middle)
	glVertex3f(-0.25f, 0.6f, -2.0f);
	glVertex3f(0.25f, 0.6f, -2.0f);
	glVertex3f(0.25f, 1.95f, -2.0f);
	glVertex3f(-0.25f, 1.95f, -2.0f);

	// AC PILLER - left C pillar (rear)
	glVertex3f(-2.0f, 0.6f, 2.0f);
	glVertex3f(-1.95f, 0.6f, 2.0f);
	glVertex3f(-1.75f, 1.95f, 2.0f);
	glVertex3f(-2.0f, 1.95f, 2.0f);

	// roof top
	glNormal3f(0.0f, 1.0f, 0.0f);
	glVertex3f(-2.0f, 2.0f, 2.0f);
	glVertex3f(2.0f, 2.0f, 2.0f);
	glVertex3f(2.0f, 2.0f, -2.0f);
	glVertex3f(-2.0f, 2.0f, -2.0f);

	glEnd();

	// ============ FENDER TRIANGLES ============
	glColor3f(0.0f, 1.0f, 0.0f); // body green

	glBegin(GL_TRIANGLES);

	// right front fender (lower A pillar)
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(2.0f, 2.0f, 2.0f);
	glVertex3f(3.5f, 0.5f, 2.0f);
	glVertex3f(2.0f, 0.5f, 2.0f);

	// right rear fender (lower C pillar)
	glVertex3f(-2.0f, 2.0f, 2.0f);
	glVertex3f(-3.5f, 0.5f, 2.0f);
	glVertex3f(-2.0f, 0.5f, 2.0f);

	// left front fender (lower A pillar)
	glNormal3f(0.0f, 0.0f, -1.0f);
	glVertex3f(2.0f, 2.0f, -2.0f);
	glVertex3f(3.5f, 0.5f, -2.0f);
	glVertex3f(2.0f, 0.5f, -2.0f);

	// left rear fender (lower C pillar)
	glVertex3f(-2.0f, 2.0f, -2.0f);
	glVertex3f(-3.5f, 0.5f, -2.0f);
	glVertex3f(-2.0f, 0.5f, -2.0f);

	glEnd();

	// ============ HEADLAMPS ============
	glPushMatrix();
	glTranslatef(5.52f, -0.45f, 1.25f); // right headlamp
	glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);
	glColor3f(1.0f, 1.0f, 0.85f); // warm white
	drawCylinder(0.25f, 0.25f, 0.08f, 24);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(5.52f, -0.45f, -1.25f); // left headlamp
	glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);
	glColor3f(1.0f, 1.0f, 0.85f);
	drawCylinder(0.25f, 0.25f, 0.08f, 24);
	glPopMatrix();

	// ============ TAILLAMPS ============
	glPushMatrix();
	glTranslatef(-3.52f, -0.45f, 1.25f); // right taillamp
	glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
	glColor3f(0.8f, 0.05f, 0.05f); // red
	drawCylinder(0.22f, 0.22f, 0.08f, 24);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-3.52f, -0.45f, -1.25f); // left taillamp
	glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
	glColor3f(0.8f, 0.05f, 0.05f);
	drawCylinder(0.22f, 0.22f, 0.08f, 24);
	glPopMatrix();

	// ============ WIPERS ============
	glColor3f(0.05f, 0.05f, 0.05f); // black

	glLineWidth(5.0f);
	glBegin(GL_LINES);
	// front windshield wipers (arm + blade each)
	glVertex3f(3.55f, 0.53f, -0.55f);
	glVertex3f(3.45f, 0.63f, -0.55f);
	glVertex3f(3.45f, 0.63f, -0.55f);
	glVertex3f(2.7f, 1.38f, -0.1f);
	glVertex3f(3.55f, 0.53f, 0.55f);
	glVertex3f(3.45f, 0.63f, 0.55f);
	glVertex3f(3.45f, 0.63f, 0.55f);
	glVertex3f(2.7f, 1.38f, 1.0f);
	glEnd();

	glLineWidth(4.0f);
	glBegin(GL_LINES);
	// rear glass wiper (arm + blade)
	glVertex3f(-3.55f, 0.53f, -0.3f);
	glVertex3f(-3.45f, 0.63f, -0.3f);
	glVertex3f(-3.45f, 0.63f, -0.3f);
	glVertex3f(-2.7f, 1.38f, 0.2f);
	glEnd();
	glLineWidth(1.0f);

	// ============ GLASS ============

	glColor3f(0.02f, 0.03f, 0.04f); // dark tint

	// front windshield frame
	glBegin(GL_QUADS);
	glNormal3f(0.707f, 0.707f, 0.0f);
	// windshield top frame
	glVertex3f(2.0f, 2.0f, 2.0f);
	glVertex3f(2.0f, 2.0f, -2.0f);
	glVertex3f(2.13f, 1.87f, -2.0f);
	glVertex3f(2.13f, 1.87f, 2.0f);
	// windshield bottom frame
	glVertex3f(3.5f, 0.5f, 2.0f);
	glVertex3f(3.5f, 0.5f, -2.0f);
	glVertex3f(3.37f, 0.63f, -2.0f);
	glVertex3f(3.37f, 0.63f, 2.0f);
	glEnd();

	// front windshield glass
	glBegin(GL_QUADS);
	glNormal3f(0.707f, 0.707f, 0.0f);
	// windshield glass
	glVertex3f(2.13f, 1.87f, 2.0f);
	glVertex3f(2.13f, 1.87f, -2.0f);
	glVertex3f(3.37f, 0.63f, -2.0f);
	glVertex3f(3.37f, 0.63f, 2.0f);
	glEnd();

	// rear glass frame
	glBegin(GL_QUADS);
	glNormal3f(-0.707f, 0.707f, 0.0f);
	// rear glass top frame
	glVertex3f(-2.0f, 2.0f, 2.0f);
	glVertex3f(-2.0f, 2.0f, -2.0f);
	glVertex3f(-2.13f, 1.87f, -2.0f);
	glVertex3f(-2.13f, 1.87f, 2.0f);
	// rear glass bottom frame
	glVertex3f(-3.5f, 0.5f, 2.0f);
	glVertex3f(-3.5f, 0.5f, -2.0f);
	glVertex3f(-3.37f, 0.63f, -2.0f);
	glVertex3f(-3.37f, 0.63f, 2.0f);
	glEnd();

	// rear glass
	glBegin(GL_QUADS);
	glNormal3f(-0.707f, 0.707f, 0.0f);
	// rear glass
	glVertex3f(-2.13f, 1.87f, 2.0f);
	glVertex3f(-2.13f, 1.87f, -2.0f);
	glVertex3f(-3.37f, 0.63f, -2.0f);
	glVertex3f(-3.37f, 0.63f, 2.0f);
	glEnd();

	glColor3f(0.02f, 0.03f, 0.04f); // dark tint

	// door windows
	glBegin(GL_QUADS);

	glNormal3f(0.0f, 0.0f, 1.0f);
	// right front door window
	glVertex3f(0.25f, 0.6f, 2.0f);
	glVertex3f(1.95f, 0.6f, 2.0f);
	glVertex3f(1.75f, 1.95f, 2.0f);
	glVertex3f(0.25f, 1.95f, 2.0f);
	// right rear door window
	glVertex3f(-1.95f, 0.6f, 2.0f);
	glVertex3f(-0.25f, 0.6f, 2.0f);
	glVertex3f(-0.25f, 1.95f, 2.0f);
	glVertex3f(-1.75f, 1.95f, 2.0f);

	glNormal3f(0.0f, 0.0f, -1.0f);
	// left front door window
	glVertex3f(0.25f, 0.6f, -2.0f);
	glVertex3f(1.95f, 0.6f, -2.0f);
	glVertex3f(1.75f, 1.95f, -2.0f);
	glVertex3f(0.25f, 1.95f, -2.0f);
	// left rear door window
	glVertex3f(-1.95f, 0.6f, -2.0f);
	glVertex3f(-0.25f, 0.6f, -2.0f);
	glVertex3f(-0.25f, 1.95f, -2.0f);
	glVertex3f(-1.75f, 1.95f, -2.0f);

	glEnd();

	// ============ WHEELS + STEPNEY ============
	glPushMatrix();
	glTranslatef(3.5f, -1.0f, 1.85f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(SR_fWheelRotation, 0.0f, 1.0f, 0.0f); // spin about axle
	glColor3f(0.1f, 0.1f, 0.1f);					// black tyre
	// right front wheel
	drawCylinder(0.8f, 0.8f, 0.5f, 40);
	drawWheelRim();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(3.5f, -1.0f, -1.85f);
	glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(-SR_fWheelRotation, 0.0f, 1.0f, 0.0f); // spin about axle
	glColor3f(0.1f, 0.1f, 0.1f);
	// left front wheel
	drawCylinder(0.8f, 0.8f, 0.5f, 40);
	drawWheelRim();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-2.0f, -1.0f, 1.85f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(SR_fWheelRotation, 0.0f, 1.0f, 0.0f); // spin about axle
	glColor3f(0.1f, 0.1f, 0.1f);
	// right rear wheel
	drawCylinder(0.8f, 0.8f, 0.5f, 40);
	drawWheelRim();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-2.0f, -1.0f, -1.85f);
	glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(-SR_fWheelRotation, 0.0f, 1.0f, 0.0f); // spin about axle
	glColor3f(0.1f, 0.1f, 0.1f);
	// left rear wheel
	drawCylinder(0.8f, 0.8f, 0.5f, 40);
	drawWheelRim();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-3.8f, 0.5f, 0.0f);
	glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
	glColor3f(0.1f, 0.1f, 0.1f);
	// stepney tyre
	drawCylinder(0.8f, 0.8f, 0.5f, 40);
	glColor3f(0.55f, 0.55f, 0.58f); // silver stepney cover
	drawCylinder(0.45f, 0.45f, 0.54f, 24);
	glPopMatrix();

	// restore render states for the rest of the scene
	glEnable(GL_TEXTURE_2D);
	glDisable(GL_COLOR_MATERIAL);
	glDisable(GL_NORMALIZE);
	glDisable(GL_LIGHT0);
	glDisable(GL_LIGHTING);
}

void drawCylinder(float baseRadius, float topRadius, float height, int slices, bool caps)
{
	if (height <= 0.0f)
		return;
	if (slices < 3)
		slices = 3;

	const float halfH = height * 0.5f;
	const float slope = (baseRadius - topRadius) / height;
	const float nLen = sqrtf(1.0f + slope * slope);

	// cylinder side
	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i <= slices; i++)
	{
		float a = 2.0f * CYL_PI * (float)i / (float)slices;
		float c = cosf(a);
		float s = sinf(a);

		glNormal3f(c / nLen, slope / nLen, s / nLen);
		glVertex3f(baseRadius * c, -halfH, baseRadius * s);
		glVertex3f(topRadius * c, halfH, topRadius * s);
	}
	glEnd();

	if (!caps)
		return;

	// top cap
	if (topRadius > 0.0f)
	{
		glBegin(GL_TRIANGLE_FAN);
		glNormal3f(0.0f, 1.0f, 0.0f);
		glVertex3f(0.0f, halfH, 0.0f);
		for (int i = 0; i <= slices; i++)
		{
			float a = -2.0f * CYL_PI * (float)i / (float)slices;
			glVertex3f(topRadius * cosf(a), halfH, topRadius * sinf(a));
		}
		glEnd();
	}

	// bottom cap
	if (baseRadius > 0.0f)
	{
		glBegin(GL_TRIANGLE_FAN);
		glNormal3f(0.0f, -1.0f, 0.0f);
		glVertex3f(0.0f, -halfH, 0.0f);
		for (int i = 0; i <= slices; i++)
		{
			float a = 2.0f * CYL_PI * (float)i / (float)slices;
			glVertex3f(baseRadius * cosf(a), -halfH, baseRadius * sinf(a));
		}
		glEnd();
	}
}

// silver rim + spokes on the outer face of a wheel
void drawWheelRim(void)
{
	glColor3f(0.55f, 0.55f, 0.58f); // silver
	glNormal3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_QUADS);

	// spoke along X
	glVertex3f(-0.6f, 0.26f, -0.09f);
	glVertex3f(0.6f, 0.26f, -0.09f);
	glVertex3f(0.6f, 0.26f, 0.09f);
	glVertex3f(-0.6f, 0.26f, 0.09f);

	// spoke along Z
	glVertex3f(-0.09f, 0.26f, -0.6f);
	glVertex3f(0.09f, 0.26f, -0.6f);
	glVertex3f(0.09f, 0.26f, 0.6f);
	glVertex3f(-0.09f, 0.26f, 0.6f);

	// centre hub
	glVertex3f(-0.18f, 0.26f, -0.18f);
	glVertex3f(0.18f, 0.26f, -0.18f);
	glVertex3f(0.18f, 0.26f, 0.18f);
	glVertex3f(-0.18f, 0.26f, 0.18f);

	glEnd();
}

void updateOldCar(void)
{
	SR_fWheelRotation += 3.0f;
	if (SR_fWheelRotation >= 360.0f)
		SR_fWheelRotation -= 360.0f;
}
