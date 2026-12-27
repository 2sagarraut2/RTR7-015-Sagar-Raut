// header files
#include <windows.h>
#include <stdio.h>	// For file I/O
#include <stdlib.h> // For exit(0)
#include <string.h>
#include <math.h>
// OpenGL related header files
#include <gl\GL.h>	// inside include path gl directory inside which GL.h file
#include <gl\GLU.h> // Graphic library utility functions header file

#include "OGL.h"
#include "OldCar.h" // the old car: renderOldCar(), updateOldCar(), drawCylinder()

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

// texture variable
GLuint desktopTexture = 0;
GLuint keyboardTexture = 0;
GLuint phoneTexture = 0;
GLuint mouseTexture = 0;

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
GLfloat positionY = 1.5f;
GLfloat positionZ = 30.0f;

GLfloat eyeX = 0.0f;
GLfloat eyeY = 3.0f;
GLfloat eyeZ = 0.0f;

GLfloat upX = 0.0f;
GLfloat upY = 1.0f;
GLfloat upZ = 0.0f;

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
	glShadeModel(GL_SMOOTH);			   // shading smooth
	glClearDepth(1.0f);					   // reset all depth values to 1
	glEnable(GL_DEPTH_TEST);			   // depth test
	glDepthFunc(GL_LEQUAL);				   // less than equal
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, // remove all the artifacts like distortion
		   GL_NICEST);					   // do it nicest

	// one sun-like light for the car. its parameters are set once here
	// (modelview is still identity, so the position is a WORLD position);
	// renderOldCar() switches GL_LIGHTING on/off around the car only
	GLfloat lightPos[] = {8.0f, 14.0f, 4.0f, 1.0f};	  // high up, in front of the car
	GLfloat lightAmb[] = {0.75f, 0.75f, 0.75f, 1.0f}; // HIGH ambient: almost flat colour
	GLfloat lightDif[] = {0.3f, 0.3f, 0.3f, 1.0f};	  // LOW diffuse: only a touch of
	// shading, so a face looking at the light and a face looking away are
	// almost the same shade (no neon-bright vs dark-green mismatch)
	glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
	glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmb);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDif);
	glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE); // light faces seen from inside too

	// VERY subtle highlight only. Strong specular was projecting hot
	// patches onto the faces angled toward the light (the A/C-pillar
	// wedges) and made those faces look like a different colour.
	// 0.02 + wide spread: leaves only the tiniest sheen on the
	// head/taillamps, nothing that can blow out the body panels.
	GLfloat spec[] = {0.02f, 0.02f, 0.02f, 1.0f};
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 8.0f);

	// choose screen clearing color as blue
	// red green blue alpha
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // here we selected color to clear screen color

	// load textures
	if (loadGLTexturePNGFile(&desktopTexture, "./desktop.png") == FALSE)
	{
		fprintf(SR_gpFile, "SSR: loadGLTexturePNGFile(): failed to load desktop texture\n");
		return -6;
	}

	if (loadGLTexturePNGFile(&keyboardTexture, "./keyboard.png") == FALSE)
	{
		fprintf(SR_gpFile, "SSR: loadGLTexturePNGFile(): failed to load keyboard texture\n");
		return -7;
	}

	if (loadGLTexturePNGFile(&phoneTexture, "./message.png") == FALSE)
	{
		fprintf(SR_gpFile, "SSR: loadGLTexturePNGFile(): failed to load phone texture\n");
		return -8;
	}

	if (loadGLTexturePNGFile(&mouseTexture, "./mouse.png") == FALSE)
	{
		fprintf(SR_gpFile, "SSR: loadGLTexturePNGFile(): failed to load mouse texture\n");
		return -8;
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
	void renderFloorAndWalls();
	void renderFullCar();
	void renderOldCar();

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

	// glPushMatrix();
	// renderFloorAndWalls();
	// glPopMatrix();

	glPushMatrix();
	glScalef(1.0f, 1.0f, 1.0f); // scale 0 here was hiding the whole car
	// renderFullCar(); // our car - swap the two calls to switch cars
	renderOldCar(); // the old (reference) car, rebuilt hollow + gapless
	glPopMatrix();

	// Until this command excution all are the just insruction set or just command to excuate
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData()); // Acutall draw the command which is read by IMGUI:Render

	// do double buffering
	SwapBuffers(SR_ghdc);
}

