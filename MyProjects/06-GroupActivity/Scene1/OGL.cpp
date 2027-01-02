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
GLfloat positionZ = 15.0f;

GLfloat eyeX = 0.0f;
GLfloat eyeY = 3.0f;
GLfloat eyeZ = 0.0f;

GLfloat upX = 0.0f;
GLfloat upY = 1.0f;
GLfloat upZ = 0.0f;

BOOL isMessageReceived = 0;
DWORD msgVibeUntil = 0;
DWORD msgLightUntil = 0;

// night -> morning sky (renderBackdrop)
DWORD SR_dwSunriseStart = 0; // tick sunrise began (0 = still night)
GLfloat SR_fDayLight = 0.0f; // sky fade: 0 = night, 1 = full morning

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

		case 'M':
		case 'm':
		{
			DWORD now = GetTickCount();
			isMessageReceived = TRUE;
			msgVibeUntil = now + 420;
			msgLightUntil = now + 10000;
			break;
		}

		// sky time of day
		case 'S':
		case 's':
			// start the sunrise - sky fades night -> morning over 10 s
			SR_dwSunriseStart = GetTickCount();
			break;
		case 'N':
		case 'n':
			// back to night
			SR_dwSunriseStart = 0;
			SR_fDayLight = 0.0f;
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
	void renderHouseDecor();
	void renderBed();
	void renderSideTable();
	void renderCharacter();
	void drawMonitor();
	void drawPhone();
	void drawChair();
	void renderBackdrop();

	// code
	glClear(GL_COLOR_BUFFER_BIT | // here we clear screen for which blue color was previously selected
			GL_DEPTH_BUFFER_BIT); // clear depth buffer using previous value specified for depth buffer

	renderBackdrop();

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

	glPushMatrix();
	renderFloorAndWalls();
	glPopMatrix();

	// house decoration
	glPushMatrix();
	renderHouseDecor();
	glPopMatrix();

	// renderBed();

	glPushMatrix();
	glScalef(2.0f, 2.0f, 2.0f);
	renderSideTable();
	glPopMatrix();

	glPushMatrix();
	drawMonitor();
	glPopMatrix();

	glPushMatrix();

	LONG msLeft = (LONG)(msgVibeUntil - GetTickCount());
	if (msLeft > 0)
	{
		GLfloat t = (GLfloat)GetTickCount();
		glTranslatef(0.0025f * sinf(t * 0.05f), 0.0f, 0.0025f * sinf(t * 0.07f));
	}
	drawPhone();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.0f, 0.0f, 3.5f);
	drawChair();
	glPopMatrix();

	// renderCharacter();

	// Until this command excution all are the just insruction set or just command to excuate
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData()); // Acutall draw the command which is read by IMGUI:Render

	// do double buffering
	SwapBuffers(SR_ghdc);
}

void renderCharacter()
{
	glBegin(GL_QUADS);

	glColor3f(1.0f, 0.0f, 0.0f);
	glVertex3f(1.0f, 1.0f, 1.0f);	// top-right of front
	glVertex3f(-1.0f, 1.0f, 1.0f);	// top-left of front
	glVertex3f(-1.0f, -1.0f, 1.0f); // bottom-left of front
	glVertex3f(1.0f, -1.0f, 1.0f);	// bottom-right of front

	// right
	glColor3f(0.0f, 1.0f, 0.0f);
	glVertex3f(1.0f, 1.0f, -1.0f);	// top-right of right
	glVertex3f(1.0f, 1.0f, 1.0f);	// top-left of right
	glVertex3f(1.0f, -1.0f, 1.0f);	// bottom-left of right
	glVertex3f(1.0f, -1.0f, -1.0f); // bottom-right of right

	// back
	glColor3f(0.0f, 0.0f, 1.0f);
	glVertex3f(1.0f, 1.0f, -1.0f);	 // top-right of back
	glVertex3f(-1.0f, 1.0f, -1.0f);	 // top-left of back
	glVertex3f(-1.0f, -1.0f, -1.0f); // bottom-left of back
	glVertex3f(1.0f, -1.0f, -1.0f);	 // bottom-right of back

	// left
	glColor3f(0.0f, 1.0f, 1.0f);
	glVertex3f(-1.0f, 1.0f, 1.0f);	 // top-right of left
	glVertex3f(-1.0f, 1.0f, -1.0f);	 // top-left of left
	glVertex3f(-1.0f, -1.0f, -1.0f); // bottom-left of left
	glVertex3f(-1.0f, -1.0f, 1.0f);	 // bottom-right of left

	// top
	glColor3f(1.0f, 0.0f, 1.0f);
	glVertex3f(1.0f, 1.0f, -1.0f);	// top-right of top
	glVertex3f(-1.0f, 1.0f, -1.0f); // top-left of top
	glVertex3f(-1.0f, 1.0f, 1.0f);	// bottom-left of top
	glVertex3f(1.0f, 1.0f, 1.0f);	// bottom-right of top

	// bottom
	glColor3f(1.0f, 1.0f, 0.0f);
	glVertex3f(1.0f, -1.0f, 1.0f);	 // top-right of bottom
	glVertex3f(-1.0f, -1.0f, 1.0f);	 // top-left of bottom
	glVertex3f(-1.0f, -1.0f, -1.0f); // bottom-left of bottom
	glVertex3f(1.0f, -1.0f, -1.0f);	 // bottom-right of bottom

	glEnd();
}

