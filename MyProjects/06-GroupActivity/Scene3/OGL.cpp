// header files
#include <windows.h>
#include <stdio.h>	// For file I/O
#include <stdlib.h> // For exit(0)
#include <string.h>
#include <GL/gl.h>
#include <math.h>
// OpenGL related header files
#include <gl\GL.h>	// inside include path gl directory inside which GL.h file
#include <gl\GLU.h> // Graphic library utility functions header file

#include "OGL.h"

#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif
#define GL_GENERATE_MIPMAP 0x8191
#define GL_TEXTURE_MAX_ANISOTROPY_EXT 0x84FE
#define GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT 0x84FF

// link with openGL import library
#pragma comment(lib, "OPENGL32.lib")
#pragma comment(lib, "GLU32.lib")

// imGUI
#include "imgui/imgui.h"
#include "imgui/imgui_impl_win32.h"
#include "imgui/imgui_impl_opengl3.h"

// macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define CYL_PI 3.14159265358979f

// texture variables
GLuint directionBoardTexture = 0;

// global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// global variable declarations
HWND SR_ghwnd = NULL;
HDC SR_ghdc = NULL;	  // graphic card specialist device context handle
HGLRC SR_ghrc = NULL; // rendering conext of opengl graphic library rendering context
BOOL SR_bFullscreen = FALSE;
DWORD SR_dwStyle;
WINDOWPLACEMENT SR_wpPrev;
FILE *SR_gpFile = NULL; // global pointer to file

BOOL SR_bActiveWindow = FALSE;		 // to check whether window is active or in focus
BOOL SR_bEscapeKeyIsPressed = FALSE; // check if escape key is pressed

// loading header file to load transparent texture
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// Camera movement variables
GLfloat positionX = 0.0f;
GLfloat positionY = 4.0f;
GLfloat positionZ = 19.0f;

GLfloat eyeX = 0.0f;
GLfloat eyeY = 3.0f;
GLfloat eyeZ = 0.0f;

GLfloat upX = 0.0f;
GLfloat upY = 1.0f;
GLfloat upZ = 0.0f;

// car movement
GLfloat moveCarAhead = 20.0f;

// Entery point function
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
	// function declarations
	int initialise(void); // to initialise things required for rendering
	void render(void);	  // here starts rendering
	void update(void);	  // continues rendering
	void uninitialise(void);

	// variable declarations
	WNDCLASSEX SR_wndclass;
	HWND SR_hwnd = NULL;
	MSG SR_msg;
	TCHAR SR_lpszAppName[] = TEXT("RTR7_SSR"); // TEXT -> MACRO
	BOOL SR_bDone = FALSE;					   // to use in gameloop

	// code
	// create log file
	SR_gpFile = fopen("Log.txt", "w"); // file open -> if does not exists then create | w - write & clean it
	if (SR_gpFile == NULL)
	{
		MessageBox(NULL, TEXT("Log file creation failed"), TEXT("Error"), MB_OK);
		exit(0);
	}
	else
	{
		fprintf(SR_gpFile, "SSR: Program successfully started.\n\n");
	}

	// WNDCLASSEX structure initialisation
	SR_wndclass.cbSize = sizeof(WNDCLASSEX);
	SR_wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC; // Class Style, CS_OWNDC - fixed non discardable/purgeable device context
	SR_wndclass.cbClsExtra = 0;
	SR_wndclass.cbWndExtra = 0;
	SR_wndclass.lpfnWndProc = WndProc; // long pointer function
	SR_wndclass.hInstance = hInstance;
	SR_wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);   // handle background
	SR_wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MY_ICON)); // IDI_APPLICATION MACRO - Identifier Icon application -> LPCTSTR - long pointer to constantly NULL terminated string
	// MAKEINTRESOURCE - make my resource integer equivalent
	// To provide user defined icon we will give hInstance that we created as first parameter

	SR_wndclass.hCursor = LoadCursor(NULL, IDC_ARROW); // IDC_ARROW - Indetifier cursor
	// To provide user defined icon we will give hInstance that we created as first parameter

	SR_wndclass.lpszClassName = SR_lpszAppName;
	SR_wndclass.lpszMenuName = NULL;
	SR_wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MY_ICON));

	// Register above WNDCLASS structure
	RegisterClassEx(&SR_wndclass); // return value is atom - immutable string goes to into mater table

	// Centering
	int SR_screenWidth = GetSystemMetrics(SM_CXSCREEN);	 // x of screen - SM - SystemMetrics CX - count of x
	int SR_screenHeight = GetSystemMetrics(SM_CYSCREEN); // y of screen - CY - count of y

	// create the window
	// CreateWindowEX is also there to use when we want give extra styles
	SR_hwnd = CreateWindowEx(WS_EX_APPWINDOW, // Extended window style -> App window -> having top most order of z
							 SR_lpszAppName,
							 TEXT("RTR7-015-Sagar-Raut:") TEXT(__FILE__),
							 WS_OVERLAPPEDWINDOW   // top window
								 | WS_CLIPCHILDREN // cut all children window
								 | WS_CLIPSIBLINGS // cut all siblings
								 | WS_VISIBLE,
							 SR_screenWidth / 2 - WIN_WIDTH / 2,   // x
							 SR_screenHeight / 2 - WIN_HEIGHT / 2, // y
							 WIN_WIDTH,							   // width
							 WIN_HEIGHT,						   // height
							 NULL,								   // parent process
							 NULL,								   // menu name
							 hInstance,							   // compulsory
							 NULL);								   // creation parameter long ptr void *

	// set global window handle
	SR_ghwnd = SR_hwnd;

	int SR_iResult = initialise();

	if (SR_iResult == -1)
	{
		fprintf(SR_gpFile, "SSR: initialise(): failed to get device context\n");
		DestroyWindow(SR_hwnd);
		SR_hwnd = NULL;
	}
	else if (SR_iResult == -2)
	{
		fprintf(SR_gpFile, "SSR: initialise(): failed to get pixel format\n");
		DestroyWindow(SR_hwnd);
		SR_hwnd = NULL;
	}
	else if (SR_iResult == -3)
	{
		fprintf(SR_gpFile, "SSR: initialise(): failed to set pixel format\n");
		DestroyWindow(SR_hwnd);
		SR_hwnd = NULL;
	}
	else if (SR_iResult == -4)
	{
		fprintf(SR_gpFile, "SSR: initialise() failed to get rendering context\n");
		DestroyWindow(SR_hwnd);
		SR_hwnd = NULL;
	}
	else if (SR_iResult == -5)
	{
		fprintf(SR_gpFile, "SSR: initialise() failed to switch current context to rendering context\n");
		DestroyWindow(SR_hwnd);
		SR_hwnd = NULL;
	}
	else if (SR_iResult == -6)
	{
		fprintf(SR_gpFile, "SSR: initialise() failed to load image texture\n");
		DestroyWindow(SR_hwnd);
		SR_hwnd = NULL;
	}
	else if (SR_iResult != 0)
	{
		fprintf(SR_gpFile, "SSR: WinMain(): initialise() failed\n");
		DestroyWindow(SR_hwnd);
		SR_hwnd = NULL;
	}
	else
	{
		fprintf(SR_gpFile, "SSR: WinMain(): initialise() succeeded\n");
	}

	// show window
	ShowWindow(SR_hwnd, iCmdShow);

	// update the window to paint its background
	UpdateWindow(SR_hwnd);

	SetForegroundWindow(SR_hwnd); // brings window to foreground
	SetFocus(SR_hwnd);			  // set focuns to our window

	// game loop
	while (SR_bDone == FALSE)
	{
		// PM_REMOVE - peek message remove
		if (PeekMessage(&SR_msg, NULL, 0, 0, PM_REMOVE))
		{
			if (SR_msg.message == WM_QUIT)
			{
				SR_bDone = TRUE;
			}
			else
			{
				TranslateMessage(&SR_msg);
				DispatchMessage(&SR_msg);
			}
		}
		else
		{
			if (SR_bActiveWindow == TRUE)
			{
				if (SR_bEscapeKeyIsPressed == TRUE)
				{
					SR_bDone = TRUE;
				}

				// render
				render();
				// update
				update();
			}
		}
	}

	// uninitialise
	uninitialise();

	return ((int)SR_msg.wParam);
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT CALLBACK WndProc(HWND SR_hwnd, UINT SR_iMsg, WPARAM wParam, LPARAM lParam)
{
	// local function declarations
	void resize(int, int); // width and height
	void toggleFullscreen(void);
	void uninitialise(void);

	if (ImGui_ImplWin32_WndProcHandler(SR_hwnd, SR_iMsg, wParam, lParam))
		return true;

	// code
	switch (SR_iMsg)
	{
	case WM_CREATE:
		memset(&SR_wpPrev, 0, sizeof(WINDOWPLACEMENT));
		SR_wpPrev.length = sizeof(WINDOWPLACEMENT);
		break;
	case WM_SETFOCUS:
		SR_bActiveWindow = TRUE;
		break;
	case WM_KILLFOCUS:
		SR_bActiveWindow = FALSE;
		break;
	case WM_SIZE:
		resize(LOWORD(lParam), HIWORD(lParam));
		break;
	case WM_KEYDOWN:
		switch (wParam)
		{
		case VK_ESCAPE:
			SR_bEscapeKeyIsPressed = TRUE;
			break;
		default:
			break;
		}
		break;
	case WM_CHAR:
		switch (wParam)
		{
		case 'F':
		case 'f':
			if (SR_bFullscreen == FALSE)
			{
				toggleFullscreen();
				SR_bFullscreen = TRUE;
			}
			else
			{
				toggleFullscreen();
				SR_bFullscreen = FALSE;
			}
			break;

		// Cases for camera position
		case 'X':
			if (positionX < 17.0f)
			{
				positionX = positionX + 0.05f;
			}
			break;
		case 'x':
			if (positionX > -17.0f)
			{
				positionX = positionX - 0.05f;
			}
			break;
		case 'Y':
			if (positionY < 17.0f)
			{
				positionY = positionY + 0.05f;
			}
			break;
		case 'y':
			if (positionY > -0.5f)
			{
				positionY = positionY - 0.05f;
			}
			break;
		case 'Z':
			if (positionZ < 17.0f)
			{
				positionZ = positionZ + 0.05f;
			}
			break;
		case 'z':
			if (positionZ > -17.0f)
			{
				positionZ = positionZ - 0.05f;
			}
			break;

		// cases for camera eye
		case 'A':
			if (eyeX < 17.0f)
			{
				eyeX = eyeX + 0.05f;
			}
			break;
		case 'a':
			if (eyeX > -17.0f)
			{
				eyeX = eyeX - 0.05f;
			}
			break;
		case 'B':
			if (eyeY < 17.0f)
			{
				eyeY = eyeY + 0.05f;
			}
			break;
		case 'b':
			if (eyeY > -0.5f)
			{
				eyeY = eyeY - 0.05f;
			}
			break;
		case 'C':
			if (eyeZ < 17.0f)
			{
				eyeZ = eyeZ + 0.05f;
			}
			break;
		case 'c':
			if (eyeZ > -17.0f)
			{
				eyeZ = eyeZ - 0.05f;
			}
			break;

		// Cases for camera up vector
		case 'U':
			upY = upY + 0.05f;
			if (upY > 17.0f)
				upY = 17.0f;
			break;
		case 'u':
			upY = upY - 0.05f;
			if (upY < -1.0f)
				upY = -1.0f;
			break;

		case 'V':
			upX = upX + 0.05f;
			if (upX > 17.0f)
				upX = 17.0f;
			break;
		case 'v':
			upX = upX - 0.05f;
			if (upX < -1.0f)
				upX = -1.0f;
			break;

		case 'W':
			upZ = upZ + 0.05f;
			if (upZ > 17.0f)
				upZ = 17.0f;
			break;
		case 'w':
			upZ = upZ - 0.05f;
			if (upZ < -1.0f)
				upZ = -1.0f;
			break;
		}
		break;
	case WM_CLOSE:
		uninitialise();
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	default:
		break;
	}

	return (DefWindowProc(SR_hwnd, SR_iMsg, wParam, lParam));
}

