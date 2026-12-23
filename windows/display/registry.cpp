/*
 * The game reads the folders of its files from HKEY_LOCAL_MACHINE, which only an administrator can
 * write. Here that key becomes the same one in HKEY_CURRENT_USER, and the folders are always the
 * one that the program runs from. So the folder can be moved, and an original installation keeps
 * its own settings.
 */
#include <string.h>

#include <string>

#include "display.h"

static const char GAME_KEY[] = "Software\\Toolbox Design\\Micro Machines V3";

static LSTATUS WINAPI OpenGameKey(HKEY root, LPCSTR name, DWORD options, REGSAM access, PHKEY key)
{
    if (root == HKEY_LOCAL_MACHINE && name && !_stricmp(name, GAME_KEY))
        root = HKEY_CURRENT_USER;
    return RegOpenKeyExA(root, name, options, access, key);
}

/* The program's folder with a backslash at the end, in letters that the game can use. */
static std::string ProgramFolder()
{
    wchar_t path[MAX_PATH], shortened[MAX_PATH];
    DWORD length = GetModuleFileNameW(NULL, path, MAX_PATH);
    if (length == 0 || length == MAX_PATH)
        return "";
    *(wcsrchr(path, L'\\') + 1) = 0;

    char folder[MAX_PATH];
    BOOL replaced = FALSE;
    if (WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, path, -1, folder, MAX_PATH, NULL, &replaced) && !replaced)
        return folder;
    length = GetShortPathNameW(path, shortened, MAX_PATH);
    if (length == 0 || length >= MAX_PATH)
        return "";
    WideCharToMultiByte(CP_ACP, 0, shortened, -1, folder, MAX_PATH, NULL, NULL);
    return folder;
}

static void WriteFolders()
{
    const std::string folder = ProgramFolder();
    HKEY key;
    if (folder.empty() ||
        RegCreateKeyExA(HKEY_CURRENT_USER, GAME_KEY, 0, NULL, 0, KEY_ALL_ACCESS, NULL, &key, NULL))
        return;
    for (const char *name : {"Path", "Drive"})
        RegSetValueExA(key, name, 0, REG_SZ, (const BYTE *)folder.c_str(), folder.size() + 1);
    RegCloseKey(key);
}

static bool IsNamed(BYTE *base, const IMAGE_THUNK_DATA *entry, const char *name)
{
    if (IS_INTRESOURCE(name))
        return IMAGE_SNAP_BY_ORDINAL(entry->u1.Ordinal) && IMAGE_ORDINAL(entry->u1.Ordinal) == LOWORD(name);
    return !IMAGE_SNAP_BY_ORDINAL(entry->u1.Ordinal) &&
           !strcmp((char *)((IMAGE_IMPORT_BY_NAME *)(base + entry->u1.AddressOfData))->Name, name);
}

void ReplaceImport(const char *library, const char *name, void *replacement)
{
    BYTE *base = (BYTE *)GetModuleHandleA(NULL);
    auto *headers = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    const IMAGE_DATA_DIRECTORY &imports = headers->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!imports.VirtualAddress)
        return;
    for (auto *entry = (IMAGE_IMPORT_DESCRIPTOR *)(base + imports.VirtualAddress); entry->Name; entry++)
    {
        if (_stricmp((char *)base + entry->Name, library) || !entry->OriginalFirstThunk)
            continue;
        auto *names = (IMAGE_THUNK_DATA *)(base + entry->OriginalFirstThunk);
        auto *addresses = (IMAGE_THUNK_DATA *)(base + entry->FirstThunk);
        for (; names->u1.AddressOfData; names++, addresses++)
        {
            if (!IsNamed(base, names, name))
                continue;
            DWORD protection;
            VirtualProtect(addresses, sizeof(*addresses), PAGE_READWRITE, &protection);
            addresses->u1.Function = (DWORD_PTR)replacement;
            VirtualProtect(addresses, sizeof(*addresses), protection, &protection);
        }
    }
}

void RedirectRegistry()
{
    WriteFolders();
    ReplaceImport("advapi32.dll", "RegOpenKeyExA", (void *)OpenGameKey);
}
