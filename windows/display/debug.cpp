/*
 * The debug menu: F12 opens it over whatever the game shows.
 *
 * The game stands still while the menu is open or while it is paused here: its main loop then waits
 * in DebugNextMessage, and its clock with it, so it notices nothing. What the menu does to the game
 * itself is in the game's own program, platform/debug.c. States are files in the folder "states"
 * beside the program.
 */
#include <string.h>
#include <wchar.h>

#include <algorithm>
#include <string>
#include <vector>

#include "../../platform/debug.h"
#include "display.h"

static const int SLOTS = 5;
static const double GAME_STEP = 40;             /* milliseconds */
static const double MESSAGE_TIME = 3000;
static const double COUNT_TIME = 500;           /* between two values of the frame rate */
static const double SPEEDS[] = {1, 0.5, 0.25, 0.1};
static const char *const SPEED_NAMES[] = {"Normal", "50%", "25%", "10%"};

static const COLORREF BACKGROUND = RGB(16, 20, 32), SELECTED = RGB(44, 84, 160), TEXT = RGB(255, 255, 255),
                      VALUE = RGB(255, 208, 96), GREY = RGB(136, 142, 156);
static const DWORD CLEARNESS = 0xd8000000;      /* alpha of the background */

enum itemKind_t { LOAD, SAVE, FPS, INFO, PAUSE, STEP, SPEED, GAME };

struct Item
{
    itemKind_t kind;
    const char *name;
    int command;                /* GAME: DEBUG_... */
    bool stays;                 /* the menu stays open */
    int choice;
};

static Item g_items[] = {
    {LOAD, "Load state", 0, false, 0},
    {SAVE, "Save state", 0, false, 0},
    {FPS, "Show FPS", 0, true, 0},
    {INFO, "Show car and track info", 0, true, 0},
    {PAUSE, "Pause", 0, false, 0},
    {STEP, "Step one frame (F11)", 0, true, 0},
    {SPEED, "Speed", 0, true, 0},
    {GAME, "Win a point", DEBUG_WIN_POINT, false, 0},
    {GAME, "Win the game", DEBUG_WIN_GAME, false, 0},
    {GAME, "Skip to the last lap", DEBUG_LAST_LAP, false, 0},
    {GAME, "Finish now", DEBUG_FINISH, false, 0},
    {GAME, "Give weapon", DEBUG_WEAPON, false, 0},
    {GAME, "Computer drives my car", DEBUG_DRIVE, true, 0},
    {GAME, "Go to track", DEBUG_TRACK, false, 0},
    {GAME, "Unlock everything", DEBUG_UNLOCK, true, 0},
};
static const int ITEMS = sizeof(g_items) / sizeof(g_items[0]);

static const debugGame_t *g_game;       /* NULL if the program has no debug menu */
static std::wstring g_folder;           /* of the states */
static bool g_open, g_paused, g_showRate, g_showInfo;
static bool g_leaving;                  /* closed, but its keys are still down */
static bool g_waiting;                  /* the game stands still */
static bool g_step;                     /* it may take one step */
static bool g_changed;                  /* what the panels show */
static int g_selected;
static std::string g_message;
static double g_messageEnd;
static int g_pictures, g_rate;
static double g_countStart;

void DebugStart(HMODULE self)
{
    wchar_t path[MAX_PATH];
    const DWORD length = GetModuleFileNameW(self, path, MAX_PATH);
    if (length && length < MAX_PATH)
        g_folder = std::wstring(path, wcsrchr(path, L'\\') + 1) + L"states\\";
    auto game = (debugGameFunction_t)(void *)GetProcAddress(GetModuleHandleW(NULL), "DebugGame");
    g_game = game ? game() : NULL;
}

static void Tell(const std::string &message)
{
    g_message = message;
    g_messageEnd = Now() + MESSAGE_TIME;
    g_changed = true;
    Log("Debug menu: %s", message.c_str());
}

/* -- states -- */

