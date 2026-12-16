
#include <windows.h>
#include <gl.h>
#include <glu.h>

extern int LoadTexture(const char* filename, int alpha);

HDC hDC;
HGLRC hRC;
HWND hWnd;
int texture = -1;

void InitOpenGL()
{
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    glEnable(GL_TEXTURE_2D);

    texture = LoadTexture(
        "C:\\project\\project\\rock.bmp", 255
    );// here should be the path to your .bmp files!!!
}

void DrawScene()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    if (texture != -1)
    {
        glBindTexture(GL_TEXTURE_2D, texture);
        glColor3f(1, 1, 1);

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex2f(-0.8f, -0.8f);
        glTexCoord2f(1, 0); glVertex2f(0.8f, -0.8f);
        glTexCoord2f(1, 1); glVertex2f(0.8f, 0.8f);
        glTexCoord2f(0, 1); glVertex2f(-0.8f, 0.8f);
        glEnd();
    }

    SwapBuffers(hDC);
}

void SetupPixelFormat()
{
    PIXELFORMATDESCRIPTOR pfd = {};
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;
    pfd.iLayerType = PFD_MAIN_PLANE;

    int format = ChoosePixelFormat(hDC, &pfd);
    SetPixelFormat(hDC, format, &pfd);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        BeginPaint(hwnd, &ps);
        DrawScene();
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY:
        wglMakeCurrent(NULL, NULL);
        wglDeleteContext(hRC);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int main()
{
    HINSTANCE hInstance = GetModuleHandle(NULL);

    WNDCLASS wc = {};
    wc.style = CS_OWNDC;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"OpenGLWindow";
    RegisterClass(&wc);

    hWnd = CreateWindow(
        L"OpenGLWindow", L"OpenGL Texture",
        WS_OVERLAPPEDWINDOW,
        100, 100, 800, 600,
        NULL, NULL, hInstance, NULL
    );

    if (!hWnd) return -1;

    hDC = GetDC(hWnd);
    SetupPixelFormat();

    hRC = wglCreateContext(hDC);
    if (!hRC || !wglMakeCurrent(hDC, hRC)) return -1;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);
    glMatrixMode(GL_MODELVIEW);

    InitOpenGL();

    if (texture == -1)
        MessageBoxW(NULL, L"Texture loading failed!", L"Error", MB_OK);

    ShowWindow(hWnd, SW_SHOW);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(hRC);
    ReleaseDC(hWnd, hDC);

    return 0;
}