void renderBed()
{
	//   Bed
	glBegin(GL_QUADS);

	// front
	glColor3f(1.0f, 0.0f, 0.0f);
	glVertex3f(2.5f, 1.0f, 1.0f);	// top-right of front
	glVertex3f(-2.5f, 1.0f, 1.0f);	// top-left of front
	glVertex3f(-2.5f, -0.2f, 1.0f); // bottom-left of front
	glVertex3f(2.5f, -0.2f, 1.0f);	// bottom-right of front

	// Leg1
	glVertex3f(-2.5f, -0.2f, 1.0f); // bottom-left of front
	glVertex3f(-2.0f, -0.2f, 1.0f);
	glVertex3f(-2.0f, -1.0f, 1.0f);
	glVertex3f(-2.5f, -1.0f, 1.0f);

	// leg2
	glVertex3f(2.5f, -0.2f, 1.0f); // bottom-right of front
	glVertex3f(2.0f, -0.2f, 1.0f);
	glVertex3f(2.0f, -1.0f, 1.0f);
	glVertex3f(2.5f, -1.0f, 1.0f);

	// right
	glColor3f(0.0f, 1.0f, 0.0f);
	glVertex3f(2.5f, 1.0f, -1.0f);	// top-right of right
	glVertex3f(2.5f, 1.0f, 1.0f);	// top-left of right
	glVertex3f(2.5f, -0.2f, 1.0f);	// bottom-left of right
	glVertex3f(2.5f, -0.2f, -1.0f); // bottom-right of right

	// back
	glColor3f(0.0f, 0.0f, 1.0f);
	glVertex3f(2.5f, 1.0f, -1.0f);	 // top-right of back
	glVertex3f(-2.5f, 1.0f, -1.0f);	 // top-left of back
	glVertex3f(-2.5f, -0.2f, -1.0f); // bottom-left of back
	glVertex3f(2.5f, -0.2f, -1.0f);	 // bottom-right of back

	// left
	glColor3f(0.0f, 1.0f, 1.0f);
	glVertex3f(-2.5f, 1.0f, 1.0f);	 // top-right of left
	glVertex3f(-2.5f, 1.0f, -1.0f);	 // top-left of left
	glVertex3f(-2.5f, -0.2f, -1.0f); // bottom-left of left
	glVertex3f(-2.5f, -0.2f, 1.0f);	 // bottom-right of left

	// top
	glColor3f(1.0f, 0.0f, 1.0f);
	glVertex3f(2.5f, 1.0f, -1.0f);	// top-right of top
	glVertex3f(-2.5f, 1.0f, -1.0f); // top-left of top
	glVertex3f(-2.5f, 1.0f, 1.0f);	// bottom-left of top
	glVertex3f(2.5f, 1.0f, 1.0f);	// bottom-right of top

	// bottom
	glColor3f(1.0f, 1.0f, 0.0f);
	glVertex3f(2.5f, -0.2f, 1.0f);	 // top-right of bottom
	glVertex3f(-2.5f, -0.2f, 1.0f);	 // top-left of bottom
	glVertex3f(-2.5f, -0.2f, -1.0f); // bottom-left of bottom
	glVertex3f(2.5f, -0.2f, -1.0f);	 // bottom-right of bottom

	glEnd();
}