void toggleFullscreen(void)
{
	// variable declarations
	MONITORINFO SR_mi;

	// code
	if (SR_bFullscreen == FALSE)
	{
		SR_dwStyle = GetWindowLong(SR_ghwnd, GWL_STYLE); // get style of window from long parameter

		if (SR_dwStyle & WS_OVERLAPPEDWINDOW)
		{
			memset(&SR_mi, 0, sizeof(MONITORINFO));
			SR_mi.cbSize = sizeof(MONITORINFO);

			if (GetWindowPlacement(SR_ghwnd, &SR_wpPrev) && GetMonitorInfo(MonitorFromWindow(SR_ghwnd, MONITORINFOF_PRIMARY), &SR_mi))
			{
				SetWindowLong(SR_ghwnd, GWL_STYLE, SR_dwStyle & ~WS_OVERLAPPEDWINDOW);
				SetWindowPos(SR_ghwnd,
							 HWND_TOP,									   // set to top
							 SR_mi.rcMonitor.left,						   // RECT rc left point
							 SR_mi.rcMonitor.top,						   // top point
							 SR_mi.rcMonitor.right - SR_mi.rcMonitor.left, // width
							 SR_mi.rcMonitor.bottom - SR_mi.rcMonitor.top, // height
							 SWP_NOZORDER |								   // set window position no z order
								 SWP_FRAMECHANGED						   // set window position WM_NCCALCSIZE

				);
			}
		}

		ShowCursor(FALSE); // to hide cursor
	}
	else
	{
		SetWindowLong(SR_ghwnd, GWL_STYLE, SR_dwStyle | WS_OVERLAPPEDWINDOW);
		SetWindowPlacement(SR_ghwnd, &SR_wpPrev);
		SetWindowPos(SR_ghwnd, HWND_TOP, 0, 0, 0, 0,
					 SWP_NOMOVE |			 // Use window placement set by WindowPlacement
						 SWP_NOSIZE |		 // Use window size set by WindowPlacement
						 SWP_NOOWNERZORDER | // dont change order even if tooltip or dialg box changes
						 SWP_NOZORDER |		 // dont change order
						 SWP_FRAMECHANGED);

		ShowCursor(TRUE);
	}
}

