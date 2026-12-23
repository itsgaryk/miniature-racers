/*
 * The application window, the message loop and frame timing.
 */
#include <windows.h>
#include <objbase.h>
#include <ddraw.h>
#include <string.h>

#include "winmain.h"
#include "carctrl.h"
#include "comm_local.h"
#include "directx.h"
#include "directx_local.h"
#include "game.h"
#include "gamemode.h"
#include "hud.h"
#include "music.h"
#include "netgame.h"
#include "quad.h"
#include "raster.h"
#include "scene.h"
#include "trackobj.h"
#include "video.h"

static HACCEL g_47bdd0;
static long g_47bdd4;                     /* time of the last frame, in ms */
static unsigned char g_47bdd8[640 * 480]; /* 8-bit frame buffer */
static HINSTANCE g_4c6dd8;
static int g_4c6ddc; /* a menu is open */
static int g_4c6de4; /* application is active */
static HWND g_4c6de8;

/* the screen saver setting found at start-up, restored on exit */
// GLOBAL: 0x00470ab4
static BOOL g_470ab4 = FALSE;
// GLOBAL: 0x00470ab8
static int g_470ab8 = 640; /* screen width */
// GLOBAL: 0x00470abc
static int g_470abc = 480; /* screen height */

// GLOBAL: 0x0047bdcc
level_t *g_level;

/* registers the window class, creates the window and starts up the subsystems */
// FUNCTION: 0x0043e650
int sub_43e650(HINSTANCE instance, HINSTANCE previous, int show, LPSTR commandLine)
{
    WNDCLASS wc;
    int hasArguments;

    hasArguments = strlen(commandLine) != 0;
    g_4c6dd8 = instance;
    if (!previous)
    {
        wc.hCursor = NULL;
        wc.hIcon = LoadIcon(instance, "AppIcon");
        wc.lpszMenuName = NULL;
        wc.lpszClassName = "Micro Machines V3";
        wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
        wc.hInstance = instance;
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = sub_43ec90;
        wc.cbClsExtra = 0;
        wc.cbWndExtra = 0;
        if (!RegisterClass(&wc))
            return FALSE;
    }
    g_47bdd0 = LoadAccelerators(instance, "AppAccel");
    g_4c6de8 = CreateWindowEx(WS_EX_APPWINDOW, "Micro Machines V3", "Micro Machines V3",
                              WS_POPUP | WS_CAPTION | WS_SYSMENU, 0, 0, 320, 240, NULL, NULL,
                              instance, NULL);
    ShowWindow(g_4c6de8, show);
    UpdateWindow(g_4c6de8);
    if (!sub_441b00(g_4c6de8, g_4c6dd8, hasArguments))
        return FALSE;
    sub_440ca0(g_4c6de8, g_4c6dd8);
    sub_409f80(g_hardware3D);
    g_level = sub_4133d0();
    sub_4473c0();
    sub_443f40();
    sub_45f190(g_4c6de8);
    sub_45d060(g_directSound);
    SystemParametersInfo(SPI_GETSCREENSAVEACTIVE, 0, &g_470ab4, 0);
    if (g_470ab4)
        SystemParametersInfo(SPI_SETSCREENSAVEACTIVE, FALSE, NULL, 0);
    CoInitialize(NULL);
    sub_422900();
    return TRUE;
}

/* program entry: the message loop, rendering frames while there are no messages */
// FUNCTION: 0x0043e7f0
int PASCAL WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR commandLine, int show)
{
    MSG msg;

    if (!sub_43e650(instance, previous, show, commandLine))
        return FALSE;
    for (;;)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                break;
            if (!g_4c6de8 || !TranslateAccelerator(g_4c6de8, g_47bdd0, &msg))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else if (sub_43e910())
        {
            WaitMessage();
        }
    }
    sub_45cce0();
    sub_441a80();
    sub_45f2c0();
    if (g_470ab4)
        SystemParametersInfo(SPI_SETSCREENSAVEACTIVE, TRUE, NULL, SPIF_SENDWININICHANGE);
    CoUninitialize();
    sub_422ab0();
    return msg.wParam;
}

