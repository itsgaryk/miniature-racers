/*
 * The Windows launcher. The player picks their own copy of the game, import.cpp checks and copies
 * it, and Play starts the game in the chosen window mode and resolution.
 *
 * Everything goes to the folder "game" beside the launcher, or to %LOCALAPPDATA%\Miniature Racers if
 * nothing can be written there. A game that an earlier launcher keeps elsewhere is copied: the game's
 * files, the program, saved games, launcher.ini with the choices made here, and display.ini, which
 * tells ddraw.dll (windows/display) how to show the game.
 */
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>
#include <shlobj.h>

#include <algorithm>
#include <atomic>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "import.h"
#include "resource.h"

namespace fs = std::filesystem;

static const wchar_t TITLE[] = L"Miniature Racers";
static const wchar_t READY[] = L"The game's files are complete. Ready to play.";
static const wchar_t ASK[] = L"Press Import and choose your English copy of Micro Machines V3: the disc image (.cue, "
                             L".img, .bin or .iso), a zip of it, or any file on the disc itself.";

/* messages from the worker thread */
enum
{
    WM_APP_PROGRESS = WM_APP + 1,   /* wParam: percent */
    WM_APP_CHECKED,                 /* wParam: the files are complete. lParam: std::wstring, a problem or empty */
    WM_APP_IMPORTED,                /* lParam: std::wstring, a problem or empty */
    WM_APP_GAME_ENDED               /* wParam: exit code */
};

struct DisplayMode
{
    const wchar_t *label;
    const wchar_t *name;            /* in display.ini */
};
static const DisplayMode MODES[] = {
    {L"Window", L"windowed"}, {L"Full screen", L"fullscreen"}, {L"Borderless full screen", L"borderless"}};
enum { MODE_WINDOW, MODE_FULL_SCREEN, MODE_BORDERLESS };

struct Size
{
    int width, height;
    bool operator==(const Size &) const = default;
    bool operator<(const Size &other) const
    {
        return std::pair(width, height) < std::pair(other.width, other.height);
    }
};
/* for the window: 4:3 like the original's picture, 16:10, 16:9 and 21:9 */
static const Size WINDOW_SIZES[] = {{640, 480},   {800, 600},   {1024, 768},  {1280, 720},  {1280, 800},
                                    {1280, 960},  {1440, 1080}, {1600, 900},  {1600, 1200}, {1680, 1050},
                                    {1920, 1080}, {1920, 1200}, {1920, 1440}, {2560, 1080}, {2560, 1440},
                                    {2560, 1600}, {2560, 1920}, {2880, 2160}, {3200, 1800}, {3440, 1440},
                                    {3840, 1600}};

/* A frame rate in display.ini: as many pictures as the screen can show. */
static const int FASTEST = 0;

enum class State { CHECKING, NEEDS_DISC, IMPORTING, READY, PLAYING };

static HWND g_dialog;
static State g_state;
static std::thread g_worker;
static std::atomic<bool> g_cancel;
static fs::path g_parts, g_folder;              /* beside the launcher, and the game's */
static fs::path g_earlier;                      /* a game to copy to g_folder, or empty */
static std::wstring g_note;                     /* about the folders, for after the first check */
static std::vector<importer::GameFile> g_files;
static std::vector<Size> g_listed;              /* what the resolution list shows */
static Size g_windowSize = {1280, 720};         /* the choices, kept while another mode shows its own */
static Size g_screenSize;
static std::vector<int> g_frameRates;           /* what the list of frame rates shows */

/* -- layout -- */

struct Placed
{
    HWND window;
    RECT place;
};
static std::vector<Placed> g_below;             /* what is below the status, as in the resource */
static RECT g_statusPlace, g_discPlace;
static SIZE g_dialogSize;

static RECT PlaceInDialog(HWND window)
{
    RECT place;
    GetWindowRect(window, &place);
    MapWindowPoints(NULL, g_dialog, (POINT *)&place, 2);
    return place;
}

static void RememberLayout()
{
    RECT dialog;
    GetWindowRect(g_dialog, &dialog);
    g_dialogSize = {dialog.right - dialog.left, dialog.bottom - dialog.top};
    g_statusPlace = PlaceInDialog(GetDlgItem(g_dialog, IDC_STATUS));
    g_discPlace = PlaceInDialog(GetDlgItem(g_dialog, IDC_DISC));
    for (HWND child = GetWindow(g_dialog, GW_CHILD); child; child = GetWindow(child, GW_HWNDNEXT))
        if (const RECT place = PlaceInDialog(child); place.top >= g_statusPlace.bottom)
            g_below.push_back({child, place});
}

