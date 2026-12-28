/*
 * The game's window: a normal window, the whole screen in another resolution ("fullscreen") or a
 * window without borders over the whole screen ("borderless").
 *
 * The choice is in display.ini beside the program:
 *
 *     [Display]
 *     Mode=windowed
 *     Width=1280
 *     Height=960
 *     Widescreen=1  0 keeps the original's 4:3 picture, with black bars beside it
 *     FrameRate=0  the most pictures a second: 25 shows only those that the game makes, 0 as many
 *                  as the screen can
 */
#include <string.h>
#include <wchar.h>

#include "display.h"

enum displayKind_t { WINDOWED, FULL_SCREEN, BORDERLESS };

static displayKind_t g_kind = WINDOWED;
static SIZE g_chosen = {1280, 960};
static SIZE g_output = {1280, 960};
static HWND g_window;
static WNDPROC g_gameProcedure;
static bool g_wide = true;      /* the picture may be wider than 4:3 */
static bool g_placing;          /* the window is being moved here, not by the game or the player */
static bool g_modeChanged;      /* the screen has the resolution of "fullscreen" */

void (*g_repaint)(HDC dc);

void LoadSettings(HMODULE self)
{
    wchar_t path[MAX_PATH], text[32];
    DWORD length = GetModuleFileNameW(self, path, MAX_PATH);
    if (length == 0 || length > MAX_PATH - 16)
        return;
    wcscpy(wcsrchr(path, L'\\') + 1, L"display.ini");
    GetPrivateProfileStringW(L"Display", L"Mode", L"windowed", text, 32, path);
    if (!_wcsicmp(text, L"fullscreen"))
        g_kind = FULL_SCREEN;
    else if (!_wcsicmp(text, L"borderless"))
        g_kind = BORDERLESS;
    const int width = GetPrivateProfileIntW(L"Display", L"Width", g_chosen.cx, path);
    const int height = GetPrivateProfileIntW(L"Display", L"Height", g_chosen.cy, path);
    if (width >= 320 && height >= 240 && width <= 16384 && height <= 16384)
        g_chosen = {width, height};
    g_output = g_chosen;
    g_wide = GetPrivateProfileIntW(L"Display", L"Widescreen", 1, path) != 0;
    const int rate = GetPrivateProfileIntW(L"Display", L"FrameRate", 0, path);
    FramesSetRate(rate);
    Log("display.ini: %ls, %ld x %ld, frame rate %d", text, g_chosen.cx, g_chosen.cy, rate);
}

HWND GameWindow()
{
    return g_window;
}

bool IsWindowReady()
{
    return g_window != NULL;
}

SIZE OutputSize()
{
    return g_output;
}

RECT PictureArea()
{
    int width = g_output.cx, height = g_output.cy;
    if (width * GAME_HEIGHT > height * GAME_WIDTH)
        width = MulDiv(height, GAME_WIDTH, GAME_HEIGHT);
    else
        height = MulDiv(width, GAME_HEIGHT, GAME_WIDTH);
    RECT area;
    area.left = (g_output.cx - width) / 2;
    area.top = (g_output.cy - height) / 2;
    area.right = area.left + width;
    area.bottom = area.top + height;
    return area;
}

RECT WideArea()
{
    RECT area = PictureArea();
    if (!g_wide)
        return area;
    const int width = area.right - area.left, height = area.bottom - area.top;
    const int most = MulDiv(height, WIDEST, 100);
    const int side = ((most < g_output.cx ? most : g_output.cx) - width) / 2;
    if (side > 0)
    {
        area.left -= side;
        area.right += side;
    }
    /* an odd width leaves one line over */
    if (area.left <= 1 && g_output.cx - area.right <= 1)
    {
        area.left = 0;
        area.right = g_output.cx;
    }
    return area;
}