/* remembers whether a menu is open and redraws it */
// FUNCTION: 0x0043e8d0
void sub_43e8d0(int open)
{
    if (open)
    {
        g_4c6ddc = TRUE;
        DrawMenuBar(g_4c6de8);
        RedrawWindow(g_4c6de8, NULL, NULL, RDW_FRAME);
    }
    else
    {
        g_4c6ddc = FALSE;
    }
}

/* runs when the message queue is empty; returns whether to wait for a message */
// FUNCTION: 0x0043e910
int sub_43e910(void)
{
    if (g_4c6de4 && !g_4c6ddc)
    {
        sub_43e940();
        return 0;
    }
    sub_43ec80();
    return 0;
}

/* runs one frame once 40 ms have passed */
// FUNCTION: 0x0043e940
void sub_43e940(void)
{
    DDSURFACEDESC desc;
    int keys;
    int y;
    unsigned char *dest;
    unsigned char *source;

    if (sub_45ccc0())
        sub_45cd10();
    g_58f864 = timeGetTime();
    if (g_592af0.hostId)
    {
        if (g_netActive)
        {
            sub_423270();
            if (g_58f864 - g_47bdd4 < 40)
                return;
            sub_423dd0();
            sub_423c20();
        }
        else
        {
            if (g_58f864 - g_47bdd4 < 40)
                return;
            if (sub_423190() == -1)
                sub_404d40(0);
            else
                sub_423090();
        }
    }
    else
    {
        if (g_58f864 - g_47bdd4 < 40)
            return;
    }
    g_47bdd4 = g_58f864;
    sub_440ea0();
    if (!g_hardware3D)
    {
        if (g_primarySurface->IsLost() == DDERR_SURFACELOST)
            g_primarySurface->Restore();
        desc.dwSize = sizeof(desc);
        sub_40ca10(g_47bdd8, g_470ab8);
        sub_40ca80(g_47bdd8, g_470ab8);
        keys = sub_40cb20(g_47bdd8, g_470ab8);
        if (g_backSurface->Lock(NULL, &desc, DDLOCK_WAIT, NULL) == DD_OK)
        {
            if (desc.ddpfPixelFormat.dwRGBBitCount == 8)
            {
                dest = (unsigned char *)desc.lpSurface;
                source = g_47bdd8;
                for (y = 0; y < g_470abc; y++)
                {
                    memcpy(dest, source, g_470ab8);
                    dest += desc.lPitch;
                    source += g_470ab8;
                }
            }
            g_backSurface->Unlock(NULL);
            if (keys != 1)
            {
                if (keys & 4)
                    sub_43ec00(320, 240);
                if (keys & 8)
                    sub_43ec00(640, 480);
                if (keys & 2)
                    sub_43ebf0();
                if (keys & 0x10)
                    sub_444190(1);
                if (keys & 0x80)
                    sub_444190(0);
            }
        }
        g_primarySurface->Flip(NULL, DDFLIP_WAIT);
    }
    else
    {
        sub_441fe0();
        sub_45c5f0();
        sub_442230();
        sub_441f60();
        sub_40ca10(NULL, 0);
        keys = sub_40cb20(NULL, 0);
        if (keys != 1)
        {
            if (keys & 4)
                sub_43ec00(320, 240);
            if (keys & 8)
                sub_43ec00(640, 480);
            if (keys & 2)
                sub_43ebf0();
            if (keys & 0x10)
                sub_444190(1);
            if (keys & 0x80)
                sub_444190(0);
        }
        sub_45c630();
        sub_441fa0();
    }
}