void renderSideTable()
{
	// Side Table
	glBegin(GL_QUADS);

	// front
	glColor3f(0.80f, 0.62f, 0.42f);
	glVertex3f(2.0f, 1.0f, 1.0f);  // top-right of front
	glVertex3f(-1.0f, 1.0f, 1.0f); // top-left of front
	glVertex3f(-1.0f, 0.7f, 1.0f); // bottom-left of front
	glVertex3f(2.0f, 0.7f, 1.0f);  // bottom-right of front

	// Leg1
	glVertex3f(-1.0f, 0.7f, 1.0f); // bottom-left of front
	glVertex3f(-0.8f, 0.7f, 1.0f);
	glVertex3f(-0.8f, -1.0f, 1.0f);
	glVertex3f(-1.0f, -1.0f, 1.0f);

	// // Leg3
	// glVertex3f(-1.0f, 0.7f, -1.0f); // bottom-left of front
	// glVertex3f(-0.8f, 0.7f, -1.0f);
	// glVertex3f(-0.8f, -1.0f, -1.0f);
	// glVertex3f(-1.0f, -1.0f, -1.0f);

	// -- Drawer part starts --
	// Leg2
	glColor3f(0.88f, 0.72f, 0.50f);
	glVertex3f(2.0f, 0.7f, 1.0f); // bottom-right of front
	glVertex3f(0.8f, 0.7f, 1.0f);
	glVertex3f(0.8f, -1.0f, 1.0f);
	glVertex3f(2.0f, -1.0f, 1.0f);

	// actual drawer border
	// glColor3f(0.0f, 0.0f, 0.0f);
	// glVertex3f(2.0f, 0.7f, 1.0f); // bottom-right of front
	// glVertex3f(0.8f, 0.7f, 1.0f);
	// glVertex3f(0.8f, 0.2f, 1.0f);
	// glVertex3f(2.0f, 0.2f, 1.0f);

	// Leg4
	// glVertex3f(2.0f, 0.7f, -1.0f); // bottom-right of front
	// glVertex3f(0.8f, 0.7f, -1.0f);
	// glVertex3f(0.8f, -1.0f, -1.0f);
	// glVertex3f(2.0f, -1.0f, -1.0f);

	// left side of drawer
	glColor3f(0.66f, 0.50f, 0.34f);
	glVertex3f(0.8f, 1.0f, -1.0f);	// top-right of right
	glVertex3f(0.8f, 1.0f, 1.0f);	// top-left of right
	glVertex3f(0.8f, -1.0f, 1.0f);	// bottom-left of right
	glVertex3f(0.8f, -1.0f, -1.0f); // bottom-right of right

	// -- Drawer part ends --

	// right
	glColor3f(0.70f, 0.54f, 0.36f);
	glVertex3f(2.0f, 1.0f, -1.0f);	// top-right of right
	glVertex3f(2.0f, 1.0f, 1.0f);	// top-left of right
	glVertex3f(2.0f, -1.0f, 1.0f);	// bottom-left of right
	glVertex3f(2.0f, -1.0f, -1.0f); // bottom-right of right

	// back
	glColor3f(0.58f, 0.44f, 0.30f);
	glVertex3f(2.0f, 1.0f, -1.0f);	 // top-right of back
	glVertex3f(-1.0f, 1.0f, -1.0f);	 // top-left of back
	glVertex3f(-1.0f, -1.0f, -1.0f); // bottom-left of back
	glVertex3f(2.0f, -1.0f, -1.0f);	 // bottom-right of back

	// left
	glColor3f(0.72f, 0.56f, 0.38f);
	glVertex3f(-1.0f, 1.0f, 1.0f);	 // top-right of left
	glVertex3f(-1.0f, 1.0f, -1.0f);	 // top-left of left
	glVertex3f(-1.0f, -1.0f, -1.0f); // bottom-left of left
	glVertex3f(-1.0f, -1.0f, 1.0f);	 // bottom-right of left

	// left inner
	glColor3f(0.66f, 0.50f, 0.34f);
	glVertex3f(-0.8f, 1.0f, 1.0f);	 // top-right of left
	glVertex3f(-0.8f, 1.0f, -1.0f);	 // top-left of left
	glVertex3f(-0.8f, -1.0f, -1.0f); // bottom-left of left
	glVertex3f(-0.8f, -1.0f, 1.0f);	 // bottom-right of left

	// top
	glColor3f(0.93f, 0.80f, 0.60f);
	glVertex3f(2.0f, 1.0f, -1.0f);	// top-right of top
	glVertex3f(-1.0f, 1.0f, -1.0f); // top-left of top
	glVertex3f(-1.0f, 1.0f, 1.0f);	// bottom-left of top
	glVertex3f(2.0f, 1.0f, 1.0f);	// bottom-right of top

	// // bottom
	// glColor3f(1.0f, 1.0f, 0.0f);
	// glVertex3f(1.0f, -0.02f, 1.0f);	  // top-right of bottom
	// glVertex3f(-1.0f, -0.02f, 1.0f);  // top-left of bottom
	// glVertex3f(-1.0f, -0.02f, -1.0f); // bottom-left of bottom
	// glVertex3f(1.0f, -0.02f, -1.0f);  // bottom-right of bottom

	glEnd();

	glLineWidth(1.2f);
	glBegin(GL_LINES);

	// actual drawer border
	glColor3f(0.10f, 0.07f, 0.05f);
	glVertex3f(2.0f, 0.7f, 1.001f); // bottom-right of front
	glVertex3f(0.8f, 0.7f, 1.001f);
	glVertex3f(0.8f, 0.35f, 1.001f);
	glVertex3f(2.0f, 0.35f, 1.001f);

	// glVertex3f(1.2f, 0.45f, 1.0f);
	// glVertex3f(1.6f, 0.45f, 1.0f);

	glEnd();
	glLineWidth(1.0f);

	// drawer handles
	glColor3f(0.15f, 0.15f, 0.17f);
	glBegin(GL_QUADS);

	// drawer top handle
	glVertex3f(1.6f, 0.6f, 1.001f); // bottom-right of front
	glVertex3f(1.2f, 0.6f, 1.001f);
	glVertex3f(1.2f, 0.5f, 1.001f);
	glVertex3f(1.6f, 0.5f, 1.001f);

	// drawer bottom handle
	glVertex3f(1.0f, 0.25f, 1.001f); // bottom-right of front
	glVertex3f(0.9f, 0.25f, 1.001f);
	glVertex3f(0.9f, 0.0f, 1.001f);
	glVertex3f(1.0f, 0.0f, 1.001f);

	glEnd();
}