/* Gives the status the height of its text, shows the progress below it during an import, and moves
   the rest down as far as that needs. */
static void LayOut()
{
    HWND status = GetDlgItem(g_dialog, IDC_STATUS), progress = GetDlgItem(g_dialog, IDC_PROGRESS);
    std::wstring text(GetWindowTextLengthW(status) + 1, 0);
    text.resize(GetWindowTextW(status, text.data(), text.size()));
    const int width = g_statusPlace.right - g_statusPlace.left, height = g_statusPlace.bottom - g_statusPlace.top;
    RECT needed = {0, 0, width, 0};
    HDC dc = GetDC(status);
    HGDIOBJ previous = SelectObject(dc, (HFONT)SendMessageW(status, WM_GETFONT, 0, 0));
    DrawTextW(dc, text.c_str(), -1, &needed, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
    SelectObject(dc, previous);
    ReleaseDC(status, dc);

    const int forText = std::max<int>(0, needed.bottom - height);
    int extra = forText;
    if (g_state == State::IMPORTING)
        extra += PlaceInDialog(progress).bottom - PlaceInDialog(progress).top + height / 2;
    const UINT flags = SWP_NOZORDER | SWP_NOACTIVATE;
    SetWindowPos(status, NULL, 0, 0, width, height + forText, flags | SWP_NOMOVE);
    SetWindowPos(GetDlgItem(g_dialog, IDC_DISC), NULL, 0, 0, g_discPlace.right - g_discPlace.left,
                 g_discPlace.bottom - g_discPlace.top + extra, flags | SWP_NOMOVE);
    for (const Placed &item : g_below)
        SetWindowPos(item.window, NULL, item.place.left, item.place.top + (item.window == progress ? forText : extra),
                     0, 0, flags | SWP_NOSIZE);
    SetWindowPos(g_dialog, NULL, 0, 0, g_dialogSize.cx, g_dialogSize.cy + extra, flags | SWP_NOMOVE);
    InvalidateRect(g_dialog, NULL, TRUE);
}

/* -- text -- */

static std::wstring Widen(const std::string &text)
{
    std::wstring wide(MultiByteToWideChar(CP_UTF8, 0, text.data(), text.size(), NULL, 0), 0);
    MultiByteToWideChar(CP_UTF8, 0, text.data(), text.size(), wide.data(), wide.size());
    return wide;
}

static void SetStatus(const std::wstring &text)
{
    SetDlgItemTextW(g_dialog, IDC_STATUS, text.c_str());
    LayOut();
}

/* -- settings -- */

static std::wstring ReadSetting(const wchar_t *name)
{
    std::wstring value(MAX_PATH * 4, 0);
    value.resize(GetPrivateProfileStringW(L"Launcher", name, L"", value.data(), value.size(),
                                          ((g_earlier.empty() ? g_folder : g_earlier) / L"launcher.ini").c_str()));
    return value;
}

static void WriteSetting(const wchar_t *name, const std::wstring &value)
{
    /* A file that starts as UTF-16 stays so. The default loses letters outside the local ones. */
    const fs::path path = g_folder / L"launcher.ini";
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file != INVALID_HANDLE_VALUE)
    {
        DWORD written;
        WriteFile(file, "\xff\xfe", 2, &written, NULL);
        CloseHandle(file);
    }
    WritePrivateProfileStringW(L"Launcher", name, value.c_str(), path.c_str());
}

/* -- display choices -- */

static int Selected(int control)
{
    return (int)SendDlgItemMessageW(g_dialog, control, CB_GETCURSEL, 0, 0);
}