int initialise(void)
{
	// function declarations
	void resize(int, int);
	void printGLInfo(void);

	BOOL loadGLTexturePNGFile(GLuint * tex, const char *imageFilePath);

	// variable declarations
	PIXELFORMATDESCRIPTOR SR_pfd;
	int SR_iPixelFormatIndex;

	// code
	memset(&SR_pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));

	SR_pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	SR_pfd.nVersion = 1; // conventional
	SR_pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	// PFD_DRAW_TO_WINDOW want to draw on window
	// PFD_DOUBLEBUFFER to use double for rendering fast and realistic to avoid lag (un-noticable) between two buffer rendering
	SR_pfd.iPixelType = PFD_TYPE_RGBA; // reg green blue alpha - transperancy
	SR_pfd.cRedBits = 8;
	SR_pfd.cGreenBits = 8;
	SR_pfd.cBlueBits = 8;
	SR_pfd.cAlphaBits = 8;
	SR_pfd.cDepthBits = 24;

	// ask for specialist
	SR_ghdc = GetDC(SR_ghwnd);

	if (SR_ghdc == NULL)
	{
		return -1;
	}

	// index of select pixel format is onebased
	SR_iPixelFormatIndex = ChoosePixelFormat(SR_ghdc, &SR_pfd);

	if (SR_iPixelFormatIndex == 0)
	{
		return -2;
	}

	if (SetPixelFormat(SR_ghdc, SR_iPixelFormatIndex, &SR_pfd) == FALSE)
	{
		return -3;
	}

	// use wgl to get rendering context of my set index
	SR_ghrc = wglCreateContext(SR_ghdc);

	if (SR_ghrc == NULL)
	{
		return -4;
	}

	// make SR_ghrc as current rendering context
	if (wglMakeCurrent(SR_ghdc, SR_ghrc) == FALSE)
	{
		return -5;
	}

	// printGLInfo
	printGLInfo();

	// enable depth
	glShadeModel(GL_SMOOTH); // shading smooth
	glClearDepth(1.0f);		 // reset all depth values to 1
	glEnable(GL_DEPTH_TEST); // depth test
	glDepthFunc(GL_LESS);
	glDepthFunc(GL_LEQUAL);				   // less than equal
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, // remove all the artifacts like distortion
		   GL_NICEST);					   // do it nicest

	// choose screen clearing color as blue
	// red green blue alpha
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // here we selected color to clear screen color

	// load textures
	if (loadGLTexturePNGFile(&directionBoardTexture, "./directionboard.png") == FALSE)
	{
		fprintf(SR_gpFile, "SSR: loadGLTexturePNGFile(): failed to load direction board texture\n");
		return -6;
	}

	// enable texturing
	glEnable(GL_TEXTURE_2D);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// imGUIcode
	IMGUI_CHECKVERSION();		  // check eader version and compiled ImGui source version.
	ImGui::CreateContext();		  // Create imgui Engine
	ImGuiIO &io = ImGui::GetIO(); // input output Object with refrence
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

	ImGui::StyleColorsDark();

	ImGui_ImplWin32_Init(SR_ghwnd);
	ImGui_ImplOpenGL3_Init("#version 460"); // openGL version

	// warmup resize
	resize(WIN_WIDTH, WIN_HEIGHT);

	return 0;
}

void printGLInfo(void)
{
	// code
	fprintf(SR_gpFile, "OpenGL Vendor: %s\n", glGetString(GL_VENDOR));
	fprintf(SR_gpFile, "OpenGL Renderer: %s\n", glGetString(GL_RENDERER));
	fprintf(SR_gpFile, "OpenGL Version: %s\n\n", glGetString(GL_VERSION));
}

BOOL loadGLTexturePNGFile(GLuint *tex, const char *imageFilePath)
{
	int width = 0, height = 0, component = 0;
	GLenum format = 0;

	unsigned char *data = stbi_load(imageFilePath, &width, &height, &component, 0);
	if (!data)
	{
		fprintf(SR_gpFile, "SSR: loadGLTexturePNGFile(): failed to load '%s': %s",
				imageFilePath,
				stbi_failure_reason());
		fflush(SR_gpFile);
		return (FALSE);
	}

	switch (component)
	{
	case 1:
		format = GL_LUMINANCE;
		break;
	case 2:
		format = GL_LUMINANCE_ALPHA;
		break;
	case 3:
		format = GL_RGB;
		break;
	case 4:
		format = GL_RGBA;
		break;
	default:
		stbi_image_free(data);
		return (FALSE);
	}

	GLint maxSize = 0;
	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxSize);
	if (width > maxSize || height > maxSize)
	{
		fprintf(SR_gpFile, "SSR: '%s' is %dx%d, max texture size is %d",
				imageFilePath,
				width, height, maxSize);
		fflush(SR_gpFile);
		stbi_image_free(data);
		return (FALSE);
	}

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	glGenTextures(1, tex);
	glBindTexture(GL_TEXTURE_2D, *tex);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

	// Anisotropic filtering (keeps flat textures sharp at low viewing angles)
	const char *ext = (const char *)glGetString(GL_EXTENSIONS);
	if (ext && strstr(ext, "GL_EXT_texture_filter_anisotropic"))
	{
		GLfloat maxAniso = 1.0f;
		glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &maxAniso);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, maxAniso);
		fprintf(SR_gpFile, "SSR: '%s' anisotropy set to %.1f", imageFilePath, maxAniso);
	}

	// Must come BEFORE glTexImage2D so mipmaps are built on upload
	glTexParameteri(GL_TEXTURE_2D, GL_GENERATE_MIPMAP, GL_TRUE);

	glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);

	glBindTexture(GL_TEXTURE_2D, 0);
	stbi_image_free(data);

	return (TRUE);
}

void resize(int width, int height)
{
	// code
	if (height <= 0)
	{
		height = 1; // in future while calculating perspective we will devide by height so to avoid divide by zero infinity
	}

	// to match left top of viewport to window
	glViewport(0, 0, (GLsizei)width, (GLsizei)height);
	// width and height are of size_t type varibales so we typecasted to GLsizei

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	// perspective projection
	gluPerspective(45.0f,							 // angle
				   (GLfloat)width / (GLfloat)height, // ratio of width and height
				   1.0f,							 // near
				   100.0f);							 // far
													 // this internally calls frustum
}

void render(void)
{
	// function declarations
	void renderRiver();
	void renderBridge();
	void renderCar();
	void kilometerMark();
	void renderDirectionBoard();

	// code
	glClear(GL_COLOR_BUFFER_BIT | // here we clear screen for which blue color was previously selected
			GL_DEPTH_BUFFER_BIT); // clear depth buffer using previous value specified for depth buffer

	ImGui_ImplOpenGL3_NewFrame();											   // check updated OpenGL seetings for every loop like current color, blend or not, which matrix, depth enable or not
	ImGui_ImplWin32_NewFrame();												   // Render Windows Data for every loop
	ImGui::SetNextWindowSize(ImVec2(300.0f, 2000.0f), ImGuiCond_FirstUseEver); // Windows Size and apply first time
	ImGui::NewFrame();														   // Create new command buffer and clean previous buffer like our OpenGL triangle draw in every loop

	ImGui::Begin("Camera");

	ImGui::SliderFloat("Camera X Position", &positionX, -10.0f, 10.0f);
	ImGui::SliderFloat("Camera Y Position", &positionY, -10.0f, 10.0f);
	ImGui::SliderFloat("Camera Z Position", &positionZ, -10.0f, 20.0f);

	ImGui::SliderFloat("Eye X", &eyeX, -10.0f, 10.0f);
	ImGui::SliderFloat("Eye Y", &eyeY, -10.0f, 10.0f);
	ImGui::SliderFloat("Eye Z", &eyeZ, -10.0f, 10.0f);

	ImGui::SliderFloat("Up X", &upX, -10.0f, 10.0f);
	ImGui::SliderFloat("Up Y", &upY, -10.0f, 10.0f);
	ImGui::SliderFloat("Up Z", &upZ, -10.0f, 10.0f);

	ImGui::End(); // UI Values Recoreded in the Command buffer

	ImGui::Render(); // Gngerate the Draw coomand menas log the below command

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	gluLookAt(positionX, positionY, positionZ, // position
			  eyeX, eyeY, eyeZ,				   // eye
			  upX, upY, upZ);				   // up vector

	// RIVER
	glPushMatrix();
	renderRiver();
	glPopMatrix();
	// RIVER

	// BRIDGE
	glPushMatrix();
	renderBridge();
	glPopMatrix();
	// BRIDGE

	// CAR
	glPushMatrix();
	glTranslatef(0.0f, 0.8f, moveCarAhead);
	glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
	renderCar();
	glPopMatrix();
	// CAR

	// // KilometerMark
	// kilometerMark();
	// // KilometerMark

	// directionboard
	glPushMatrix();
	glTranslatef(0.0f, 0.0f, -30.0f);
	renderDirectionBoard();
	glPopMatrix();
	// directionboard

	// Until this command excution all are the just insruction set or just command to excuate
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData()); // Acutall draw the command which is read by IMGUI:Render

	// do double buffering
	SwapBuffers(SR_ghdc);
}