static std::wstring StateFile(int slot)
{
    return g_folder + L"state" + std::to_wstring(slot + 1) + L".dat";
}

/* When the state in a slot was saved, or "" */
static std::string StateTime(int slot)
{
    WIN32_FILE_ATTRIBUTE_DATA data;
    FILETIME local;
    SYSTEMTIME time;
    char date[64], hour[64];
    if (!GetFileAttributesExW(StateFile(slot).c_str(), GetFileExInfoStandard, &data) ||
        !FileTimeToLocalFileTime(&data.ftLastWriteTime, &local) || !FileTimeToSystemTime(&local, &time) ||
        !GetDateFormatA(LOCALE_USER_DEFAULT, 0, &time, "d MMM", date, sizeof(date)) ||
        !GetTimeFormatA(LOCALE_USER_DEFAULT, 0, &time, "HH':'mm':'ss", hour, sizeof(hour)))
        return "";
    return std::string(date) + ", " + hour;
}

static void Save(int slot)
{
    const std::wstring file = StateFile(slot), unfinished = file + L".new";
    const std::string name = "State " + std::to_string(slot + 1);
    CreateDirectoryW(g_folder.c_str(), NULL);
    HANDLE handle = CreateFileW(unfinished.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
    const char *wrong = "the file could not be written";
    if (handle != INVALID_HANDLE_VALUE)
    {
        wrong = g_game->saveState(handle, (DWORD)(LONGLONG)GameNow());
        CloseHandle(handle);
        if (!wrong && !MoveFileExW(unfinished.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING))
            wrong = "the file could not be written";
        if (wrong)
            DeleteFileW(unfinished.c_str());
    }
    Tell(wrong ? name + " was not saved: " + wrong : name + " saved");
}

static bool Load(int slot)
{
    const std::string name = "State " + std::to_string(slot + 1);
    HANDLE handle = CreateFileW(StateFile(slot).c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    const char *wrong = "the file could not be read";
    DWORD clock = 0;
    if (handle != INVALID_HANDLE_VALUE)
    {
        wrong = g_game->loadState(handle, &clock);
        CloseHandle(handle);
    }
    if (!wrong)
    {
        FrameStartAt(clock);
        g_step = true;          /* so that there is something to show, also when paused */
    }
    Tell(wrong ? name + " was not loaded: " + wrong : name + " loaded");
    return !wrong;
}

/* -- the items -- */

static int ChoiceCount(const Item &item)
{
    switch (item.kind)
    {
    case LOAD: case SAVE: return SLOTS;
    case SPEED: return sizeof(SPEEDS) / sizeof(SPEEDS[0]);
    case GAME: return g_game->choiceCount(item.command);
    default: return 0;
    }
}

static std::string Name(const Item &item)
{
    if (item.kind == FPS && g_showRate)
        return "Hide FPS";
    if (item.kind == INFO && g_showInfo)
        return "Hide car and track info";
    if (item.kind == PAUSE && g_paused)
        return "Continue";
    return item.name;
}

static std::string Value(const Item &item)
{
    char text[DEBUG_TEXT] = "";
    switch (item.kind)
    {
    case LOAD: case SAVE:
    {
        const std::string time = StateTime(item.choice);
        return std::to_string(item.choice + 1) + (time.empty() ? "  (empty)" : "  (" + time + ")");
    }
    case SPEED:
        return SPEED_NAMES[item.choice];
    case GAME:
        if (item.command == DEBUG_DRIVE)
            return g_game->isOn(item.command) ? "On" : "Off";
        if (item.command == DEBUG_UNLOCK)
            return g_game->isOn(item.command) ? "Done" : "";
        if (ChoiceCount(item))
            g_game->choiceName(item.command, item.choice, text);
        return text;
    default:
        return "";
    }
}

/* Why an item can't be used now, or "" */
static std::string WhyNot(const Item &item)
{
    const char *why = NULL;
    if (item.kind == LOAD || item.kind == SAVE)
        why = g_game->whyNoState();
    else if (item.kind == GAME)
        why = g_game->whyNot(item.command);
    if (!why && item.kind == LOAD && StateTime(item.choice).empty())
        why = "empty";
    return why ? why : "";
}

static void Close()
{
    g_open = false;
    g_leaving = true;
    g_changed = true;
}

static void Open()
{
    g_open = true;
    g_changed = true;
    for (Item &item : g_items)
    {
        const int now = item.kind == GAME ? g_game->choiceNow(item.command) : -1;
        if (now >= 0)
            item.choice = now;
    }
}

static void Choose(Item &item, int step)
{
    const int count = ChoiceCount(item);
    if (count)
        item.choice = (item.choice + step + count) % count;
    if (item.kind == LOAD || item.kind == SAVE)
        g_items[0].choice = g_items[1].choice = item.choice;    /* one slot for both */
}

static void Run(Item &item)
{
    if (!WhyNot(item).empty())
        return;
    bool stays = item.stays;
    switch (item.kind)
    {
    case LOAD: stays = !Load(item.choice); break;
    case SAVE: Save(item.choice); break;
    case FPS: g_showRate = !g_showRate; break;
    case INFO: g_showInfo = !g_showInfo; break;
    case PAUSE: g_paused = !g_paused; break;
    case STEP: g_paused = g_step = true; break;
    case SPEED: Choose(item, 1); break;
    case GAME:
        g_game->run(item.command, item.choice);
        Log("Debug menu: %s %s", item.name, Value(item).c_str());
        break;
    }
    if (!stays)
        Close();
}

/* Returns whether the key was for the menu. */
static bool Press(WPARAM key, bool repeated)
{
    if (key == VK_F12)
    {
        if (!repeated)
            g_open ? Close() : Open();
        return true;
    }
    if (key == VK_F11 && g_paused)
    {
        g_step = true;
        return true;
    }
    if (!g_open)
        return false;
    g_changed = true;
    switch (key)
    {
    case VK_UP: g_selected = (g_selected + ITEMS - 1) % ITEMS; break;
    case VK_DOWN: g_selected = (g_selected + 1) % ITEMS; break;
    case VK_LEFT: Choose(g_items[g_selected], -1); break;
    case VK_RIGHT: Choose(g_items[g_selected], 1); break;
    case VK_RETURN:
        if (!repeated)
            Run(g_items[g_selected]);
        break;
    case VK_ESCAPE: Close(); break;
    }
    return true;
}

/* -- drawing -- */

struct Line
{
    std::string name, value;
    COLORREF nameColour, valueColour;
    bool selected;
};

struct Panel
{
    HDC dc;
    HBITMAP bitmap;
    DWORD *pixels;
    int left, top, width, height;
    bool shown, isNew;
};

static Panel g_panels[PANELS];          /* the menu, and what stays when it is closed */
static HFONT g_font;
static int g_lineHeight;

static int TextWidth(HDC dc, const std::string &text)
{
    SIZE size = {};
    GetTextExtentPoint32A(dc, text.c_str(), text.size(), &size);
    return size.cx;
}

/* Draws the lines into a panel. */
static void Fill(Panel &panel, const std::vector<Line> &lines, int least)
{
    if (!panel.dc)
        panel.dc = CreateCompatibleDC(NULL);
    if (!g_font)
    {
        const int height = std::max(12, (int)(PictureArea().bottom - PictureArea().top) / 32);
        g_font = CreateFontA(-height, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Tahoma");
        g_lineHeight = height * 5 / 4;
    }
    SelectObject(panel.dc, g_font);
    const int space = g_lineHeight / 2;
    int names = 0, values = 0;
    for (const Line &line : lines)
    {
        names = std::max(names, TextWidth(panel.dc, line.name));
        values = std::max(values, TextWidth(panel.dc, line.value));
    }
    const int width = std::max(least, names + (values ? values + space * 2 : 0) + space * 2);
    const int height = lines.size() * g_lineHeight + space;
    if (width != panel.width || height != panel.height)
    {
        BITMAPINFO info = {};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = width;
        info.bmiHeader.biHeight = -height;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        void *pixels;
        HBITMAP bitmap = CreateDIBSection(panel.dc, &info, DIB_RGB_COLORS, &pixels, NULL, 0);
        if (!bitmap)
            return;
        SelectObject(panel.dc, bitmap);
        if (panel.bitmap)
            DeleteObject(panel.bitmap);
        panel.bitmap = bitmap;
        panel.pixels = (DWORD *)pixels;
        panel.width = width;
        panel.height = height;
    }

    SetBkMode(panel.dc, TRANSPARENT);
    SetDCBrushColor(panel.dc, BACKGROUND);
    const RECT all = {0, 0, width, height};
    FillRect(panel.dc, &all, (HBRUSH)GetStockObject(DC_BRUSH));
    int y = space / 2;
    for (const Line &line : lines)
    {
        const RECT row = {0, y, width, y + g_lineHeight};
        SetDCBrushColor(panel.dc, SELECTED);
        if (line.selected)
            FillRect(panel.dc, &row, (HBRUSH)GetStockObject(DC_BRUSH));
        SetTextColor(panel.dc, line.nameColour);
        TextOutA(panel.dc, space, y, line.name.c_str(), line.name.size());
        SetTextColor(panel.dc, line.valueColour);
        TextOutA(panel.dc, width - space - TextWidth(panel.dc, line.value), y, line.value.c_str(), line.value.size());
        y += g_lineHeight;
    }
    GdiFlush();
    const DWORD background = GetRValue(BACKGROUND) << 16 | GetGValue(BACKGROUND) << 8 | GetBValue(BACKGROUND);
    for (int i = 0; i < width * height; i++)
    {
        const DWORD colour = panel.pixels[i] & 0xffffff;
        panel.pixels[i] = colour | (colour == background ? CLEARNESS : 0xff000000);
    }
    panel.isNew = true;
}

static void FillMenu(Panel &panel)
{
    std::vector<Line> lines = {{"Debug menu", "", VALUE, VALUE, false}};
    for (int i = 0; i < ITEMS; i++)
    {
        const std::string why = WhyNot(g_items[i]);
        std::string value = Value(g_items[i]);
        if (i == g_selected && ChoiceCount(g_items[i]))
            value = "<  " + value + "  >";
        if (!why.empty() && why != "empty")
            value = ChoiceCount(g_items[i]) && g_items[i].kind == GAME ? value + "  (" + why + ")" : why;
        const bool usable = why.empty();
        lines.push_back({Name(g_items[i]), value, usable ? TEXT : GREY, usable ? VALUE : GREY, i == g_selected});
    }
    lines.push_back({"Up, Down, Left, Right, Enter", "F12 closes", GREY, GREY, false});
    const RECT area = PictureArea();
    Fill(panel, lines, (area.right - area.left) * 6 / 10);
    panel.left = area.left + (area.right - area.left - panel.width) / 2;
    panel.top = area.top + (area.bottom - area.top - panel.height) / 2;
}

static void FillStatus(Panel &panel)
{
    std::vector<Line> lines;
    auto add = [&](const std::string &text, COLORREF colour) { lines.push_back({text, "", colour, colour, false}); };
    char text[DEBUG_TEXT * 2];
    if (g_showRate)
        add(std::to_string(g_rate) + " FPS", VALUE);
    if (g_paused && !g_open)
        add("Paused. F11: one frame, F12: menu", VALUE);
    double speed = SPEEDS[g_items[SPEED].choice];
    if (speed != 1 && !g_waiting)
        add("Speed " + std::to_string((int)(speed * 100 + 0.5)) + "%", VALUE);
    if (!g_message.empty())
        add(g_message, VALUE);
    if (g_showInfo && g_game->describe(text))
        for (char *line = strtok(text, "\n"); line; line = strtok(NULL, "\n"))
            add(line, TEXT);
    panel.shown = !lines.empty();
    if (!panel.shown)
        return;
    Fill(panel, lines, 0);
    const RECT area = RendererRunning() ? WideArea() : PictureArea();
    panel.left = area.left + g_lineHeight / 2;
    panel.top = area.bottom - panel.height - g_lineHeight / 2;
}

static void Refresh()
{
    const double now = Now();
    static double last;
    if (!g_message.empty() && now > g_messageEnd)
    {
        g_message.clear();
        g_changed = true;
    }
    if (!g_changed && !(g_showInfo && now - last > 80))
        return;
    last = now;
    g_changed = false;
    g_panels[0].shown = g_open;
    if (g_open)
        FillMenu(g_panels[0]);
    FillStatus(g_panels[1]);
}

void DebugDrawOver()
{
    if (!g_game)
        return;
    Refresh();
    for (int i = 0; i < PANELS; i++)
    {
        Panel &panel = g_panels[i];
        if (panel.shown && panel.pixels)
            RendererDrawPanel(i, panel.pixels, panel.left, panel.top, panel.width, panel.height, panel.isNew);
        if (panel.shown)
            panel.isNew = false;
    }
}

void DebugPaintOver(HDC dc)
{
    if (!g_game)
        return;
    Refresh();
    for (const Panel &panel : g_panels)
        if (panel.shown && panel.pixels)
            BitBlt(dc, panel.left, panel.top, panel.width, panel.height, panel.dc, 0, 0, SRCCOPY);
}

void DebugCountPicture()
{
    const double now = Now();
    g_pictures++;
    if (now - g_countStart < COUNT_TIME)
        return;
    const int rate = (int)(g_pictures * 1000 / (now - g_countStart) + 0.5);
    if (rate != g_rate && g_showRate)
        g_changed = true;
    g_rate = rate;
    g_countStart = now;
    g_pictures = 0;
}

/* -- the main loop -- */

static bool KeysAreUp()
{
    for (int key : {VK_RETURN, VK_ESCAPE, VK_F12, VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT})
        if (GetAsyncKeyState(key) & 0x8000)
            return false;
    return true;
}

static void SetWaiting(bool waiting)
{
    if (waiting != g_waiting)
        g_game->setSound(!waiting);
    g_waiting = waiting;
    SetGameSpeed(waiting ? 0 : SPEEDS[g_items[SPEED].choice]);
}

static bool IsKey(UINT message)
{
    return message == WM_KEYDOWN || message == WM_KEYUP || message == WM_CHAR;
}

bool DebugNextMessage(MSG *message, HWND window, UINT first, UINT last, UINT remove)
{
    if (!g_game)
        return PeekMessageA(message, window, first, last, remove);
    g_game->beforeFrame();
    for (;;)
    {
        while (PeekMessageA(message, window, first, last, remove))
        {
            if (message->message == WM_KEYDOWN && Press(message->wParam, message->lParam & 1 << 30))
                continue;
            if (!g_waiting && !g_open)
                return true;
            if (message->message == WM_QUIT)
                return true;
            if (!IsKey(message->message))
                DispatchMessageA(message);
        }
        if (g_leaving && KeysAreUp())
            g_leaving = false;
        if (g_step)
        {
            /* The game takes a step when its clock is far enough. */
            g_step = false;
            SetWaiting(false);
            SetGameSpeed(0);
            SetGameTime(GameNow() + GAME_STEP);
            g_changed = true;
            return false;
        }
        const bool wait = g_open || g_paused || g_leaving;
        if (wait != g_waiting)
            g_changed = true;
        SetWaiting(wait);
        if (!wait)
            return false;
        CountTurn();
        FrameTurn();
        if (g_changed || (!g_message.empty() && Now() > g_messageEnd))
            FrameShowAgain();
        Sleep(5);
    }
}
