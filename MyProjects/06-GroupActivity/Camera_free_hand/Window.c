// header files
#include "Window.h"
#include "Common.h"
#include "Utility\Camera.h"

// global variable declarations
GLfloat angleCube = 0.0f; // rotation angle of the cube in degrees

// mouse control: TRUE = normal cursor, FALSE = mouse steers the camera
BOOL SR_bMouseControl = TRUE;

Camera SR_cam; // free hand camera (Utility/Camera.h)

// Entery point function
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // function declarations
    int initialise(void); // to initialise things required for rendering
    void render(void);    // here starts rendering
    void update(void);    // continues rendering
    void uninitialise(void);

    // variable declarations
    WNDCLASSEX SR_wndclass;
    HWND SR_hwnd = NULL;
    MSG SR_msg;
    TCHAR SR_lpszAppName[] = TEXT("RTR7_SSR"); // TEXT -> MACRO
    BOOL SR_bDone = FALSE;                     // to use in gameloop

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

    // create spline data file (camera positions get recorded in it on SPACE)
    SR_gpSplineData = fopen("gpSplineData.txt", "w");
    if (SR_gpSplineData == NULL)
    {
        MessageBox(NULL, TEXT("Spline data file creation failed"), TEXT("Error"), MB_OK);
        exit(0);
    }
    else
    {
        fprintf(SR_gpSplineData, "SSR: Program successfully started.\n\n");
    }

    // WNDCLASSEX structure initialisation
    SR_wndclass.cbSize = sizeof(WNDCLASSEX);
    SR_wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC; // Class Style, CS_OWNDC - fixed non discardable/purgeable device context
    SR_wndclass.cbClsExtra = 0;
    SR_wndclass.cbWndExtra = 0;
    SR_wndclass.lpfnWndProc = WndProc; // long pointer function
    SR_wndclass.hInstance = hInstance;
    SR_wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);   // handle background
    SR_wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MY_ICON)); // IDI_APPLICATION MACRO - Identifier Icon application
    // MAKEINTRESOURCE - make my resource integer equivalent

    SR_wndclass.hCursor = LoadCursor(NULL, IDC_ARROW); // IDC_ARROW - Identifier cursor
    SR_wndclass.lpszClassName = SR_lpszAppName;
    SR_wndclass.lpszMenuName = NULL;
    SR_wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MY_ICON));

    // Register above WNDCLASS structure
    RegisterClassEx(&SR_wndclass); // return value is atom - immutable string goes into master table

    // Centering
    int SR_screenWidth = GetSystemMetrics(SM_CXSCREEN);  // x of screen - SM - SystemMetrics CX - count of x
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
                             WIN_WIDTH,                            // width
                             WIN_HEIGHT,                           // height
                             NULL,                                 // parent process
                             NULL,                                 // menu name
                             hInstance,                            // compulsory
                             NULL);                                // creation parameter long ptr void *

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
    SetFocus(SR_hwnd);            // set focus to our window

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

LRESULT CALLBACK WndProc(HWND SR_hwnd, UINT SR_iMsg, WPARAM wParam, LPARAM lParam)
{
    // local function declarations
    void resize(int, int); // width and height
    void toggleFullscreen(void);
    void uninitialise(void);
    void resetCamers(Camera * cam);
    void recordCamersPos(const Camera *cam);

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
    case WM_RBUTTONDOWN:
        // right click toggles the mouse camera (cursor hides, mouse looks around)
        SR_bMouseControl = !SR_bMouseControl;
        ShowCursor(SR_bMouseControl);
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
        case VK_SPACE:
            // record current camera position + angles into the spline file
            recordCamersPos(&SR_cam);
            break;

        // cases for camera movement
        case VK_UP:
            SR_cam.yMove = 1.0f;
            break;
        case VK_DOWN:
            SR_cam.yMove = -1.0f;
            break;
        case 'W':
        case 'w':
            SR_cam.zMove = 1.0f;
            break;
        case 'S':
        case 's':
            SR_cam.zMove = -1.0f;
            break;
        case 'A':
        case 'a':
            SR_cam.xMove = -1.0f;
            break;
        case 'D':
        case 'd':
            SR_cam.xMove = 1.0f;
            break;
        case 'R':
        case 'r':
            // put the camera back to its starting position
            resetCamers(&SR_cam);
            break;
        default:
            break;
        }
        break;
    case WM_KEYUP:
        switch (wParam)
        {
        case VK_UP:
        case VK_DOWN:
            SR_cam.yMove = 0.0f; // stop moving up/down the moment key is released
            break;
        case 'W':
        case 'w':
        case 'S':
        case 's':
            SR_cam.zMove = 0.0f; // stop moving forward/backward
            break;
        case 'A':
        case 'a':
        case 'D':
        case 'd':
            SR_cam.xMove = 0.0f; // stop moving sideways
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

        default:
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
                             HWND_TOP,                                     // set to top
                             SR_mi.rcMonitor.left,                         // RECT rc left point
                             SR_mi.rcMonitor.top,                          // top point
                             SR_mi.rcMonitor.right - SR_mi.rcMonitor.left, // width
                             SR_mi.rcMonitor.bottom - SR_mi.rcMonitor.top, // height
                             SWP_NOZORDER |                                // set window position no z order
                                 SWP_FRAMECHANGED                          // set window position WM_NCCALCSIZE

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
                     SWP_NOMOVE |            // Use window placement set by WindowPlacement
                         SWP_NOSIZE |        // Use window size set by WindowPlacement
                         SWP_NOOWNERZORDER | // dont change order even if tooltip or dialg box changes
                         SWP_NOZORDER |      // dont change order
                         SWP_FRAMECHANGED);

        ShowCursor(TRUE);
    }
}