void renderRiver()
{
	glColor3f(0.0f, 0.5f, 0.5f);

	// near part of the ground
	glBegin(GL_QUADS);
	// front
	glColor4f(0.0f, 0.0f, 0.2f, 0.5f);
	glVertex3f(100.0f, -1.0f, 20.0f);  // top-right of front
	glVertex3f(-100.0f, -1.0f, 20.0f); // top-left of front
	glVertex3f(-100.0f, -3.0f, 20.0f); // bottom-left of front
	glVertex3f(100.0f, -3.0f, 20.0f);  // bottom-right of front

	// right
	glColor3f(0.0f, 1.0f, 0.0f);
	glVertex3f(1.0f, -1.0f, -1.0f); // top-right of right
	glVertex3f(1.0f, -1.0f, 20.0f); // top-left of right
	glVertex3f(1.0f, -3.0f, 20.0f); // bottom-left of right
	glVertex3f(1.0f, -3.0f, -1.0f); // bottom-right of right

	// back
	glColor3f(0.0f, 0.0f, 0.2f);
	glVertex3f(100.0f, -1.0f, -1.0f);  // top-right of back
	glVertex3f(-100.0f, -1.0f, -1.0f); // top-left of back
	glVertex3f(-100.0f, -3.0f, -1.0f); // bottom-left of back
	glVertex3f(100.0f, -3.0f, -1.0f);  // bottom-right of back

	// left
	glColor3f(0.0f, 1.0f, 1.0f);
	glVertex3f(-1.0f, -1.0f, 1.0f);	 // top-right of left
	glVertex3f(-1.0f, -1.0f, -1.0f); // top-left of left
	glVertex3f(-1.0f, -3.0f, -1.0f); // bottom-left of left
	glVertex3f(-1.0f, -3.0f, 10.0f); // bottom-right of left

	// top
	glColor3f(0.18f, 0.55f, 0.18f);
	glVertex3f(100.0f, -1.0f, -1.0f);  // top-right of top
	glVertex3f(-100.0f, -1.0f, -1.0f); // top-left of top
	glVertex3f(-100.0f, -1.0f, 20.0f); // bottom-left of top
	glVertex3f(100.0f, -1.0f, 20.0f);  // bottom-right of top

	// bottom
	glColor3f(1.0f, 1.0f, 0.0f);
	glVertex3f(100.0f, -3.0f, 20.0f);  // top-right of bottom
	glVertex3f(-100.0f, -3.0f, 20.0f); // top-left of bottom
	glVertex3f(-100.0f, -3.0f, -1.0f); // bottom-left of bottom
	glVertex3f(100.0f, -3.0f, -1.0f);  // bottom-right of bottom

	glEnd();

	// far part of the ground
	glTranslatef(0.0f, 0.0f, -20.0f);
	glBegin(GL_QUADS);
	// front
	glColor4f(0.0f, 0.5f, 1.0f, 0.5f);
	glVertex3f(100.0f, -1.0f, 10.0f);	// top-right of front
	glVertex3f(-100.0f, -1.0f, 10.0f);	// top-left of front
	glVertex3f(-100.0f, -10.0f, 10.0f); // bottom-left of front
	glVertex3f(100.0f, -10.0f, 10.0f);	// bottom-right of front

	// right
	glColor3f(0.0f, 1.0f, 0.0f);
	glVertex3f(1.0f, -1.0f, -1.0f);	 // top-right of right
	glVertex3f(1.0f, -1.0f, 10.0f);	 // top-left of right
	glVertex3f(1.0f, -10.0f, 10.0f); // bottom-left of right
	glVertex3f(1.0f, -10.0f, -1.0f); // bottom-right of right

	// back
	glColor4f(0.0f, 0.0f, 0.2f, 0.5f);
	glVertex3f(100.0f, -1.0f, -1.0f);	// top-right of back
	glVertex3f(-100.0f, -1.0f, -1.0f);	// top-left of back
	glVertex3f(-100.0f, -10.0f, -1.0f); // bottom-left of back
	glVertex3f(100.0f, -10.0f, -1.0f);	// bottom-right of back

	// left
	glColor3f(0.0f, 1.0f, 1.0f);
	glVertex3f(-1.0f, -1.0f, 1.0f);	  // top-right of left
	glVertex3f(-1.0f, -1.0f, -1.0f);  // top-left of left
	glVertex3f(-1.0f, -10.0f, -1.0f); // bottom-left of left
	glVertex3f(-1.0f, -10.0f, 10.0f); // bottom-right of left

	// top
	glColor3f(0.18f, 0.55f, 0.18f);
	glVertex3f(1100.0f, -1.0f, -50.0f);	 // top-right of top
	glVertex3f(-1100.0f, -1.0f, -50.0f); // top-left of top
	glVertex3f(-100.0f, -1.0f, 10.0f);	 // bottom-left of top
	glVertex3f(100.0f, -1.0f, 10.0f);	 // bottom-right of top

	// bottom
	glColor3f(1.0f, 1.0f, 0.0f);
	glVertex3f(100.0f, -10.0f, 10.0f);	// top-right of bottom
	glVertex3f(-100.0f, -10.0f, 10.0f); // top-left of bottom
	glVertex3f(-100.0f, -10.0f, -1.0f); // bottom-left of bottom
	glVertex3f(100.0f, -10.0f, -1.0f);	// bottom-right of bottom

	glEnd();
}