/* reloads after a change of display settings */
// FUNCTION: 0x0043ebf0
void sub_43ebf0(void)
{
    sub_40c960();
    sub_442c10();
}

/* changes the screen resolution */
// FUNCTION: 0x0043ec00
void sub_43ec00(int width, int height)
{
    if (g_hardware3D)
    {
        sub_442340(0, 0, 0);
        if (sub_443440())
        {
            sub_443490();
            if (sub_442d60())
                sub_40c9c0(640, 480);
        }
    }
    else
    {
        g_590e24 = 0;
        sub_40c9c0(width, height);
        if (width != g_470ab8)
        {
            sub_442ae0(width, height);
            g_470ab8 = width;
            g_470abc = height;
        }
    }
}

/* does nothing while the game is not running */
// FUNCTION: 0x0043ec80
void sub_43ec80(void)
{
}

/* the main window procedure */
// FUNCTION: 0x0043ec90
LRESULT CALLBACK sub_43ec90(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    RECT rect;

    switch (message)
    {
    case WM_DESTROY:
        g_4c6de8 = NULL;
        PostQuitMessage(0);
        break;
    case WM_MOVE:
    case WM_SIZE:
    case WM_DISPLAYCHANGE:
        if (g_4c6de4 && !IsIconic(window))
        {
            SetRect(&rect, 0, GetSystemMetrics(SM_CYCAPTION), GetSystemMetrics(SM_CXSCREEN),
                    GetSystemMetrics(SM_CYSCREEN));
            AdjustWindowRectEx(&rect, WS_POPUP | WS_CAPTION, FALSE, 0);
            SetWindowPos(window, NULL, rect.left, rect.top, rect.right - rect.left,
                         rect.bottom - rect.top, SWP_NOZORDER | SWP_NOACTIVATE);
        }
        break;
    case WM_ACTIVATEAPP: g_4c6de4 = wParam; break;
    case WM_SETCURSOR:
        if (g_4c6de4 && !g_4c6ddc)
        {
            SetCursor(NULL);
            return TRUE;
        }
        break;
    case WM_KEYUP: sub_450ca0(wParam); return 0;
    case WM_CHAR: sub_450bf0(wParam); return 0;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDCANCEL: PostMessage(window, WM_CLOSE, 0, 0); break;
        case IDM_TOGGLE_SHADOWS:
            if (g_hardware3D)
            {
                g_4734d0 ^= 1;
                CheckMenuItem(GetMenu(g_4c6de8), IDM_TOGGLE_SHADOWS,
                              g_4734d0 ? MF_CHECKED : MF_UNCHECKED);
            }
            break;
        case IDM_HIGH_RES:
            if (!g_hardware3D && g_4734f0 == 4 && g_592e00 == 2 && !sub_447760())
            {
                if (g_4734cc == 1)
                {
                    sub_43ec00(320, 240);
                    g_4734cc = 0;
                    sub_43ebf0();
                    sub_447770();
                    CheckMenuItem(GetMenu(g_4c6de8), IDM_HIGH_RES, MF_UNCHECKED);
                }
                else
                {
                    sub_43ec00(640, 480);
                    g_4734cc = 1;
                    sub_43ebf0();
                    sub_447770();
                    CheckMenuItem(GetMenu(g_4c6de8), IDM_HIGH_RES, MF_CHECKED);
                }
            }
            break;
        }
        return 0;
    case WM_SYSCOMMAND:
        /* stop the keyboard menu, screen saver and monitor power-off */
        if (wParam == SC_KEYMENU || wParam == SC_SCREENSAVE || wParam == SC_MONITORPOWER)
            return 0;
        break;
    case WM_ENTERMENULOOP: sub_43e8d0(TRUE); break;
    case WM_EXITMENULOOP: sub_43e8d0(FALSE); break;
    case MM_MCINOTIFY: sub_45f290(wParam, lParam); return 0;
    }
    return DefWindowProc(window, message, wParam, lParam);
}