int initialise(void)
{
    // function declarations
    void resize(int, int);
    void printGLInfo(void);
    void initCamera(Camera * cam, float posX, float posY, float posZ, float pitch, float yaw);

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

    // index of select pixel format is one based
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
    glShadeModel(GL_SMOOTH);               // shading smooth
    glClearDepth(1.0f);                    // reset all depth values to 1
    glEnable(GL_DEPTH_TEST);               // depth test
    glDepthFunc(GL_LEQUAL);                // less than equal
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, // remove all the artifacts like distortion
           GL_NICEST);                     // do it nicest

    // choose screen clearing color as blue
    // red green blue alpha
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // here we selected color to clear screen color

    // camera starts at origin looking along -Y pitch 0, yaw 180 (so it faces -Z)
    initCamera(&SR_cam, 0.0f, 0.0f, 0.0f, 0.0f, 180.0f);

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
    gluPerspective(45.0f,                            // angle
                   (GLfloat)width / (GLfloat)height, // ratio of width and height
                   0.1f,                             // near
                   100.0f);                          // far
                                                     // this internally calls frustum
}

void render(void)
{
    // code
    glClear(GL_COLOR_BUFFER_BIT | // here we clear screen for which blue color was previously selected
            GL_DEPTH_BUFFER_BIT); // clear depth buffer using previous value specified for depth buffer

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // place the eye at the free hand camera (position / look-at / up from SR_cam)
    gluLookAt(SR_cam.eye[0], SR_cam.eye[1], SR_cam.eye[2],                 // position
              SR_cam.target[0], SR_cam.target[1], SR_cam.target[2],        // eye
              SR_cam.upVector[0], SR_cam.upVector[1], SR_cam.upVector[2]); // up vector

    // move the cube in front of the camera and shrink it a bit from all sides
    glTranslatef(0.0f, 0.0f, -6.0f);
    glScalef(0.75f, 0.75f, 0.75f); // make the cube 0.25 smaller on every side

    // rotate the cube on all three axes
    glRotatef(angleCube, 1.0f, 0.0f, 0.0f);
    glRotatef(angleCube, 0.0f, 1.0f, 0.0f);
    glRotatef(angleCube, 0.0f, 0.0f, 1.0f);

    // cube
    glBegin(GL_QUADS);

    // front
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(1.0f, 1.0f, 1.0f);   // top-right of front
    glVertex3f(-1.0f, 1.0f, 1.0f);  // top-left of front
    glVertex3f(-1.0f, -1.0f, 1.0f); // bottom-left of front
    glVertex3f(1.0f, -1.0f, 1.0f);  // bottom-right of front

    // right
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(1.0f, 1.0f, -1.0f);  // top-right of right
    glVertex3f(1.0f, 1.0f, 1.0f);   // top-left of right
    glVertex3f(1.0f, -1.0f, 1.0f);  // bottom-left of right
    glVertex3f(1.0f, -1.0f, -1.0f); // bottom-right of right

    // back
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(1.0f, 1.0f, -1.0f);   // top-right of back
    glVertex3f(-1.0f, 1.0f, -1.0f);  // top-left of back
    glVertex3f(-1.0f, -1.0f, -1.0f); // bottom-left of back
    glVertex3f(1.0f, -1.0f, -1.0f);  // bottom-right of back

    // left
    glColor3f(0.0f, 1.0f, 1.0f);
    glVertex3f(-1.0f, 1.0f, 1.0f);   // top-right of left
    glVertex3f(-1.0f, 1.0f, -1.0f);  // top-left of left
    glVertex3f(-1.0f, -1.0f, -1.0f); // bottom-left of left
    glVertex3f(-1.0f, -1.0f, 1.0f);  // bottom-right of left

    // top
    glColor3f(1.0f, 0.0f, 1.0f);
    glVertex3f(1.0f, 1.0f, -1.0f);  // top-right of top
    glVertex3f(-1.0f, 1.0f, -1.0f); // top-left of top
    glVertex3f(-1.0f, 1.0f, 1.0f);  // bottom-left of top
    glVertex3f(1.0f, 1.0f, 1.0f);   // bottom-right of top

    // bottom
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex3f(1.0f, -1.0f, 1.0f);   // top-right of bottom
    glVertex3f(-1.0f, -1.0f, 1.0f);  // top-left of bottom
    glVertex3f(-1.0f, -1.0f, -1.0f); // bottom-left of bottom
    glVertex3f(1.0f, -1.0f, -1.0f);  // bottom-right of bottom

    glEnd();

    // do double buffering
    SwapBuffers(SR_ghdc);
}