void renderBridge()
{
	// function declarations
	void renderBridgeSides();
	void renderRoadCenterStripes();

	// Bridge road
	glBegin(GL_QUADS);
	glColor3f(0.25f, 0.25f, 0.25f);
	glVertex3f(10.0f, -0.99f, -70.0f);
	glVertex3f(-10.0f, -0.99f, -70.0f);
	glVertex3f(-10.0f, -0.99f, 20.0f);
	glVertex3f(10.0f, -0.99f, 20.0f);

	// Road side stripes
	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-8.5f, -0.98f, -70.0f);
	glVertex3f(-9.0f, -0.98f, -70.0f);
	glVertex3f(-9.0f, -0.98f, 20.0f);
	glVertex3f(-8.5f, -0.98f, 20.0f);

	glVertex3f(8.5f, -0.98f, -70.0f);
	glVertex3f(9.0f, -0.98f, -70.0f);
	glVertex3f(9.0f, -0.98f, 20.0f);
	glVertex3f(8.5f, -0.98f, 20.0f);

	glEnd();

	glPushMatrix();
	renderBridgeSides();
	// this was code for top section of bridge side
	// glScalef(0.75f, 0.75f, 0.75f);
	// glTranslatef(-3.0f, 3.0f, 0.0f);
	// renderBridgeSides();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(21.0f, 0.0f, 0.0f);
	renderBridgeSides();
	// this was code for top section of bridge side
	// glScalef(0.75f, 0.75f, 0.75f);
	// glTranslatef(-5.0f, 3.0f, 0.0f);
	// renderBridgeSides();
	glPopMatrix();

	// road centre strips
	glPushMatrix();
	renderRoadCenterStripes();
	glTranslatef(0.0f, 0.0f, -10.0f);
	renderRoadCenterStripes();
	glTranslatef(0.0f, 0.0f, -10.0f);
	renderRoadCenterStripes();
	glTranslatef(0.0f, 0.0f, -10.0f);
	renderRoadCenterStripes();
	glTranslatef(0.0f, 0.0f, -10.0f);
	renderRoadCenterStripes();
	glTranslatef(0.0f, 0.0f, -10.0f);
	renderRoadCenterStripes();
	glTranslatef(0.0f, 0.0f, -10.0f);
	renderRoadCenterStripes();
	glTranslatef(0.0f, 0.0f, -10.0f);
	renderRoadCenterStripes();
	glTranslatef(0.0f, 0.0f, -10.0f);
	renderRoadCenterStripes();
	glPopMatrix();
}

void renderRoadCenterStripes()
{
	glColor3f(1.0f, 1.0f, 1.0f);

	glBegin(GL_QUADS);

	// Center stripe
	glVertex3f(-0.25f, -0.97f, 15.0f);
	glVertex3f(0.25f, -0.97f, 15.0f);
	glVertex3f(0.25f, -0.97f, 20.0f);
	glVertex3f(-0.25f, -0.97f, 20.0f);

	glEnd();
}

void renderBridgeSides()
{
	void verticleRailingForBridge();

	// bridge sides
	glBegin(GL_QUADS);

	// top
	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-10.0f, 0.005f, -22.0f);
	glColor3f(0.9f, 0.9f, 0.9f);
	glVertex3f(-11.0f, 0.005f, -22.0f);
	glColor3f(0.8f, 0.8f, 0.8f);
	glVertex3f(-11.0f, 0.005f, 0.0f);
	glColor3f(0.7f, 0.7f, 0.7f);
	glVertex3f(-10.0f, 0.005f, 0.0f);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-10.0f, 0.005f, -22.0f);
	glColor3f(0.9f, 0.9f, 0.9f);
	glVertex3f(-10.0f, 0.005f, 0.0f);
	glColor3f(0.8f, 0.8f, 0.8f);
	glVertex3f(-10.0f, -0.99f, 0.0f);
	glColor3f(0.7f, 0.7f, 0.7f);
	glVertex3f(-10.0f, -0.99f, -22.0f);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-11.0f, 0.005f, -22.0f);
	glColor3f(0.9f, 0.9f, 0.9f);
	glVertex3f(-11.0f, 0.005f, 0.0f);
	glColor3f(0.8f, 0.8f, 0.8f);
	glVertex3f(-11.0f, -0.99f, 0.0f);
	glColor3f(0.7f, 0.7f, 0.7f);
	glVertex3f(-11.0f, -0.99f, -22.0f);

	glVertex3f(-11.0f, -0.99f, -22.0f);
	glVertex3f(-11.0f, -0.99f, 0.0f);
	glVertex3f(-10.0f, -0.99f, 0.0f);
	glVertex3f(-10.0f, -0.99f, -22.0f);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-11.0f, 0.005f, 0.0f);
	glColor3f(0.8f, 0.8f, 0.8f);
	glVertex3f(-10.0f, 0.005f, 0.0f);
	glColor3f(0.6f, 0.6f, 0.6f);
	glVertex3f(-10.0f, -0.99f, 0.0f);
	glColor3f(0.4f, 0.4f, 0.4f);
	glVertex3f(-11.0f, -0.99f, 0.0f);

	glEnd();

	glPushMatrix();
	glScalef(0.50f, 0.50f, 0.50f);
	glTranslatef(-10.5f, 0.0f, -20.0f);
	verticleRailingForBridge();
	glTranslatef(0.0f, 0.0f, 10.0f);
	verticleRailingForBridge();
	glTranslatef(0.0f, 0.0f, 10.0f);
	verticleRailingForBridge();
	glTranslatef(0.0f, 0.0f, 10.0f);
	verticleRailingForBridge();
	glTranslatef(0.0f, 0.0f, 10.0f);
	verticleRailingForBridge();

	glPopMatrix();
}

void verticleRailingForBridge()
{
	// Verticle railing for bridge
	glBegin(GL_QUADS);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-10.0f, 3.0f, -22.0f);
	glColor3f(0.9f, 0.9f, 0.9f);
	glVertex3f(-11.0f, 3.0f, -22.0f);
	glColor3f(0.8f, 0.8f, 0.8f);
	glVertex3f(-11.0f, 3.0f, -21.0f);
	glColor3f(0.7f, 0.7f, 0.7f);
	glVertex3f(-10.0f, 3.0f, -21.0f);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-10.0f, 3.0f, -22.0f);
	glColor3f(0.9f, 0.9f, 0.9f);
	glVertex3f(-10.0f, 3.0f, -21.0f);
	glColor3f(0.8f, 0.8f, 0.8f);
	glVertex3f(-10.0f, -0.99f, -21.0f);
	glColor3f(0.7f, 0.7f, 0.7f);
	glVertex3f(-10.0f, -0.99f, -22.0f);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-11.0f, 3.0f, -22.0f);
	glColor3f(0.9f, 0.9f, 0.9f);
	glVertex3f(-11.0f, 3.0f, -21.0f);
	glColor3f(0.8f, 0.8f, 0.8f);
	glVertex3f(-11.0f, -0.99f, -21.0f);
	glColor3f(0.7f, 0.7f, 0.7f);
	glVertex3f(-11.0f, -0.99f, -22.0f);

	glVertex3f(-11.0f, -0.99f, -22.0f);
	glVertex3f(-11.0f, -0.99f, -21.0f);
	glVertex3f(-10.0f, -0.99f, -21.0f);
	glVertex3f(-10.0f, -0.99f, -22.0f);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-11.0f, 3.0f, -21.0f);
	glColor3f(0.8f, 0.8f, 0.8f);
	glVertex3f(-10.0f, 3.0f, -21.0f);
	glColor3f(0.6f, 0.6f, 0.6f);
	glVertex3f(-10.0f, -0.99f, -21.0f);
	glColor3f(0.4f, 0.4f, 0.4f);
	glVertex3f(-11.0f, -0.99f, -21.0f);

	glEnd();
}