void drawBox(GLfloat x1, GLfloat y1, GLfloat z1, GLfloat x2, GLfloat y2, GLfloat z2, GLfloat r, GLfloat g, GLfloat b)
{
	glBegin(GL_QUADS);

	// front (+Z)
	glColor3f(r, g, b);
	glVertex3f(x1, y1, z2);
	glVertex3f(x2, y1, z2);
	glVertex3f(x2, y2, z2);
	glVertex3f(x1, y2, z2);

	// back (-Z)
	glColor3f(r * 0.9f, g * 0.9f, b * 0.9f);
	glVertex3f(x2, y1, z1);
	glVertex3f(x1, y1, z1);
	glVertex3f(x1, y2, z1);
	glVertex3f(x2, y2, z1);

	// left (-X)
	glColor3f(r * 0.8f, g * 0.8f, b * 0.8f);
	glVertex3f(x1, y1, z1);
	glVertex3f(x1, y1, z2);
	glVertex3f(x1, y2, z2);
	glVertex3f(x1, y2, z1);

	// right (+X)
	glColor3f(r * 0.7f, g * 0.7f, b * 0.7f);
	glVertex3f(x2, y1, z2);
	glVertex3f(x2, y1, z1);
	glVertex3f(x2, y2, z1);
	glVertex3f(x2, y2, z2);

	// top (+Y)
	glColor3f(r * 0.95f, g * 0.95f, b * 0.95f);
	glVertex3f(x1, y2, z2);
	glVertex3f(x2, y2, z2);
	glVertex3f(x2, y2, z1);
	glVertex3f(x1, y2, z1);

	// bottom (-Y)
	glColor3f(r * 0.6f, g * 0.6f, b * 0.6f);
	glVertex3f(x1, y1, z1);
	glVertex3f(x2, y1, z1);
	glVertex3f(x2, y1, z2);
	glVertex3f(x1, y1, z2);

	glEnd();
}

void renderBackdrop()
{
	GLboolean depthWasOn = glIsEnabled(GL_DEPTH_TEST);
	GLboolean lightingWasOn = glIsEnabled(GL_LIGHTING);
	GLboolean cullWasOn = glIsEnabled(GL_CULL_FACE);

	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);
	glDisable(GL_CULL_FACE);

	// switch to a 2D projection that covers the whole screen
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	glOrtho(0.0, 1.0, 0.0, 1.0, -1.0, 1.0);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	//	sky color: three-stop lerp night -> dawn -> morning
	GLfloat t = SR_fDayLight;
	GLfloat r, g, b;

	if (t <= 0.5f)
	{
		GLfloat k = t * 2.0f;
		r = 0.01f + (0.55f - 0.01f) * k;
		g = 0.01f + (0.45f - 0.01f) * k;
		b = 0.04f + (0.50f - 0.04f) * k;
	}
	else
	{
		// dawn -> morning blue (0.55, 0.72, 0.92)
		GLfloat k = (t - 0.5f) * 2.0f;
		r = 0.55f + (0.55f - 0.55f) * k;
		g = 0.45f + (0.72f - 0.45f) * k;
		b = 0.50f + (0.92f - 0.50f) * k;
	}

	// warm horizon: strongest at mid-dawn (k = 0), gone at night & noon
	GLfloat dawnGlow = 1.0f - fabsf(2.0f * t - 1.0f);
	GLfloat br = r + (1.00f - r) * 0.60f * dawnGlow; // bottom vertex color
	GLfloat bg = g + (0.70f - g) * 0.60f * dawnGlow; // (orange sunrise glow)
	GLfloat bb = b + (0.45f - b) * 0.60f * dawnGlow;

	glBegin(GL_QUADS);
	glColor3f(r, g, b); // top-left - plain sky
	glVertex2f(0.0f, 1.0f);
	glColor3f(r, g, b); // top-right - plain sky
	glVertex2f(1.0f, 1.0f);
	glColor3f(br, bg, bb); // bottom-right - warm horizon
	glVertex2f(1.0f, 0.0f);
	glColor3f(br, bg, bb); // bottom-left - warm horizon
	glVertex2f(0.0f, 0.0f);
	glEnd();

	// restore matrices
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	// restore state
	if (depthWasOn)
		glEnable(GL_DEPTH_TEST);
	if (lightingWasOn)
		glEnable(GL_LIGHTING);
	if (cullWasOn)
		glEnable(GL_CULL_FACE);
}

