// #pragma once
#ifndef WINDOW_H
#define WINDOW_H

#include <windows.h> // windows header file

// MACROS
#define MY_ICON 131
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// link with openGL import library
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "GLU32.lib")

// global variable declarations
HWND SR_ghwnd = NULL;
HDC SR_ghdc = NULL;	   // graphic card specialist device context handle
HGLRC SR_ghrc = NULL;  // rendering context of opengl graphic library rendering context
BOOL SR_bFullscreen = FALSE;
DWORD SR_dwStyle;
WINDOWPLACEMENT SR_wpPrev;

BOOL SR_bActiveWindow = FALSE;		 // to check whether window is active or in focus
BOOL SR_bEscapeKeyIsPressed = FALSE; // check if escape key is pressed

// global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

#endif
