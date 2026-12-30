#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>  // For file I/O
#include <stdlib.h> // for exit(0)
#include <math.h>

#include <gl\GL.h>  // inside include path gl directory inside which GL.h file
#include <gl\GLU.h> // Graphic library utility functions header file

// global file pointers
FILE *SR_gpFile = NULL;	   // global pointer to log file
FILE *SR_gpSplineData = NULL; // global pointer to spline data file

#endif