void renderFloorAndWalls()
{
	// left of window
	drawBox(-17.0f, -1.0f, -1.0f, -2.0f, 17.0f, -0.5f, 0.5f, 0.5f, 0.5f);

	// right of window
	drawBox(4.0f, -1.0f, -1.0f, 17.0f, 17.0f, -0.5f, 0.5f, 0.5f, 0.5f);

	// below window
	drawBox(-2.0f, -1.0f, -1.0f, 4.0f, 4.0f, -0.5f, 0.5f, 0.5f, 0.5f);

	// above window
	drawBox(-2.0f, 8.0f, -1.0f, 4.0f, 17.0f, -0.5f, 0.5f, 0.5f, 0.5f);

	//  SIDE WALLS
	drawBox(16.5f, -1.0f, -17.5f, 17.0f, 17.0f, 17.5f, 0.3f, 0.7f, 0.1f);
	drawBox(-17.0f, -1.0f, -17.5f, -16.5f, 17.0f, 17.5f, 0.3f, 0.7f, 0.1f);

	//  BASEBOARD
	drawBox(-17.0f, -1.0f, -0.5f, 17.0f, -0.6f, -0.4f, 0.9f, 0.9f, 0.9f);

	//  WINDOW SILL
	drawBox(-2.3f, 4.0f, -1.0f, 4.3f, 4.15f, -0.3f, 0.85f, 0.85f, 0.85f);

	//  WINDOW FRAME
	GLfloat fr = 0.92f, fg = 0.93f, fb = 0.94f; // modern white aluminium
	GLfloat zBack = -0.85f, zFront = -0.65f;

	// outer frame: left / right / bottom / top bar
	drawBox(-2.0f, 4.15f, zBack, -1.8f, 8.0f, zFront, fr, fg, fb);
	drawBox(3.8f, 4.15f, zBack, 4.0f, 8.0f, zFront, fr, fg, fb);
	drawBox(-2.0f, 4.15f, zBack, 4.0f, 4.35f, zFront, fr, fg, fb);
	drawBox(-2.0f, 7.8f, zBack, 4.0f, 8.0f, zFront, fr, fg, fb);

	// rails
	drawBox(0.85f, 4.35f, -0.85f, 1.0f, 7.8f, -0.78f, fr, fg, fb); // back rail
	drawBox(1.0f, 4.35f, -0.72f, 1.15f, 7.8f, -0.65f, fr, fg, fb); // front rail

	// handle
	drawBox(1.15f, 5.6f, -0.66f, 1.23f, 6.2f, -0.56f, 0.25f, 0.25f, 0.28f);

	// FLOOR
	glBegin(GL_QUADS);
	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(17.0f, -1.0f, -17.0f);
	glVertex3f(-17.0f, -1.0f, -17.0f);
	glVertex3f(-17.0f, -1.0f, 17.0f);
	glVertex3f(17.0f, -1.0f, 17.0f);
	glEnd();

	//  WINDOW GLASS
	glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(GL_FALSE);

	glBegin(GL_QUADS);

	// BACK PANE
	glColor4f(0.55f, 0.70f, 0.80f, 0.30f);
	glVertex3f(-1.8f, 4.35f, -0.82f);
	glVertex3f(1.0f, 4.35f, -0.82f);
	glVertex3f(1.0f, 7.8f, -0.82f);
	glVertex3f(-1.8f, 7.8f, -0.82f);

	// FRONT PANE
	glColor4f(0.55f, 0.70f, 0.80f, 0.35f);
	glVertex3f(0.85f, 4.35f, -0.70f);
	glVertex3f(3.8f, 4.35f, -0.70f);
	glVertex3f(3.8f, 7.8f, -0.70f);
	glVertex3f(0.85f, 7.8f, -0.70f);

	glEnd();

	glDepthMask(GL_TRUE);
	glDisable(GL_BLEND);

	glPopAttrib();
}