static Size DesktopSize()
{
    return {GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
}

static std::vector<Size> ScreenSizes()
{
    std::vector<Size> sizes = {DesktopSize()};
    DEVMODEW mode = {};
    mode.dmSize = sizeof(mode);
    for (DWORD i = 0; EnumDisplaySettingsW(NULL, i, &mode); i++)
        if (mode.dmBitsPerPel == 32 && mode.dmPelsWidth >= 640 && mode.dmPelsHeight >= 480)
            sizes.push_back({(int)mode.dmPelsWidth, (int)mode.dmPelsHeight});
    std::sort(sizes.begin(), sizes.end());
    sizes.erase(std::unique(sizes.begin(), sizes.end()), sizes.end());
    return sizes;
}

static void ListResolutions()
{
    const int mode = Selected(IDC_MODE);
    const Size desktop = DesktopSize();
    Size wanted = desktop;
    if (mode == MODE_WINDOW)
    {
        g_listed.assign(std::begin(WINDOW_SIZES), std::end(WINDOW_SIZES));
        std::erase_if(g_listed, [&](Size size) { return size.width > desktop.width || size.height > desktop.height; });
        if (g_listed.empty())
            g_listed.push_back(WINDOW_SIZES[0]);
        wanted = g_windowSize;
    }
    else if (mode == MODE_FULL_SCREEN)
    {
        g_listed = ScreenSizes();
        wanted = g_screenSize;
    }
    else
        g_listed = {desktop};

    HWND list = GetDlgItem(g_dialog, IDC_RESOLUTION);
    SendMessageW(list, CB_RESETCONTENT, 0, 0);
    size_t select = g_listed.size() - 1;
    for (size_t i = 0; i < g_listed.size(); i++)
    {
        std::wstring label = std::to_wstring(g_listed[i].width) + L" x " + std::to_wstring(g_listed[i].height);
        if (g_listed[i] == desktop)
        {
            label += L" (this screen)";
            select = i;
        }
        SendMessageW(list, CB_ADDSTRING, 0, (LPARAM)label.c_str());
    }
    const auto found = std::find(g_listed.begin(), g_listed.end(), wanted);
    if (found != g_listed.end())
        select = found - g_listed.begin();
    SendMessageW(list, CB_SETCURSEL, select, 0);
}

static Size SelectedSize()
{
    const int i = Selected(IDC_RESOLUTION);
    return i >= 0 && i < (int)g_listed.size() ? g_listed[i] : DesktopSize();
}

static std::wstring SizeText(Size size)
{
    return std::to_wstring(size.width) + L"x" + std::to_wstring(size.height);
}

/* In hertz, or 0 if Windows does not say. */
static int ScreenRate()
{
    DEVMODEW mode = {};
    mode.dmSize = sizeof(mode);
    if (!EnumDisplaySettingsW(NULL, ENUM_CURRENT_SETTINGS, &mode) || mode.dmDisplayFrequency <= 1)
        return 0;
    return mode.dmDisplayFrequency;
}

static void ListFrameRates()
{
    const auto add = [](int rate, const std::wstring &label) {
        g_frameRates.push_back(rate);
        SendDlgItemMessageW(g_dialog, IDC_FRAME_RATE, CB_ADDSTRING, 0, (LPARAM)label.c_str());
    };
    add(25, L"25 (original)");
    add(60, L"60");
    const int screen = ScreenRate();
    if (screen > 60)
        add(FASTEST, std::to_wstring(screen) + L" (this screen)");
    size_t select = g_frameRates.size() - 1;
    const std::wstring chosen = ReadSetting(L"FrameRate");
    for (size_t i = 0; i < g_frameRates.size(); i++)
        if (chosen == std::to_wstring(g_frameRates[i]))
            select = i;
    SendDlgItemMessageW(g_dialog, IDC_FRAME_RATE, CB_SETCURSEL, select, 0);
}

static std::wstring SelectedFrameRate()
{
    return std::to_wstring(g_frameRates[Selected(IDC_FRAME_RATE)]);
}

static void LoadChoices()
{
    const std::wstring mode = ReadSetting(L"Mode");
    int select = MODE_WINDOW;
    for (int i = 0; i < (int)std::size(MODES); i++)
    {
        SendDlgItemMessageW(g_dialog, IDC_MODE, CB_ADDSTRING, 0, (LPARAM)MODES[i].label);
        if (mode == MODES[i].name)
            select = i;
    }
    SendDlgItemMessageW(g_dialog, IDC_MODE, CB_SETCURSEL, select, 0);
    g_screenSize = DesktopSize();
    Size size;
    if (swscanf(ReadSetting(L"Window").c_str(), L"%dx%d", &size.width, &size.height) == 2)
        g_windowSize = size;
    if (swscanf(ReadSetting(L"Screen").c_str(), L"%dx%d", &size.width, &size.height) == 2)
        g_screenSize = size;
    ListResolutions();
    ListFrameRates();
}

static void SaveChoices()
{
    WriteSetting(L"Mode", MODES[Selected(IDC_MODE)].name);
    WriteSetting(L"Window", SizeText(g_windowSize));
    WriteSetting(L"Screen", SizeText(g_screenSize));
    WriteSetting(L"FrameRate", SelectedFrameRate());
}

/* -- states -- */

static void SetState(State state)
{
    g_state = state;
    const bool importing = state == State::IMPORTING, playing = state == State::PLAYING;
    const bool busy = importing || playing || state == State::CHECKING;
    const struct
    {
        int control;
        bool enabled;
    } controls[] = {{IDC_BROWSE, !busy},
                    {IDC_PLAY, state == State::READY},
                    {IDC_MODE, !playing},
                    {IDC_RESOLUTION, !playing && Selected(IDC_MODE) != MODE_BORDERLESS},
                    {IDC_FRAME_RATE, !playing}};
    for (const auto &item : controls)
        EnableWindow(GetDlgItem(g_dialog, item.control), item.enabled);
    LayOut();
    ShowWindow(GetDlgItem(g_dialog, IDC_PROGRESS), importing ? SW_SHOW : SW_HIDE);
    SetDlgItemTextW(g_dialog, IDCANCEL, importing ? L"Cancel" : L"Close");
    EnableWindow(GetDlgItem(g_dialog, IDCANCEL), TRUE);
    /* The keyboard does nothing while a disabled button has the focus. */
    const int next = state == State::READY ? IDC_PLAY : busy ? IDCANCEL : IDC_BROWSE;
    SendMessageW(g_dialog, DM_SETDEFID, next, 0);
    SendMessageW(g_dialog, WM_NEXTDLGCTL, (WPARAM)GetDlgItem(g_dialog, next), TRUE);
}

static void AskForDisc()
{
    SetStatus(ASK);
    SetState(State::NEEDS_DISC);
}

template <typename Work> static void RunWorker(Work work)
{
    if (g_worker.joinable())
        g_worker.join();
    g_cancel = false;
    g_worker = std::thread(work);
}

static void PostResult(UINT message, WPARAM wParam, const std::wstring &text)
{
    auto *copy = new std::wstring(text);
    if (!PostMessageW(g_dialog, message, wParam, (LPARAM)copy))
        delete copy;
}

static importer::Progress ReportProgress()
{
    return [last = -1](double part) mutable {
        const int percent = (int)(part * 100);
        if (percent != last)
            PostMessageW(g_dialog, WM_APP_PROGRESS, last = percent, 0);
        return !g_cancel;
    };
}

/* Runs a step of the worker and returns what went wrong, in words for the player. */
template <typename Step> static std::wstring Attempt(Step step)
{
    try
    {
        step();
        return L"";
    }
    catch (const importer::Problem &problem)
    {
        return Widen(problem.what());
    }
    catch (const importer::Cancelled &)
    {
        return L"Cancelled.";
    }
    catch (const std::exception &problem)
    {
        return L"Something went wrong: " + Widen(problem.what());
    }
}

static void CheckFiles()
{
    SetStatus(g_earlier.empty() ? L"Checking the game's files..." : L"Copying your game and saves to this folder...");
    SetState(State::CHECKING);
    RunWorker([earlier = g_earlier] {
        bool complete = false;
        const std::wstring problem = Attempt([&] {
            importer::CheckParts(g_parts);
            if (!earlier.empty())
                importer::CopyGame(earlier, g_folder, [](double) { return !g_cancel; });
            complete = importer::CheckGame(g_folder, g_files, [](double) { return !g_cancel; });
            if (complete)
                importer::CompleteProgram(g_parts, g_folder);
        });
        PostResult(WM_APP_CHECKED, complete, problem);
    });
}

static void StartImport(const fs::path &file)
{
    SetDlgItemTextW(g_dialog, IDC_FILE, file.c_str());
    SetStatus(L"Checking and copying the game's files...");
    SendDlgItemMessageW(g_dialog, IDC_PROGRESS, PBM_SETPOS, 0, 0);
    SetState(State::IMPORTING);
    RunWorker([file] {
        PostResult(WM_APP_IMPORTED, 0, Attempt([&] {
                       importer::CheckParts(g_parts);
                       importer::ImportGame(file, g_folder, g_files, ReportProgress());
                       importer::CompleteProgram(g_parts, g_folder);
                   }));
    });
}

static void Browse()
{
    std::wstring path(32768, 0);
    OPENFILENAMEW open = {};
    open.lStructSize = sizeof(open);
    open.hwndOwner = g_dialog;
    open.lpstrFilter = L"Disc images and zip files\0*.cue;*.img;*.bin;*.iso;*.zip\0All files\0*.*\0";
    open.lpstrFile = path.data();
    open.nMaxFile = path.size();
    open.lpstrTitle = L"Choose your copy of Micro Machines V3";
    open.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
    if (GetOpenFileNameW(&open))
        StartImport(path.c_str());
}

/* -- playing -- */

static void Play()
{
    SaveChoices();
    const Size size = SelectedSize();
    const std::wstring settings = (g_folder / L"display.ini").wstring();
    WritePrivateProfileStringW(L"Display", L"Mode", MODES[Selected(IDC_MODE)].name, settings.c_str());
    WritePrivateProfileStringW(L"Display", L"Width", std::to_wstring(size.width).c_str(), settings.c_str());
    WritePrivateProfileStringW(L"Display", L"Height", std::to_wstring(size.height).c_str(), settings.c_str());
    WritePrivateProfileStringW(L"Display", L"FrameRate", SelectedFrameRate().c_str(), settings.c_str());

    const std::wstring program = (g_folder / L"micro.exe").wstring();
    std::wstring command = L"\"" + program + L"\"";     /* no arguments: any would turn off the 3D card */
    STARTUPINFOW start = {};
    start.cb = sizeof(start);
    PROCESS_INFORMATION process;
    if (!CreateProcessW(program.c_str(), command.data(), NULL, NULL, FALSE, 0, NULL, g_folder.c_str(), &start,
                        &process))
    {
        SetStatus(L"The game did not start (Windows error " + std::to_wstring(GetLastError()) + L").");
        return;
    }
    CloseHandle(process.hThread);
    SetStatus(L"The game is running.");
    SetState(State::PLAYING);
    RunWorker([handle = process.hProcess] {
        /* Closing the launcher leaves the game running. */
        while (WaitForSingleObject(handle, 200) == WAIT_TIMEOUT && !g_cancel)
            ;
        DWORD code = 0;
        GetExitCodeProcess(handle, &code);
        CloseHandle(handle);
        PostMessageW(g_dialog, WM_APP_GAME_ENDED, code, 0);
    });
}

static void Close()
{
    g_cancel = true;
    if (g_state == State::IMPORTING)        /* stops first; the window stays */
    {
        SetStatus(L"Cancelling...");
        EnableWindow(GetDlgItem(g_dialog, IDCANCEL), FALSE);
        return;
    }
    SaveChoices();
    EndDialog(g_dialog, 0);
}

static void OnResult(UINT message, WPARAM complete, const std::wstring &problem)
{
    if (message == WM_APP_CHECKED)
    {
        if (complete && problem.empty())
        {
            if (!g_earlier.empty())
                g_note += L" Your game and saves were copied from " + g_earlier.wstring() +
                          L". You can delete that folder.";
            g_earlier.clear();
            SetStatus(READY + g_note);
            SetState(State::READY);
            return;
        }
        AskForDisc();
        if (!problem.empty())
            SetStatus(problem);
        else if (!g_note.empty())
            SetStatus(ASK + g_note);
    }
    else if (problem.empty())
    {
        wchar_t file[MAX_PATH * 4] = L"";
        GetDlgItemTextW(g_dialog, IDC_FILE, file, std::size(file));
        WriteSetting(L"Disc", file);
        SetStatus(READY);
        SetState(State::READY);
    }
    else
    {
        SetStatus(problem);
        SetState(State::NEEDS_DISC);
    }
}

static INT_PTR CALLBACK DialogProcedure(HWND dialog, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
        g_dialog = dialog;
        RememberLayout();
        SendMessageW(dialog, WM_SETICON, ICON_BIG, (LPARAM)LoadIconW(NULL, IDI_APPLICATION));
        LoadChoices();
        SetDlgItemTextW(dialog, IDC_FILE, ReadSetting(L"Disc").c_str());
        CheckFiles();
        return TRUE;
    case WM_APP_PROGRESS:
        SendDlgItemMessageW(dialog, IDC_PROGRESS, PBM_SETPOS, wParam, 0);
        return TRUE;
    case WM_APP_CHECKED:
    case WM_APP_IMPORTED:
    {
        const std::unique_ptr<std::wstring> problem((std::wstring *)lParam);
        OnResult(message, wParam, *problem);
        return TRUE;
    }
    case WM_APP_GAME_ENDED:
        SetStatus(wParam ? L"The game stopped with an error. mm3.log in the game folder says how far it got." : READY);
        SetState(State::READY);
        return TRUE;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_BROWSE: Browse(); return TRUE;
        case IDC_PLAY: Play(); return TRUE;
        case IDC_FOLDER: ShellExecuteW(dialog, L"open", g_folder.c_str(), NULL, NULL, SW_SHOWNORMAL); return TRUE;
        case IDCANCEL: Close(); return TRUE;
        case IDC_MODE:
            if (HIWORD(wParam) == CBN_SELCHANGE)
            {
                ListResolutions();
                EnableWindow(GetDlgItem(dialog, IDC_RESOLUTION), Selected(IDC_MODE) != MODE_BORDERLESS);
            }
            return TRUE;
        case IDC_RESOLUTION:
            if (HIWORD(wParam) == CBN_SELCHANGE)
            {
                (Selected(IDC_MODE) == MODE_WINDOW ? g_windowSize : g_screenSize) = SelectedSize();
            }
            return TRUE;
        }
        break;
    }
    return FALSE;
}

