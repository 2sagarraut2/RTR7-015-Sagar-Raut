#pragma once

/* ======================================================================
   OldCar.h - public interface of OldCar.cpp
   How to use from another file:
       #include "OldCar.h"
       ...
       renderOldCar();            // in your render/draw function
       updateOldCar();            // once per frame to spin the wheels
   ====================================================================== */

// wheel spin angle in degrees (read/write if you want custom speed);
// updateOldCar() advances it, renderOldCar() uses it for the wheel rotation
extern float SR_fWheelRotation;

// draws the complete car: body, glass, lamps, wipers, rotating wheels.
// expects OpenGL modelview to be set up (push a matrix + transforms first)
void renderOldCar(void);

// advance the wheel rotation one frame (about 3 degrees per call)
void updateOldCar(void);

// helpers renderOldCar() uses; free to reuse for your own shapes
void drawCylinder(float baseRadius, float topRadius, float height, int slices = 32, bool caps = true);
void drawWheelRim(void);