void kilometerMark()
{
	// Verticle railing for bridge
	glBegin(GL_QUADS);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-10.0f, 1.0f, 3.0f);
	glColor3f(0.9f, 0.9f, 0.9f);
	glVertex3f(-11.5f, 1.0f, 3.0f);
	glColor3f(0.8f, 0.8f, 0.8f);
	glVertex3f(-11.5f, 1.0f, 2.0f);
	glColor3f(0.7f, 0.7f, 0.7f);
	glVertex3f(-10.0f, 1.0f, 2.0f);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-10.0f, 1.0f, 3.0f);
	glColor3f(0.9f, 0.9f, 0.9f);
	glVertex3f(-10.0f, 1.0f, 2.0f);
	glColor3f(0.8f, 0.8f, 0.8f);
	glVertex3f(-10.0f, -0.99f, 2.0f);
	glColor3f(0.7f, 0.7f, 0.7f);
	glVertex3f(-10.0f, -0.99f, 3.0f);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-11.5f, 1.0f, 3.0f);
	glColor3f(0.9f, 0.9f, 0.9f);
	glVertex3f(-11.5f, 1.0f, 2.0f);
	glColor3f(0.8f, 0.8f, 0.8f);
	glVertex3f(-11.5f, -0.99f, 2.0f);
	glColor3f(0.7f, 0.7f, 0.7f);
	glVertex3f(-11.5f, -0.99f, 3.0f);

	glVertex3f(-11.5f, -0.99f, 3.0f);
	glVertex3f(-11.5f, -0.99f, 2.0f);
	glVertex3f(-10.0f, -0.99f, 2.0f);
	glVertex3f(-10.0f, -0.99f, 3.0f);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-11.5f, 1.0f, 2.0f);
	glColor3f(0.8f, 0.8f, 0.8f);
	glVertex3f(-10.0f, 1.0f, 2.0f);
	glColor3f(0.6f, 0.6f, 0.6f);
	glVertex3f(-10.0f, -0.99f, 2.0f);
	glColor3f(0.4f, 0.4f, 0.4f);
	glVertex3f(-11.5f, -0.99f, 2.0f);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-11.5f, 1.0f, 3.0f);
	glColor3f(0.8f, 0.8f, 0.8f);
	glVertex3f(-10.0f, 1.0f, 3.0f);
	glColor3f(0.6f, 0.6f, 0.6f);
	glVertex3f(-10.0f, -0.99f, 3.0f);
	glColor3f(0.4f, 0.4f, 0.4f);
	glVertex3f(-11.5f, -0.99f, 3.0f);

	glEnd();
}

