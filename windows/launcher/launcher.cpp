/*
 * The Windows launcher. The player picks their own copy of the game, import.cpp checks and copies
 * it, and Play starts the game in the chosen window mode and resolution.
 *
 * Everything goes to %LOCALAPPDATA%\Miniature Racers, so a new build finds it again: the game's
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

static const wchar_t *const DRAWINGS[] = {L"Full resolution (3D card)", L"Original (640 x 480, enlarged)"};
enum { DRAWING_FULL, DRAWING_ORIGINAL };

struct Size
{
    int width, height;
    bool operator==(const Size &) const = default;
    bool operator<(const Size &other) const
    {
        return std::pair(width, height) < std::pair(other.width, other.height);
    }
};
/* for the window, which has the shape of the game's picture */
static const Size WINDOW_SIZES[] = {{640, 480},   {800, 600},   {1024, 768},  {1280, 960}, {1440, 1080},
                                    {1600, 1200}, {1920, 1440}, {2560, 1920}, {2880, 2160}};

enum class State { CHECKING, NEEDS_DISC, IMPORTING, READY, PLAYING };

static HWND g_dialog;
static State g_state;
static std::thread g_worker;
static std::atomic<bool> g_cancel;
static fs::path g_parts, g_folder;              /* beside the launcher, and the game's */
static std::vector<importer::GameFile> g_files;
static std::vector<Size> g_listed;              /* what the resolution list shows */
static Size g_windowSize = {1280, 960};         /* the choices, kept while another mode shows its own */
static Size g_screenSize;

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
}

/* -- settings -- */

static std::wstring ReadSetting(const wchar_t *name)
{
    std::wstring value(MAX_PATH * 4, 0);
    value.resize(GetPrivateProfileStringW(L"Launcher", name, L"", value.data(), value.size(),
                                          (g_folder / L"launcher.ini").c_str()));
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

static void ShowNote()
{
    const int mode = Selected(IDC_MODE);
    const Size size = SelectedSize();
    const wchar_t *note = L"";
    if (mode == MODE_BORDERLESS)
        note = L"Borderless always uses the screen's own resolution.";
    else if (mode == MODE_FULL_SCREEN && size.width * 3 > size.height * 4)
        note = L"The picture is 4:3, with black bars beside it.";
    SetDlgItemTextW(g_dialog, IDC_NOTE, note);
}

static std::wstring SizeText(Size size)
{
    return std::to_wstring(size.width) + L"x" + std::to_wstring(size.height);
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
    for (const wchar_t *drawing : DRAWINGS)
        SendDlgItemMessageW(g_dialog, IDC_DRAWING, CB_ADDSTRING, 0, (LPARAM)drawing);
    SendDlgItemMessageW(g_dialog, IDC_DRAWING, CB_SETCURSEL,
                        ReadSetting(L"Drawing") == L"original" ? DRAWING_ORIGINAL : DRAWING_FULL, 0);
    g_screenSize = DesktopSize();
    Size size;
    if (swscanf(ReadSetting(L"Window").c_str(), L"%dx%d", &size.width, &size.height) == 2)
        g_windowSize = size;
    if (swscanf(ReadSetting(L"Screen").c_str(), L"%dx%d", &size.width, &size.height) == 2)
        g_screenSize = size;
    ListResolutions();
    ShowNote();
}

static void SaveChoices()
{
    WriteSetting(L"Mode", MODES[Selected(IDC_MODE)].name);
    WriteSetting(L"Window", SizeText(g_windowSize));
    WriteSetting(L"Screen", SizeText(g_screenSize));
    WriteSetting(L"Drawing", Selected(IDC_DRAWING) == DRAWING_ORIGINAL ? L"original" : L"full");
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
                    {IDC_DRAWING, !playing}};
    for (const auto &item : controls)
        EnableWindow(GetDlgItem(g_dialog, item.control), item.enabled);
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
    SetStatus(L"Press Import and choose your English copy of Micro Machines V3: the disc image (.cue, .img, .bin "
              L"or .iso), a zip of it, or any file on the disc itself.");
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
    SetStatus(L"Checking the game's files...");
    SetState(State::CHECKING);
    RunWorker([] {
        bool complete = false;
        const std::wstring problem = Attempt([&] {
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

    const std::wstring program = (g_folder / L"micro.exe").wstring();
    std::wstring command = L"\"" + program + L"\"";
    if (Selected(IDC_DRAWING) == DRAWING_ORIGINAL)
        command += L" -software";       /* any argument makes the game draw by itself */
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
            SetStatus(READY);
            SetState(State::READY);
            return;
        }
        AskForDisc();
        if (!problem.empty())
            SetStatus(problem);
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
                ShowNote();
                EnableWindow(GetDlgItem(dialog, IDC_RESOLUTION), Selected(IDC_MODE) != MODE_BORDERLESS);
            }
            return TRUE;
        case IDC_RESOLUTION:
            if (HIWORD(wParam) == CBN_SELCHANGE)
            {
                (Selected(IDC_MODE) == MODE_WINDOW ? g_windowSize : g_screenSize) = SelectedSize();
                ShowNote();
            }
            return TRUE;
        }
        break;
    }
    return FALSE;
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
    g_parts = fs::path(self).parent_path() / L"files";
    PWSTR local = NULL;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, NULL, &local)))
        return 1;
    g_folder = fs::path(local) / TITLE;
    CoTaskMemFree(local);
    CreateDirectoryW(g_folder.c_str(), NULL);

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
