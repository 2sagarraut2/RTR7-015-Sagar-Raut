#pragma once

extern float SR_fWheelRotation;

void renderOldCar(void);

void updateOldCar(void);

void drawCylinder(float baseRadius, float topRadius, float height, int slices = 32, bool caps = true);
void drawWheelRim(void);