void renderFullCar()
{
	glBegin(GL_QUADS);

	// BOTTOM PART OF THE CAR
	// actual bottom layer
	glColor3f(0.08f, 0.08f, 0.08f);
	glNormal3f(0.0f, -1.0f, 0.0f); // bottom faces down
	glVertex3f(-2.0f, -1.0f, 0.0f);
	glVertex3f(-2.0f, -1.0f, 8.5f);
	glVertex3f(2.0f, -1.0f, 8.5f);
	glVertex3f(2.0f, -1.0f, 0.0f);

	// bottom front slated part
	glColor3f(0.35f, 0.35f, 0.35f);
	glNormal3f(0.0f, -0.857f, -0.514f); // slants down / forward
	glVertex3f(-2.0f, -1.0f, 0.0f);
	glVertex3f(2.0f, -1.0f, 0.0f);
	glVertex3f(2.0f, -0.7f, -0.5f);
	glVertex3f(-2.0f, -0.7f, -0.5f);

	// bottom back slanted part
	glColor3f(0.35f, 0.35f, 0.35f);
	glNormal3f(0.0f, -0.555f, 0.832f); // slants down / backward
	glVertex3f(-2.0f, -1.0f, 8.5f);
	glVertex3f(2.0f, -1.0f, 8.5f);
	glVertex3f(2.0f, -0.7f, 8.7f);
	glVertex3f(-2.0f, -0.7f, 8.7f);

	// BONET PART
	// actual bonet
	glColor3f(0.75f, 0.76f, 0.78f);
	glNormal3f(0.0f, 1.0f, 0.0f); // bonet faces up
	glVertex3f(-2.0f, 0.5f, 0.0f);
	glVertex3f(-2.0f, 0.5f, 2.5f);
	glVertex3f(2.0f, 0.5f, 2.5f);
	glVertex3f(2.0f, 0.5f, 0.0f);

	// bonet front top slanted part
	glColor3f(0.75f, 0.76f, 0.78f);
	glNormal3f(0.0f, 0.707f, -0.707f); // slants up / forward
	glVertex3f(-2.0f, 0.5f, 0.0f);
	glVertex3f(2.0f, 0.5f, 0.0f);
	glVertex3f(2.0f, 0.3f, -0.2f);
	glVertex3f(-2.0f, 0.3f, -0.2f);

	// bonet front part - grills will go here
	glColor3f(0.05f, 0.05f, 0.05f);
	glNormal3f(0.0f, 0.287f, -0.958f); // grill faces forward
	glVertex3f(2.0f, 0.3f, -0.2f);
	glVertex3f(-2.0f, 0.3f, -0.2f);
	glVertex3f(-2.0f, -0.7f, -0.5f);
	glVertex3f(2.0f, -0.7f, -0.5f);

	// TOP PART
	// actual top part
	glColor3f(0.75f, 0.76f, 0.78f);
	glNormal3f(0.0f, 1.0f, 0.0f); // roof faces up
	glVertex3f(-2.0f, 2.0f, 3.5f);
	glVertex3f(-2.0f, 2.0f, 8.5f);
	glVertex3f(2.0f, 2.0f, 8.5f);
	glVertex3f(2.0f, 2.0f, 3.5f);

	// top back slanted edge
	glColor3f(0.75f, 0.76f, 0.78f);
	glNormal3f(0.0f, 0.707f, 0.707f); // slants up / backward
	glVertex3f(-2.0f, 2.0f, 8.5f);
	glVertex3f(2.0f, 2.0f, 8.5f);
	glVertex3f(2.0f, 1.8f, 8.7f);
	glVertex3f(-2.0f, 1.8f, 8.7f);

	// top left side
	glColor3f(0.75f, 0.76f, 0.78f);
	glNormal3f(-1.0f, 0.0f, 0.0f); // faces left
	glVertex3f(-2.0f, 1.8f, 3.4f);
	glVertex3f(-2.0f, 1.8f, 8.7f);
	glVertex3f(-2.0f, 2.0f, 8.5f);
	glVertex3f(-2.0f, 2.0f, 3.5f);

	// top right side
	glColor3f(0.75f, 0.76f, 0.78f);
	glNormal3f(1.0f, 0.0f, 0.0f); // faces right
	glVertex3f(2.0f, 1.8f, 3.4f);
	glVertex3f(2.0f, 1.8f, 8.7f);
	glVertex3f(2.0f, 2.0f, 8.5f);
	glVertex3f(2.0f, 2.0f, 3.5f);

	// BACK PART
	// rear glass top border
	glColor3f(0.03f, 0.03f, 0.03f);
	glNormal3f(0.0f, 0.0f, 1.0f); // faces back
	glVertex3f(2.0f, 1.8f, 8.7f);
	glVertex3f(-2.0f, 1.8f, 8.7f);
	glVertex3f(-2.0f, 1.6f, 8.7f);
	glVertex3f(2.0f, 1.6f, 8.7f);

	// rear glass bottom border
	glColor3f(0.75f, 0.76f, 0.78f);
	glNormal3f(0.0f, 0.0f, 1.0f); // faces back
	glVertex3f(2.0f, 0.7f, 8.7f);
	glVertex3f(-2.0f, 0.7f, 8.7f);
	glVertex3f(-2.0f, -0.7f, 8.7f);
	glVertex3f(2.0f, -0.7f, 8.7f);

	// rear glass right border
	glColor3f(0.03f, 0.03f, 0.03f);
	glNormal3f(0.0f, 0.0f, 1.0f); // faces back
	glVertex3f(2.0f, 1.8f, 8.7f);
	glVertex3f(1.8f, 1.8f, 8.7f);
	glVertex3f(1.8f, 0.7f, 8.7f);
	glVertex3f(2.0f, 0.7f, 8.7f);

	// back window back side right broder
	glColor3f(0.12f, 0.12f, 0.12f);
	glNormal3f(1.0f, 0.0f, 0.0f); // faces right
	glVertex3f(2.0f, 1.8f, 8.7f);
	glVertex3f(2.0f, 1.8f, 8.0f);
	glVertex3f(2.0f, 0.5f, 8.0f);
	glVertex3f(2.0f, 0.5f, 8.7f);

	// back window back side left broder
	glColor3f(0.12f, 0.12f, 0.12f);
	glNormal3f(-1.0f, 0.0f, 0.0f); // faces left
	glVertex3f(-2.0f, 1.8f, 8.7f);
	glVertex3f(-2.0f, 1.8f, 8.0f);
	glVertex3f(-2.0f, 0.5f, 8.0f);
	glVertex3f(-2.0f, 0.5f, 8.7f);

	// B Piller left side
	glColor3f(0.03f, 0.03f, 0.03f);
	glNormal3f(-1.0f, 0.0f, 0.0f); // faces left
	glVertex3f(-2.0f, 1.8f, 5.9f);
	glVertex3f(-2.0f, 1.8f, 5.3f);
	glVertex3f(-2.0f, 0.7f, 5.3f);
	glVertex3f(-2.0f, 0.7f, 5.9f);

	// B Piller right side
	glColor3f(0.03f, 0.03f, 0.03f);
	glNormal3f(1.0f, 0.0f, 0.0f); // faces right
	glVertex3f(2.0f, 1.8f, 5.9f);
	glVertex3f(2.0f, 1.8f, 5.3f);
	glVertex3f(2.0f, 0.7f, 5.3f);
	glVertex3f(2.0f, 0.7f, 5.9f);

	// rear glass left border
	glColor3f(0.03f, 0.03f, 0.03f);
	glNormal3f(0.0f, 0.0f, 1.0f); // faces back
	glVertex3f(-2.0f, 1.8f, 8.7f);
	glVertex3f(-1.8f, 1.8f, 8.7f);
	glVertex3f(-1.8f, 0.7f, 8.7f);
	glVertex3f(-2.0f, 0.7f, 8.7f);

	// Front Windshield border
	glColor3f(0.03f, 0.03f, 0.03f);
	glNormal3f(0.0f, 0.555f, -0.832f); // windshield plane, faces up / forward (all 4 borders)
	// glVertex3f(2.0f, 2.0f, 3.5f);
	// glVertex3f(-2.0f, 2.0f, 3.5f);
	// glVertex3f(2.0f, 0.5f, 2.5f);
	// glVertex3f(-2.0f, 0.5f, 2.5f);

	// right side Windshield border
	glVertex3f(1.8f, 2.0f, 3.5f);
	glVertex3f(2.0f, 2.0f, 3.5f);
	glVertex3f(2.0f, 0.5f, 2.5f);
	glVertex3f(1.8f, 0.5f, 2.5f);

	// left side windshield border
	glVertex3f(-2.0f, 2.0f, 3.5f);
	glVertex3f(-1.8f, 2.0f, 3.5f);
	glVertex3f(-1.8f, 0.5f, 2.5f);
	glVertex3f(-2.0f, 0.5f, 2.5f);

	// top windshield border
	glVertex3f(-2.0f, 2.0f, 3.5f);
	glVertex3f(2.0f, 2.0f, 3.5f);
	glVertex3f(2.0f, 1.8f, 3.4f);
	glVertex3f(-2.0f, 1.8f, 3.4f);

	// bottom windshield border
	glVertex3f(-2.0f, 0.7f, 2.6f);
	glVertex3f(2.0f, 0.7f, 2.6f);
	glVertex3f(2.0f, 0.5f, 2.5f);
	glVertex3f(-2.0f, 0.5f, 2.5f);

	glEnd();

	glBegin(GL_POLYGON);

	// BONET SIDE PARTS
	// bonet right side part
	glColor3f(0.75f, 0.76f, 0.78f);
	glNormal3f(1.0f, 0.0f, 0.0f); // right side faces right
	glVertex3f(2.0f, 0.5f, 8.7f);
	glVertex3f(2.0f, 0.5f, 0.0f);
	glVertex3f(2.0f, 0.3f, -0.2f);
	glVertex3f(2.0f, -0.7f, -0.5f);
	glVertex3f(2.0f, -1.0f, 0.0f);
	glVertex3f(2.0f, -1.0f, 0.5f);
	glVertex3f(2.0f, -1.0f, 8.5f);
	glVertex3f(2.0f, -0.7f, 8.7f);

	glEnd();

	// side window right side bottom border
	glBegin(GL_QUADS);
	glColor3f(0.03f, 0.03f, 0.03f);
	glNormal3f(1.0f, 0.0f, 0.0f); // faces right
	glVertex3f(2.0f, 0.5f, 8.0f);
	glVertex3f(2.0f, 0.7f, 8.0f);
	glVertex3f(2.0f, 0.7f, 2.6f);
	glVertex3f(2.0f, 0.5f, 2.5f);

	glEnd();

	// side window left side bottom border
	glBegin(GL_QUADS);
	glNormal3f(-1.0f, 0.0f, 0.0f); // faces left
	glVertex3f(-2.0f, 0.5f, 8.0f);
	glVertex3f(-2.0f, 0.7f, 8.0f);
	glVertex3f(-2.0f, 0.7f, 2.6f);
	glVertex3f(-2.0f, 0.5f, 2.5f);

	// side window front left side border
	// glColor3f(1.0f, 0.0f, 0.0f);
	glVertex3f(-2.0f, 1.8f, 3.4f);
	// glColor3f(0.0f, 1.0f, 0.0f);
	glVertex3f(-2.0f, 0.7f, 2.6f);
	// glColor3f(0.0f, 0.0f, 1.0f);
	glVertex3f(-2.0f, 0.7f, 2.8f);
	// glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-2.0f, 1.8f, 3.6f);

	// side window front right side border
	glNormal3f(1.0f, 0.0f, 0.0f); // faces right
	glVertex3f(2.0f, 1.8f, 3.4f);
	glVertex3f(2.0f, 0.7f, 2.6f);
	glVertex3f(2.0f, 0.7f, 2.8f);
	glVertex3f(2.0f, 1.8f, 3.6f);

	glEnd();

	glBegin(GL_POLYGON);

	// // bonet left side part
	glColor3f(0.75f, 0.76f, 0.78f);
	glNormal3f(-1.0f, 0.0f, 0.0f); // left side faces left
	glVertex3f(-2.0f, 0.5f, 8.7f);
	glVertex3f(-2.0f, 0.5f, 0.0f);
	glVertex3f(-2.0f, 0.3f, -0.2f);
	glVertex3f(-2.0f, -0.7f, -0.5f);
	glVertex3f(-2.0f, -1.0f, 0.0f);
	glVertex3f(-2.0f, -1.0f, 0.5f);
	glVertex3f(-2.0f, -1.0f, 8.5f);
	glVertex3f(-2.0f, -0.7f, 8.7f);

	glEnd();

	glBegin(GL_QUADS);

	// actual windshield glass
	glColor4f(0.02f, 0.03f, 0.04f, 0.92f); // heavily tinted privacy glass, inside not visible
	glNormal3f(0.0f, 0.555f, -0.832f);	   // faces up / forward
	glVertex3f(1.8f, 1.8f, 3.4f);
	glVertex3f(-1.8f, 1.8f, 3.4f);
	glVertex3f(-1.8f, 0.7f, 2.6f);
	glVertex3f(1.8f, 0.7f, 2.6f);

	glEnd();

	glBegin(GL_QUADS);

	// SIDE WINDOW GLASS
	glColor4f(0.02f, 0.03f, 0.04f, 0.92f); // heavily tinted privacy glass, inside not visible

	// front right side window glass
	glNormal3f(1.0f, 0.0f, 0.0f); // faces right
	glVertex3f(2.0f, 1.8f, 3.6f);
	glVertex3f(2.0f, 0.7f, 2.8f);
	glVertex3f(2.0f, 0.7f, 5.3f);
	glVertex3f(2.0f, 1.8f, 5.3f);

	// rear right side window glass
	glNormal3f(1.0f, 0.0f, 0.0f); // faces right
	glVertex3f(2.0f, 1.8f, 5.9f);
	glVertex3f(2.0f, 1.8f, 8.0f);
	glVertex3f(2.0f, 0.7f, 8.0f);
	glVertex3f(2.0f, 0.7f, 5.9f);

	// front left side window glass
	glNormal3f(-1.0f, 0.0f, 0.0f); // faces left
	glVertex3f(-2.0f, 1.8f, 3.6f);
	glVertex3f(-2.0f, 0.7f, 2.8f);
	glVertex3f(-2.0f, 0.7f, 5.3f);
	glVertex3f(-2.0f, 1.8f, 5.3f);

	// rear left side window glass
	glNormal3f(-1.0f, 0.0f, 0.0f); // faces left
	glVertex3f(-2.0f, 1.8f, 5.9f);
	glVertex3f(-2.0f, 1.8f, 8.0f);
	glVertex3f(-2.0f, 0.7f, 8.0f);
	glVertex3f(-2.0f, 0.7f, 5.9f);

	glEnd();

	glBegin(GL_QUADS);

	// REAR GLASS OF THE CAR
	glColor4f(0.02f, 0.03f, 0.04f, 0.92f); // heavily tinted privacy glass, inside not visible
	glNormal3f(0.0f, 0.0f, 1.0f);		   // faces back
	glVertex3f(1.8f, 1.6f, 8.7f);
	glVertex3f(-1.8f, 1.6f, 8.7f);
	glVertex3f(-1.8f, 0.7f, 8.7f);
	glVertex3f(1.8f, 0.7f, 8.7f);

	glEnd();
}

// wheel spin angle in degrees, advanced by update() every frame so the
// four road wheels keep rotating on screen
void update(void)
{
	updateOldCar(); // advance SR_fWheelRotation so the road wheels spin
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

	if (desktopTexture)
	{
		glDeleteTextures(1, &desktopTexture);
		desktopTexture = 0;
	}

	if (keyboardTexture)
	{
		glDeleteTextures(1, &keyboardTexture);
		keyboardTexture = 0;
	}

	if (phoneTexture)
	{
		glDeleteTextures(1, &phoneTexture);
		phoneTexture = 0;
	}

	if (mouseTexture)
	{
		glDeleteTextures(1, &mouseTexture);
		mouseTexture = 0;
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