void renderCar()
{
	void drawCylinder(float baseRadius, float topRadius, float height, int slices = 32, bool caps = true);

	glBegin(GL_QUADS);

	// CENTRE PART
	// front
	glColor3f(0.0f, 1.0f, 0.0f);
	glVertex3f(2.0f, 2.0f, 2.0f);  // top-right of front
	glVertex3f(-2.0f, 2.0f, 2.0f); // top-left of front
	glVertex3f(-2.0f, 0.5f, 2.0f); // bottom-left of front
	glVertex3f(2.0f, 0.5f, 2.0f);  // bottom-right of front

	// right
	glVertex3f(2.0f, 2.0f, -2.0f); // top-right of right
	glVertex3f(2.0f, 2.0f, 2.0f);  // top-left of right
	glVertex3f(2.0f, 0.5f, 2.0f);  // bottom-left of right
	glVertex3f(2.0f, 0.5f, -2.0f); // bottom-right of right

	// back
	// glColor3f(1.0f, 0.0f, 0.0f);	// red
	glVertex3f(2.0f, 2.0f, -2.0f);	// top-right of back
	glVertex3f(-2.0f, 2.0f, -2.0f); // top-left of back
	glVertex3f(-2.0f, 0.5f, -2.0f); // bottom-left of back
	glVertex3f(2.0f, 0.5f, -2.0f);	// bottom-right of back

	// left
	glColor3f(0.0f, 1.0f, 0.0f);
	glVertex3f(-2.0f, 2.0f, 2.0f);	// top-right of left
	glVertex3f(-2.0f, 2.0f, -2.0f); // top-left of left
	glVertex3f(-2.0f, 0.5f, -2.0f); // bottom-left of left
	glVertex3f(-2.0f, 0.5f, 2.0f);	// bottom-right of left

	// top
	// glColor3f(0.0f, 1.0f, 1.0f);
	glVertex3f(2.0f, 2.0f, -2.0f);	// top-right of top
	glVertex3f(-2.0f, 2.0f, -2.0f); // top-left of top
	glVertex3f(-2.0f, 2.0f, 2.0f);	// bottom-left of top
	glVertex3f(2.0f, 2.0f, 2.0f);	// bottom-right of top

	// bottom
	// glColor3f(1.0f, 0.0f, 2.0f);
	glVertex3f(2.0f, 0.5f, 2.0f);	// top-right of bottom
	glVertex3f(-2.0f, 0.5f, 2.0f);	// top-left of bottom
	glVertex3f(-2.0f, 0.5f, -2.0f); // bottom-left of bottom
	glVertex3f(2.0f, 0.5f, -2.0f);	// bottom-right of bottom

	// glEnd();

	// glBegin(GL_QUADS);

	// RIGHT PART
	glVertex3f(2.0f, 2.0f, -2.0f); // top-right of right
	glVertex3f(2.0f, 2.0f, 2.0f);  // top-left of right
	glVertex3f(3.5f, 0.5f, 2.0f);  // top-left of right
	glVertex3f(3.5f, 0.5f, -2.0f); // top-right of right

	// RIGHT FRONT PART
	// glColor3f(1.0f, 0.0f, 1.0f);

	// glColor3f(1.0f, 0.0f, 0.0f); // red
	glVertex3f(2.0f, 2.0f, 2.0f);
	glVertex3f(2.0f, 0.5f, 2.0f);
	glVertex3f(2.0f, 2.0f, 2.0f);
	glVertex3f(3.5f, 0.5f, 2.0f);

	// RIGHT BACK PART
	// glColor3f(1.0f, 0.0f, 0.0f); // red
	glVertex3f(2.0f, 2.0f, -2.0f);
	glVertex3f(2.0f, 0.5f, -2.0f);
	glVertex3f(2.0f, 2.0f, -2.0f);
	glVertex3f(3.5f, 0.5f, -2.0f);

	// LEFT PART
	glColor3f(0.0f, 1.0f, 0.0f);
	glVertex3f(-2.0f, 2.0f, 2.0f);	// top-right of left
	glVertex3f(-2.0f, 2.0f, -2.0f); // top-left of left
	glVertex3f(-3.5f, 0.5f, -2.0f); // top-left of left
	glVertex3f(-3.5f, 0.5f, 2.0f);	// top-right of left

	// LEFT FRONT PART
	// glColor3f(1.0f, 0.0f, 0.0f); // red
	glVertex3f(-2.0f, 2.0f, 2.0f);
	glVertex3f(-2.0f, 0.5f, 2.0f);
	glVertex3f(-2.0f, 2.0f, 2.0f);
	glVertex3f(-3.5f, 0.5f, 2.0f);

	// LEFT BACK PART
	// glColor3f(1.0f, 0.0f, 0.0f); // red
	glVertex3f(-2.0f, 2.0f, -2.0f);
	glVertex3f(-2.0f, 0.5f, -2.0f);
	glVertex3f(-2.0f, 2.0f, -2.0f);
	glVertex3f(-3.5f, 0.5f, -2.0f);

	glEnd();

	// BOTTOM BODY
	glColor3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_QUADS);

	// CENTRE PART
	// front
	// glColor3f(1.0f, 0.0f, 0.0f);
	glVertex3f(-3.5f, -1.0f, 2.0f);
	glVertex3f(5.5f, -1.0f, 2.0f);
	glVertex3f(5.5f, 0.0f, 2.0f);
	glVertex3f(-3.5f, 0.0f, 2.0f);

	// upper trapezoid
	glVertex3f(-3.5f, 0.0f, 2.0f);
	glVertex3f(5.5f, 0.0f, 2.0f);
	glVertex3f(5.0f, 0.5f, 2.0f);
	glVertex3f(-3.5f, 0.5f, 2.0f);

	// right
	// glColor3f(0.0f, 1.0f, 0.0f);
	glVertex3f(5.5f, -1.0f, 2.0f);
	glVertex3f(5.5f, -1.0f, -2.0f);
	glVertex3f(5.5f, 0.0f, -2.0f);
	glVertex3f(5.5f, 0.0f, 2.0f);

	// REAR CURVE
	// glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(5.5f, 0.0f, 2.0f);
	glVertex3f(5.5f, 0.0f, -2.0f);
	glVertex3f(5.0f, 0.5f, -2.0f);
	glVertex3f(5.0f, 0.5f, 2.0f);

	// back
	// glColor3f(0.0f, 0.0f, 1.0f);
	glVertex3f(5.5f, -1.0f, -2.0f);
	glVertex3f(-3.5f, -1.0f, -2.0f);
	glVertex3f(-3.5f, 0.0f, -2.0f);
	glVertex3f(5.5f, 0.0f, -2.0f);

	glVertex3f(5.5f, 0.0f, -2.0f);
	glVertex3f(-3.5f, 0.0f, -2.0f);
	glVertex3f(-3.5f, 0.5f, -2.0f);
	glVertex3f(5.0f, 0.5f, -2.0f);

	// left
	// glColor3f(1.0f, 1.0f, 0.0f);
	glVertex3f(-3.5f, -1.0f, -2.0f);
	glVertex3f(-3.5f, -1.0f, 2.0f);
	glVertex3f(-3.5f, 0.0f, 2.0f);
	glVertex3f(-3.5f, 0.0f, -2.0f);

	// FRONT CURVE
	// glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-3.5f, 0.0f, 2.0f);
	glVertex3f(-3.5f, 0.5f, 2.0f);
	glVertex3f(-3.5f, 0.5f, -2.0f);
	glVertex3f(-3.5f, 0.0f, -2.0f);

	// top
	glColor3f(0.28f, 0.30f, 0.33f);
	glVertex3f(-3.5f, 0.5f, 2.0f);
	glVertex3f(5.0f, 0.5f, 2.0f);
	glVertex3f(5.0f, 0.5f, -2.0f);
	glVertex3f(-3.5f, 0.5f, -2.0f);

	// bottom
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-3.5f, -1.0f, -2.0f);
	glVertex3f(5.5f, -1.0f, -2.0f);
	glVertex3f(5.5f, -1.0f, 2.0f);
	glVertex3f(-3.5f, -1.0f, 2.0f);

	glEnd();

	// LIGHTS
	glBegin(GL_QUADS);

	// glColor3f(1.0f, 0.0f, 0.0f);

	// glVertex3f(-3.502f, -0.2f, -0.5f);
	// glVertex3f(-3.502f, -0.2f, -1.5f);
	// glVertex3f(-3.502f, -0.7f, -1.5f);
	// glVertex3f(-3.502f, -0.7f, -0.5f);

	// glVertex3f(-3.502f, -0.2f, 0.7f);
	// glVertex3f(-3.502f, -0.2f, 1.7f);
	// glVertex3f(-3.502f, -0.7f, 1.7f);
	// glVertex3f(-3.502f, -0.7f, 0.7f);

	glColor3f(1.0f, 1.0f, 1.0f);

	glVertex3f(5.502f, -0.2f, -0.5f);
	glVertex3f(5.502f, -0.2f, -1.5f);
	glVertex3f(5.502f, -0.7f, -1.5f);
	glVertex3f(5.502f, -0.7f, -0.5f);

	glVertex3f(5.502f, -0.2f, 0.7f);
	glVertex3f(5.502f, -0.2f, 1.7f);
	glVertex3f(5.502f, -0.7f, 1.7f);
	glVertex3f(5.502f, -0.7f, 0.7f);

	glEnd();

	// WINDOWS

	glBegin(GL_QUADS);

	glColor3f(0.0f, 0.0f, 0.0f);

	// REAR WINDOW
	glColor3f(0.08f, 0.12f, 0.16f);
	glVertex3f(2.1f, 1.92f, -1.9f);
	glVertex3f(2.1f, 1.92f, 1.9f);
	glVertex3f(3.4f, 0.60f, 1.9f);
	glVertex3f(3.4f, 0.60f, -1.9f);

	// FRONT WINDOW
	glVertex3f(-2.1f, 1.92f, -1.9f);
	glVertex3f(-2.1f, 1.92f, 1.9f);
	glVertex3f(-3.4f, 0.60f, 1.9f);
	glVertex3f(-3.4f, 0.60f, -1.9f);

	glEnd();

	// WHEELS
	glPushMatrix();
	glTranslatef(3.5f, -1.0f, 1.755f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	// glRotatef(rotationOfWheel, 0.0f, 1.0f, 0.0f);
	glColor3f(0.1f, 0.1f, 0.1f);
	drawCylinder(0.8f, 0.8f, 0.5f, 40);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(3.5f, -1.0f, -1.755f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glColor3f(0.1f, 0.1f, 0.1f);
	drawCylinder(0.8f, 0.8f, 0.5f, 40);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-2.0f, -1.0f, 1.755f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glColor3f(0.1f, 0.1f, 0.1f);
	drawCylinder(0.8f, 0.8f, 0.5f, 40);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-2.0f, -1.0f, -1.755f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glColor3f(0.1f, 0.1f, 0.1f);
	drawCylinder(0.8f, 0.8f, 0.5f, 40);
	glPopMatrix();

	// STEPNEY
	glPushMatrix();
	glTranslatef(-3.8f, 0.5f, 0.0f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glColor3f(0.1f, 0.1f, 0.1f);
	glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
	drawCylinder(0.8f, 0.8f, 0.5f, 40);
	glPopMatrix();

	// EXHAUST
	// glPushMatrix();
	// glTranslatef(-5.5f, -1.0f, 1.5f);
	// glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	// glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
	// glColor3f(0.75f, 0.77f, 0.80f);
	// drawCylinder(0.2f, 0.2f, 0.5f, 40);
	// glPopMatrix();

	// NUMBER PLATES

	glBegin(GL_QUADS);
	glColor3f(0.90f, 0.90f, 0.88f); // Number plate white

	// Front number plate (+X side)
	glVertex3f(5.56f, -0.25f, -0.8f);
	glVertex3f(5.56f, -0.25f, 0.8f);
	glVertex3f(5.56f, -0.65f, 0.8f);
	glVertex3f(5.56f, -0.65f, -0.8f);

	// Rear number plate (-X side)
	glVertex3f(-3.56f, -0.25f, 0.8f);
	glVertex3f(-3.56f, -0.25f, -0.8f);
	glVertex3f(-3.56f, -0.65f, -0.8f);
	glVertex3f(-3.56f, -0.65f, 0.8f);

	glEnd();

	// FRONT WINDSHIELD WIPERS

	glColor3f(0.05f, 0.05f, 0.05f);
	glLineWidth(5.0f);

	glBegin(GL_LINES);

	// Front windshield wiper 1
	glVertex3f(2.65f, 1.35f, -1.3f);
	glVertex3f(2.65f, 1.35f, 0.0f);

	// Front windshield wiper 2
	glVertex3f(2.65f, 1.35f, 0.1f);
	glVertex3f(2.65f, 1.35f, 1.3f);

	glEnd();

	// REAR GLASS WIPERS

	glColor3f(0.05f, 0.05f, 0.05f);
	glLineWidth(4.0f);

	glBegin(GL_LINES);

	// Rear windshield wiper
	glVertex3f(-2.65f, 1.35f, -1.0f);
	glVertex3f(-2.65f, 1.35f, 1.0f);

	glEnd();

	// SIDE WINDOWS

	glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_DST_ALPHA);
	glDepthMask(GL_FALSE);

	glBegin(GL_QUADS);

	glColor3f(0.08f, 0.12f, 0.16f);

	// RIGHT SIDE FRONT WINDOW
	glVertex3f(-2.0f, 1.90f, 2.01f);
	glVertex3f(0.0f, 1.90f, 2.01f);
	glVertex3f(0.0f, 0.60f, 2.01f);
	glVertex3f(-3.25f, 0.60f, 2.01f);

	// RIGHT SIDE BACK WINDOW
	glVertex3f(0.2f, 1.90f, 2.01f);
	glVertex3f(2.0f, 1.90f, 2.01f);
	glVertex3f(3.25f, 0.60f, 2.01f);
	glVertex3f(0.2f, 0.60f, 2.01f);

	// LEFT SIDE FRONT WINDOW
	glVertex3f(-2.0f, 1.90f, -2.01f);
	glVertex3f(0.0f, 1.90f, -2.01f);
	glVertex3f(0.0f, 0.60f, -2.01f);
	glVertex3f(-3.25f, 0.60f, -2.01f);

	// LEFT SIDE BACK WINDOW
	glVertex3f(0.2f, 1.90f, -2.01f);
	glVertex3f(2.0f, 1.90f, -2.01f);
	glVertex3f(3.25f, 0.60f, -2.01f);
	glVertex3f(0.2f, 0.60f, -2.01f);

	glEnd();

	glPopAttrib();
}

void renderDirectionBoard()
{
	// function declaration
	void drawCylinder(float baseRadius, float topRadius, float height, int slices, bool caps);
	void renderActualDirectionBoard();

	renderActualDirectionBoard();

	glPushMatrix();
	glTranslatef(-12.0f, 0.0f, 0.0f);
	glColor3f(0.74f, 0.76f, 0.78f);
	drawCylinder(0.8f, 0.8f, 20.0f, 40, FALSE);
	glTranslatef(24.0f, 0.0f, 0.0f);
	drawCylinder(0.8f, 0.8f, 20.0f, 40, FALSE);
	glPopMatrix();
}

void renderActualDirectionBoard()
{
	glPushMatrix();
	glTranslatef(0.0f, 10.0f, 0.8f);

	glBindTexture(GL_TEXTURE_2D, directionBoardTexture);

	glBegin(GL_QUADS);
	glColor3f(1.0f, 1.0f, 1.0f);
	// front
	// glColor3f(1.0f, 0.0f, 0.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(15.0f, 1.0f, 0.1f); // top-right of front
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-15.0f, 1.0f, 0.1f); // top-left of front
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-15.0f, -1.0f, 0.1f); // bottom-left of front
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(15.0f, -1.0f, 0.1f); // bottom-right of front

	// right
	// glColor3f(0.0f, 1.0f, 0.0f);
	glVertex3f(15.0f, 1.0f, -0.0001f);	// top-right of right
	glVertex3f(15.0f, 1.0f, 0.0001f);	// top-left of right
	glVertex3f(15.0f, -1.0f, 0.0001f);	// bottom-left of right
	glVertex3f(15.0f, -1.0f, -0.0001f); // bottom-right of right

	// back
	// glColor3f(0.0f, 0.0f, 1.0f);
	glVertex3f(15.0f, 1.0f, -0.0001f);	 // top-right of back
	glVertex3f(-15.0f, 1.0f, -0.0001f);	 // top-left of back
	glVertex3f(-15.0f, -1.0f, -0.0001f); // bottom-left of back
	glVertex3f(15.0f, -1.0f, -0.0001f);	 // bottom-right of back

	// left
	// glColor3f(0.0f, 1.0f, 1.0f);
	glVertex3f(-15.0f, 1.0f, 0.0001f);	 // top-right of left
	glVertex3f(-15.0f, 1.0f, -0.0001f);	 // top-left of left
	glVertex3f(-15.0f, -1.0f, -0.0001f); // bottom-left of left
	glVertex3f(-15.0f, -1.0f, 0.0001f);	 // bottom-right of left

	// top
	// glColor3f(1.0f, 0.0f, 1.0f);
	glVertex3f(15.0f, 1.0f, -0.0001f);	// top-right of top
	glVertex3f(-15.0f, 1.0f, -0.0001f); // top-left of top
	glVertex3f(-15.0f, 1.0f, 0.0001f);	// bottom-left of top
	glVertex3f(15.0f, 1.0f, 0.0001f);	// bottom-right of top

	// bottom
	// glColor3f(1.0f, 1.0f, 0.0f);
	glVertex3f(15.0f, -1.0f, 0.0001f);	 // top-right of bottom
	glVertex3f(-15.0f, -1.0f, 0.0001f);	 // top-left of bottom
	glVertex3f(-15.0f, -1.0f, -0.0001f); // bottom-left of bottom
	glVertex3f(15.0f, -1.0f, -0.0001f);	 // bottom-right of bottom

	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix();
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

	// SIDE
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

	// TOP CAP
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

	// BOTTOM CAP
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