static bool ChangeScreen()
{
    DEVMODEW mode = {};
    mode.dmSize = sizeof(mode);
    mode.dmPelsWidth = g_chosen.cx;
    mode.dmPelsHeight = g_chosen.cy;
    mode.dmBitsPerPel = 32;
    mode.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT | DM_BITSPERPEL;
    /* CDS_FULLSCREEN: Windows puts the desktop back when the program ends, even after a crash */
    g_modeChanged = ChangeDisplaySettingsW(&mode, CDS_FULLSCREEN) == DISP_CHANGE_SUCCESSFUL;
    return g_modeChanged;
}

static void RestoreScreen()
{
    if (g_modeChanged)
        ChangeDisplaySettingsW(NULL, 0);
    g_modeChanged = false;
}

static void PlaceWindow()
{
    g_placing = true;
    if (g_kind == WINDOWED)
    {
        const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
        RECT frame = {0, 0, g_chosen.cx, g_chosen.cy}, work;
        AdjustWindowRectEx(&frame, style, FALSE, WS_EX_APPWINDOW);
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
        const int borderX = frame.right - frame.left - g_chosen.cx;
        const int borderY = frame.bottom - frame.top - g_chosen.cy;
        /* A window that does not fit becomes the largest one of the same shape that does. */
        int width = g_chosen.cx, height = g_chosen.cy;
        const int roomX = work.right - work.left - borderX, roomY = work.bottom - work.top - borderY;
        if (width > roomX)
        {
            height = MulDiv(height, roomX, width);
            width = roomX;
        }
        if (height > roomY)
        {
            width = MulDiv(width, roomY, height);
            height = roomY;
        }
        g_output = {width, height};
        SetWindowLongW(g_window, GWL_STYLE, style | WS_VISIBLE);
        SetWindowPos(g_window, HWND_NOTOPMOST, work.left + (roomX - width) / 2, work.top + (roomY - height) / 2,
                     width + borderX, height + borderY, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    }
    else
    {
        if (g_kind == FULL_SCREEN && !g_modeChanged)
            ChangeScreen();
        g_output = {GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
        SetWindowLongW(g_window, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        SetWindowPos(g_window, HWND_TOP, 0, 0, g_output.cx, g_output.cy, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    }
    Log("Window placed, %ld x %ld%s", g_output.cx, g_output.cy, g_modeChanged ? ", screen resolution changed" : "");
    g_placing = false;
}

static LRESULT CALLBACK WindowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_MOVE:
    case WM_SIZE:
    case WM_DISPLAYCHANGE:
        /* The game would stretch its window over the screen here. */
        return DefWindowProcA(window, message, wParam, lParam);
    case WM_ACTIVATEAPP:
        Log(wParam ? "The game is in front" : "The game is in the background");
        if (g_kind == FULL_SCREEN && !g_placing)
        {
            if (!wParam)
            {
                RestoreScreen();
                ShowWindow(window, SW_MINIMIZE);
            }
            else if (!g_modeChanged)
            {
                ShowWindow(window, SW_RESTORE);
                PlaceWindow();
            }
        }
        break;
    case WM_SETCURSOR:
        /* The game hides the pointer, but the title bar needs one. */
        if (LOWORD(lParam) != HTCLIENT)
            return DefWindowProcA(window, message, wParam, lParam);
        break;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT:
    {
        PAINTSTRUCT paint;
        HDC dc = BeginPaint(window, &paint);
        if (g_repaint)
            g_repaint(dc);
        else
            FillRect(dc, &paint.rcPaint, (HBRUSH)GetStockObject(BLACK_BRUSH));
        EndPaint(window, &paint);
        return 0;
    }
    case WM_DESTROY:
        Log("The window closed");
        RestoreScreen();
        break;
    }
    return CallWindowProcA(g_gameProcedure, window, message, wParam, lParam);
}

void AdoptWindow(HWND window)
{
    if (g_window || !window)
        return;
    g_window = window;
    g_gameProcedure = (WNDPROC)SetWindowLongA(window, GWL_WNDPROC, (LONG)WindowProcedure);
    PlaceWindow();
}