void renderHouseDecor()
{
	glBindTexture(GL_TEXTURE_2D, 0);

	// RUG
	glBegin(GL_QUADS);
	glColor3f(0.45f, 0.30f, 0.25f); // warm brown rug under the table area
	glVertex3f(-6.0f, -0.99f, -2.0f);
	glVertex3f(8.0f, -0.99f, -2.0f);
	glVertex3f(8.0f, -0.99f, 6.0f);
	glVertex3f(-6.0f, -0.99f, 6.0f);
	glEnd();

	//  CURTAIN ROD + CURTAINS beside the window
	drawBox(-3.0f, 8.25f, -0.45f, 5.0f, 8.40f, -0.35f, 0.35f, 0.35f, 0.38f);
	drawBox(-3.1f, -1.0f, -0.55f, -2.1f, 8.30f, -0.15f, 0.55f, 0.22f, 0.22f);
	drawBox(4.1f, -1.0f, -0.55f, 5.1f, 8.30f, -0.15f, 0.55f, 0.22f, 0.22f);

	//	PICTURE FRAMES on the wall
	drawBox(5.4f, 5.5f, -0.45f, 8.4f, 8.3f, -0.35f, 0.35f, 0.15f, 0.15f);
	drawBox(5.7f, 5.8f, -0.34f, 8.1f, 8.0f, -0.30f, 9.05f, 0.70f, 0.45f);
	// left side picture -- Move this frame to left
	drawBox(-6.5f, 5.5f, -0.45f, -3.5f, 8.3f, -0.35f, 2.55f, 0.15f, 0.15f);
	drawBox(-6.2f, 5.8f, -0.34f, -3.8f, 8.0f, -0.30f, 2.85f, 0.72f, 0.85f);

	//	BOOKSHELF against the back wall
	drawBox(9.0f, -1.0f, -0.5f, 9.3f, 5.0f, 1.5f, 0.30f, 0.20f, 0.13f);	  // left side
	drawBox(12.7f, -1.0f, -0.5f, 13.0f, 5.0f, 1.5f, 0.30f, 0.20f, 0.13f); // right side
	drawBox(9.0f, -1.0f, -0.5f, 13.0f, -0.8f, 1.5f, 0.30f, 0.20f, 0.13f); // bottom
	drawBox(9.0f, 4.8f, -0.5f, 13.0f, 5.0f, 1.5f, 0.30f, 0.20f, 0.13f);	  // top
	drawBox(9.3f, 1.9f, -0.4f, 12.7f, 2.1f, 1.4f, 0.35f, 0.24f, 0.16f);	  // middle shelf

	// books
	drawBox(9.5f, 2.1f, 0.2f, 9.9f, 3.6f, 1.0f, 0.75f, 0.20f, 0.20f);	 // red book
	drawBox(10.0f, 2.1f, 0.2f, 10.3f, 3.4f, 1.0f, 0.20f, 0.45f, 0.75f);	 // blue book
	drawBox(10.4f, 2.1f, 0.2f, 10.9f, 3.7f, 1.0f, 0.25f, 0.60f, 0.30f);	 // green book
	drawBox(9.6f, -0.8f, 0.2f, 10.1f, 0.8f, 1.0f, 0.80f, 0.65f, 0.20f);	 // yellow book
	drawBox(10.2f, -0.8f, 0.2f, 10.5f, 0.6f, 1.0f, 0.55f, 0.30f, 0.65f); // purple book

	// FLOOR LAMP on the left of the table
	//  base + thin pole + a light warm shade on top
	drawBox(-5.4f, -1.0f, 1.7f, -4.6f, -0.9f, 2.5f, 0.20f, 0.20f, 0.22f);  // base
	drawBox(-5.05f, -0.9f, 1.9f, -4.95f, 3.5f, 2.1f, 0.25f, 0.25f, 0.28f); // pole
	drawBox(-5.6f, 3.5f, 1.3f, -4.4f, 4.5f, 2.7f, 0.95f, 0.88f, 0.70f);	   // lamp shade
}