void update(void)
{
    void updateMouseCamera(void);

    // code
    // keep rotating the cube a little every frame
    angleCube = angleCube + 0.1f;
    if (angleCube >= 360.0f)
    {
        angleCube = 0.0f; // put it back so the value never grows big
    }

    // move the camera from mouse and keyboard
    updateMouseCamera();
    updateCamers(&SR_cam);
}

void updateMouseCamera(void)
{
    static BOOL firstEnableFrame = TRUE;

    // only when mouse camera is ON (right click) and our window is active
    if (!SR_bMouseControl && SR_bActiveWindow)
    {
        POINT mousePos;
        POINT center;
        RECT rc;

        if (!GetClientRect(SR_ghwnd, &rc))
        {
            return;
        }

        // center of the client area in window coordinates
        center.x = (rc.right - rc.left) / 2;
        center.y = (rc.bottom - rc.top) / 2;

        if (!ClientToScreen(SR_ghwnd, &center))
        {
            return;
        }

        // first frame only parks the cursor at the center,
        // otherwise that big jump would rotate the camera once
        if (firstEnableFrame)
        {
            SetCursorPos(center.x, center.y);
            firstEnableFrame = FALSE;
            return;
        }

        if (!GetCursorPos(&mousePos))
        {
            return;
        }

        // calculate movement from window center
        int deltaX = mousePos.x - center.x;
        int deltaY = mousePos.y - center.y;

        // mouse sensetivity in degree per pixel
        const float sensitivity = 0.1f;
        SR_cam.yaw = SR_cam.yaw - (float)deltaX * sensitivity;
        SR_cam.pitch = SR_cam.pitch - (float)deltaY * sensitivity;

        // privent camera from fliping (pitch stops just before straight up/down)
        if (SR_cam.pitch > 89.0f)
        {
            SR_cam.pitch = 89.0f;
        }

        if (SR_cam.pitch < -89.0f)
        {
            SR_cam.pitch = -89.0f;
        }

        // put the cursor back to the center so we always measure the next movement
        SetCursorPos(center.x, center.y);
    }
    else
    {
        firstEnableFrame = TRUE;
    }
}

void uninitialise(void)
{
    // code
    // if exiting in fullscreen first restore then proceed
    if (SR_bFullscreen == TRUE)
    {
        toggleFullscreen();
        SR_bFullscreen = FALSE;
    }

    // first check the current context and if it is then unmake it
    if (wglGetCurrentContext() == SR_ghrc)
    {
        wglMakeCurrent(NULL, NULL);
    }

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

    // close spline data file
    if (SR_gpSplineData)
    {
        fprintf(SR_gpSplineData, "\nSSR: Program successfully terminated.\n");
        fclose(SR_gpSplineData);
        SR_gpSplineData = NULL;
    }
}