void update(void)
{
	moveCarAhead = moveCarAhead - 0.002f;

	if (moveCarAhead <= -70.0f)
	{
		moveCarAhead = 20.0f;
	}
}

void uninitialise(void)
{
	// code
	// if exiting in fullscreen first restore and then proceed
	if (SR_bFullscreen == TRUE)
	{
		toggleFullscreen();
		SR_bFullscreen = FALSE;
	}

	if (directionBoardTexture)
	{
		glDeleteTextures(1, &directionBoardTexture);
		directionBoardTexture = 0;
	}

	// first check the current context and if it is then unmake it
	if (wglGetCurrentContext() == SR_ghrc)
	{
		wglMakeCurrent(NULL, NULL);

		// now destroy the rendering context
		if (SR_ghrc)
		{
			wglDeleteContext(SR_ghrc);
			SR_ghrc = NULL;
		}

		// release the device context
		if (SR_ghdc)
		{
			ReleaseDC(SR_ghwnd, SR_ghdc);
			SR_ghdc = NULL;
		}
	}

	// destroy window
	if (SR_ghwnd)
	{
		DestroyWindow(SR_ghwnd);
		SR_ghwnd = NULL;
	}

	// close log file
	if (SR_gpFile)
	{
		fprintf(SR_gpFile, "\nSSR: Program successfully terminated.\n");
		fclose(SR_gpFile);
		SR_gpFile = NULL;
	}
}