void drawMonitor()
{
	glBindTexture(GL_TEXTURE_2D, desktopTexture);

	glBegin(GL_QUADS);

	// For vscode texture
	// front
	glColor3f(1.0f, 1.0f, 1.0f);

	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(1.46f, 4.35f, 0.505f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-1.46f, 4.35f, 0.505f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-1.46f, 2.45f, 0.505f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(1.46f, 2.45f, 0.505f);

	glEnd();

	glBindTexture(GL_TEXTURE_2D, 0);

	glBegin(GL_QUADS);

	// back
	glColor3f(0.290f, 0.313f, 0.332f);
	glVertex3f(1.51f, 4.4f, 0.5f);
	glVertex3f(-1.51f, 4.4f, 0.5f);

	glColor3f(0.200f, 0.220f, 0.240f);
	glVertex3f(-1.51f, 2.4f, 0.5f);
	glVertex3f(1.51f, 2.4f, 0.5f);

	// stand verticle support
	glColor3f(0.189f, 0.203f, 0.219f);
	glVertex3f(0.2f, 2.4f, 0.5f);  // top-right of back
	glVertex3f(-0.2f, 2.4f, 0.5f); // top-left of back

	glColor3f(0.188f, 0.203f, 0.219f);
	glVertex3f(-0.2f, 2.0f, 0.5f); // bottom-left of back
	glVertex3f(0.2f, 2.0f, 0.5f);

	// stand base
	glColor3f(0.290f, 0.313f, 0.332f);
	glVertex3f(-1.0f, 2.001f, 0.1f);
	glVertex3f(1.0f, 2.001f, 0.1f);

	glColor3f(0.188f, 0.203f, 0.219f);
	glVertex3f(1.0f, 2.001f, 0.7f);
	glVertex3f(-1.0f, 2.001f, 0.7f);

	glEnd();

	glBindTexture(GL_TEXTURE_2D, keyboardTexture);

	glBegin(GL_QUADS);

	glColor3f(1.0f, 1.0f, 1.0f);

	// for keyboard texture
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-1.125f, 2.005f, 0.8f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(1.125f, 2.005f, 0.8f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(1.125f, 2.005f, 1.8f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-1.125f, 2.005f, 1.8f);

	glEnd();

	glBindTexture(GL_TEXTURE_2D, 0);

	// mouse

	glBindTexture(GL_TEXTURE_2D, mouseTexture);

	glBegin(GL_QUADS);

	glColor3f(1.0f, 1.0f, 1.0f);

	// for mouse texture
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(1.5f, 2.005f, 0.8f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(2.0f, 2.005f, 0.8f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(2.0f, 2.005f, 1.8f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(1.5f, 2.005f, 1.8f);

	glEnd();

	glBindTexture(GL_TEXTURE_2D, 0);
}

void drawPhone()
{
	void drawRoundedRect(GLfloat w, GLfloat h, GLfloat r, int segs);
	void drawRoundedPrism(GLfloat w, GLfloat h, GLfloat r, GLfloat depth, int segs);

	const GLfloat thickness = 0.07f;

	glBindTexture(GL_TEXTURE_2D, 0);

	glPushMatrix();
	glTranslatef(2.90f, 2.0f, 1.15f);
	glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);

	// metal frame (side walls)
	glColor3f(0.35f, 0.35f, 0.37f);
	drawRoundedPrism(0.66f, 1.36f, 0.11f, thickness, 10);

	// black glass front face
	glColor3f(0.05f, 0.05f, 0.05f);
	glTranslatef(0.0f, 0.0f, thickness);
	drawRoundedRect(0.66f, 1.36f, 0.11f, 10);

	// screen texture
	glBindTexture(GL_TEXTURE_2D, phoneTexture);
	if (isMessageReceived)
	{
		glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
	}
	else
	{
		glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
	}

	glTranslatef(0.0f, 0.0f, 0.004f);
	drawRoundedRect(0.60f, 1.30f, 0.08f, 10);

	glPopMatrix();

	glBindTexture(GL_TEXTURE_2D, 0);
}

void drawRoundedRect(GLfloat w, GLfloat h, GLfloat r, int segs)
{
	const float PI = 3.14159265f;
	GLfloat hw = w / 2.0f, hh = h / 2.0f;

	// centres of the four corner arcs: top-right, top-left, bottom-left, bottom-right
	GLfloat cx[4] = {hw - r, -(hw - r), -(hw - r), hw - r};
	GLfloat cy[4] = {hh - r, hh - r, -(hh - r), -(hh - r)};

	glBegin(GL_TRIANGLE_FAN);

	glTexCoord2f(0.5f, 0.5f);
	glVertex3f(0.0f, 0.0f, 0.0f);

	for (int c = 0; c < 4; c++)
	{
		for (int i = 0; i <= segs; i++)
		{
			float a = (c * 90.0f + 90.0f * i / segs) * PI / 180.0f;
			GLfloat x = cx[c] + r * cosf(a);
			GLfloat y = cy[c] + r * sinf(a);

			glTexCoord2f((x + hw) / w, (hh - y) / h);
			glVertex3f(x, y, 0.0f);
		}
	}

	// close the fan by repeating the first perimeter point
	glTexCoord2f(1.0f, (hh - (hh - r)) / h);
	glVertex3f(hw, hh - r, 0.0f);

	glEnd();
}

void drawRoundedPrism(GLfloat w, GLfloat h, GLfloat r, GLfloat depth, int segs)
{
	const float PI = 3.14159265f;
	GLfloat hw = w / 2.0f, hh = h / 2.0f;

	GLfloat cx[4] = {hw - r, -(hw - r), -(hw - r), hw - r};
	GLfloat cy[4] = {hh - r, hh - r, -(hh - r), -(hh - r)};

	glBegin(GL_QUAD_STRIP);

	for (int c = 0; c < 4; c++)
	{
		for (int i = 0; i <= segs; i++)
		{
			float a = (c * 90.0f + 90.0f * i / segs) * PI / 180.0f;
			GLfloat x = cx[c] + r * cosf(a);
			GLfloat y = cy[c] + r * sinf(a);

			glVertex3f(x, y, depth);
			glVertex3f(x, y, 0.0f);
		}
	}

	// close the loop at the first perimeter point
	glVertex3f(hw, hh - r, depth);
	glVertex3f(hw, hh - r, 0.0f);

	glEnd();
}

void drawChair()
{
	void renderChairLegs();

	glColor3f(0.42f, 0.28f, 0.16f);

	glBegin(GL_QUADS);
	// front
	glVertex3f(1.0f, 1.0f, 1.0f);  // top-right of front
	glVertex3f(-1.0f, 1.0f, 1.0f); // top-left of front
	glVertex3f(-1.0f, 0.8f, 1.0f); // bottom-left of front
	glVertex3f(1.0f, 0.8f, 1.0f);  // bottom-right of front

	// right
	glVertex3f(1.0f, 1.0f, -1.0f); // top-right of right
	glVertex3f(1.0f, 1.0f, 1.0f);  // top-left of right
	glVertex3f(1.0f, 0.8f, 1.0f);  // bottom-left of right
	glVertex3f(1.0f, 0.8f, -1.0f); // bottom-right of right

	// back
	glVertex3f(1.0f, 1.0f, -1.0f);	// top-right of back
	glVertex3f(-1.0f, 1.0f, -1.0f); // top-left of back
	glVertex3f(-1.0f, 0.8f, -1.0f); // bottom-left of back
	glVertex3f(1.0f, 0.8f, -1.0f);	// bottom-right of back

	// left
	glVertex3f(-1.0f, 1.0f, 1.0f);	// top-right of left
	glVertex3f(-1.0f, 1.0f, -1.0f); // top-left of left
	glVertex3f(-1.0f, 0.8f, -1.0f); // bottom-left of left
	glVertex3f(-1.0f, 0.8f, 1.0f);	// bottom-right of left

	// top
	glVertex3f(1.0f, 1.0f, -1.0f);	// top-right of top
	glVertex3f(-1.0f, 1.0f, -1.0f); // top-left of top
	glVertex3f(-1.0f, 1.0f, 1.0f);	// bottom-left of top
	glVertex3f(1.0f, 1.0f, 1.0f);	// bottom-right of top

	// bottom
	glVertex3f(1.0f, 0.8f, 1.0f);	// top-right of bottom
	glVertex3f(-1.0f, 0.8f, 1.0f);	// top-left of bottom
	glVertex3f(-1.0f, 0.8f, -1.0f); // bottom-left of bottom
	glVertex3f(1.0f, 0.8f, -1.0f);	// bottom-right of bottom

	glEnd();

	// front left side legs starts from here
	// glColor3f(0.26f, 0.33f, 0.40f);
	glPushMatrix();
	renderChairLegs();
	glPopMatrix();

	// front right side leg
	glTranslatef(1.8f, 0.0f, 0.0f);
	glPushMatrix();
	renderChairLegs();
	glPopMatrix();

	// back right leg
	glTranslatef(0.0f, 0.0f, -1.8f);
	glPushMatrix();
	renderChairLegs();
	glPopMatrix();

	// back left leg
	glTranslatef(-1.8f, 0.0f, 0.0f);
	glPushMatrix();
	renderChairLegs();
	glPopMatrix();

	// CHAIR BACK PART
	glPushMatrix();
	glRotatef(10.0f, 1.0f, 0.0f, 0.0f);

	// left side
	glTranslatef(0.0f, 2.45f, 1.6f);
	glPushMatrix();
	renderChairLegs();
	glPopMatrix();

	glTranslatef(0.6f, 0.0f, 0.0f);
	glPushMatrix();
	renderChairLegs();
	glPopMatrix();

	glTranslatef(0.6f, 0.0f, 0.0f);
	glPushMatrix();
	renderChairLegs();
	glPopMatrix();

	// right side
	glTranslatef(0.6f, 0.0f, 0.0f);
	glPushMatrix();
	renderChairLegs();
	glPopMatrix();

	glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
	glTranslatef(0.0f, 2.0f, 0.0f);

	glTranslatef(1.6f, 0.0f, 0.0f);
	glPushMatrix();
	renderChairLegs();
	glPopMatrix();

	glPopMatrix();
}

void renderChairLegs()
{
	glBegin(GL_QUADS);

	// left part
	glVertex3f(-1.0f, 0.8f, 1.0f);	// top-right of left
	glVertex3f(-1.0f, 0.8f, 0.8f);	// top-left of left
	glVertex3f(-1.0f, -1.0f, 0.8f); // bottom-left of left
	glVertex3f(-1.0f, -1.0f, 1.0f); // bottom-right of left

	// right part
	glVertex3f(-0.8f, 0.8f, 1.0f);	// top-right of left
	glVertex3f(-0.8f, 0.8f, 0.8f);	// top-left of left
	glVertex3f(-0.8f, -1.0f, 0.8f); // bottom-left of left
	glVertex3f(-0.8f, -1.0f, 1.0f); // bottom-right of left

	// front part
	glVertex3f(-0.8f, 0.8f, 1.0f);	// top-right of front
	glVertex3f(-1.0f, 0.8f, 1.0f);	// top-left of front
	glVertex3f(-1.0f, -1.0f, 1.0f); // bottom-left of front
	glVertex3f(-0.8f, -1.0f, 1.0f); // bottom-right of front

	// back part
	glVertex3f(-0.8f, 0.8f, 0.8f);	// top-right of back
	glVertex3f(-1.0f, 0.8f, 0.8f);	// top-left of back
	glVertex3f(-1.0f, -1.0f, 0.8f); // bottom-left of back
	glVertex3f(-0.8f, -1.0f, 0.8f); // bottom-right of back

	glEnd();
}

void update(void)
{
	// sky time-of-day fade: 10 s after sunrise started ease night -> morning
	if (SR_dwSunriseStart != 0)
	{
		GLfloat t = (GLfloat)(GetTickCount() - SR_dwSunriseStart) / 10000.0f;
		if (t > 1.0f)
			t = 1.0f;
		SR_fDayLight = t * t * (3.0f - 2.0f * t); // smoothstep
	}

	if (isMessageReceived && (LONG)(msgLightUntil - GetTickCount()) <= 0)
		isMessageReceived = FALSE;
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
