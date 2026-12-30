// #pragma once
#ifndef WINDOW_H
#define WINDOW_H

#include<windows.h> // Hi header file windows chi ahe

// MACROS
// 4X3
#define MYICON 131
#define PSH_WIN_WIDTH 800
#define PSH_WIN_HEIGHT 600

// Link with OpenGL import library
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "GLU32.lib")

HWND psh_ghwnd = NULL;
HDC ghdc = NULL;
HGLRC ghrc = NULL; // graphics library chya render context cha handle
BOOL bFullscreen = FALSE;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;

BOOL bActiveWindow = FALSE;
BOOL bEscapeKeyIsPressed = FALSE;

// Global Function Declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

#endif