/* -- folders -- */

static bool CanWriteTo(const fs::path &folder)
{
    CreateDirectoryW(folder.c_str(), NULL);
    HANDLE file = CreateFileW((folder / L"write.tmp").c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                              FILE_FLAG_DELETE_ON_CLOSE, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    CloseHandle(file);
    return true;
}

static bool HasGame(const fs::path &folder)
{
    std::error_code error;
    return fs::exists(folder / L"micro.eng", error);
}

/* The folder of the game that was played last. ddraw.dll writes it there (windows/display/registry.cpp). */
static fs::path LastPlayed()
{
    wchar_t folder[MAX_PATH];
    DWORD size = sizeof(folder);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Toolbox Design\\Micro Machines V3", L"Path", RRF_RT_REG_SZ, NULL,
                     folder, &size))
        return {};
    std::wstring path = folder;
    while (!path.empty() && (path.back() == L'\\' || path.back() == L'/'))
        path.pop_back();
    return path;
}

static void ChooseFolders(const fs::path &launcher, const fs::path &local)
{
    g_parts = launcher / L"files";
    g_folder = launcher / L"game";
    if (!CanWriteTo(g_folder))
    {
        g_folder = local;
        CreateDirectoryW(g_folder.c_str(), NULL);
        g_note = L" The launcher's folder can't be written to, so the game is kept in " + local.wstring() + L".";
    }
    if (HasGame(g_folder))
        return;
    for (const fs::path &earlier : {LastPlayed(), local})
    {
        std::error_code error;
        /* launcher.ini shows that the folder holds a game that a launcher put there, and nothing else. */
        if (!earlier.empty() && HasGame(earlier) && fs::exists(earlier / L"launcher.ini", error) &&
            !fs::equivalent(earlier, g_folder, error))
        {
            g_earlier = earlier;
            return;
        }
    }
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, LPWSTR, int)
{
    /* Two launchers would write the same folder. */
    CreateMutexW(NULL, FALSE, L"MiniatureRacersLauncher");
    if (GetLastError() == ERROR_ALREADY_EXISTS)
    {
        if (HWND other = FindWindowW(NULL, TITLE))
            SetForegroundWindow(other);
        return 0;
    }
    std::wstring self(32768, 0);
    self.resize(GetModuleFileNameW(NULL, self.data(), self.size()));
    PWSTR local = NULL;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, NULL, &local)))
        return 1;
    ChooseFolders(fs::path(self).parent_path(), fs::path(local) / TITLE);
    CoTaskMemFree(local);

    HRSRC list = FindResourceW(instance, MAKEINTRESOURCEW(IDR_FILES), (LPCWSTR)RT_RCDATA);
    g_files = importer::ReadFileList(
        {(const char *)LockResource(LoadResource(instance, list)), SizeofResource(instance, list)});

    const INITCOMMONCONTROLSEX controls = {sizeof(controls), ICC_PROGRESS_CLASS | ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&controls);
    DialogBoxParamW(instance, MAKEINTRESOURCEW(IDD_LAUNCHER), NULL, DialogProcedure, 0);
    if (g_worker.joinable())
        g_worker.join();
    return 0;
}
