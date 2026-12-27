/* debug.h - what the game offers to the debug menu.

   The menu is in the display layer (windows/display/debug.cpp), which is C++ and compiled by
   another compiler. So this is plain C, and all it needs from the game is the function DebugGame. */
#ifndef DEBUG_H
#define DEBUG_H

#include <windows.h>

enum
{
    DEBUG_WIN_POINT,
    DEBUG_WIN_GAME,
    DEBUG_LAST_LAP,
    DEBUG_FINISH,
    DEBUG_TRACK,                /* choice: a track */
    DEBUG_DRIVE,                /* on or off */
    DEBUG_WEAPON,               /* choice: a weapon */
    DEBUG_UNLOCK,
    DEBUG_COMMANDS
};

#define DEBUG_TEXT      256     /* room for a text, with its end */

/* The game calls none of these itself. All may be called between two frames only. */
typedef struct
{
    /* Why a command can't be used now, or NULL if it can */
    const char *(__cdecl *whyNot)(int command);
    void        (__cdecl *run)(int command, int choice);
    int         (__cdecl *isOn)(int command);
    int         (__cdecl *choiceCount)(int command);
    void        (__cdecl *choiceName)(int command, int choice, char *name);
    /* The choice that fits what the game does now, or -1 */
    int         (__cdecl *choiceNow)(int command);
    /* Lines about the player's car and the track. Returns 0 outside a race. */
    int         (__cdecl *describe)(char *text);
    /* Before every frame */
    void        (__cdecl *beforeFrame)(void);
    /* Silences what plays, and lets it go on. */
    void        (__cdecl *setSound)(int on);

    /* Both return NULL, or what is wrong. The clock is what the game takes for the time. */
    const char *(__cdecl *whyNoState)(void);
    const char *(__cdecl *saveState)(HANDLE file, DWORD clock);
    const char *(__cdecl *loadState)(HANDLE file, DWORD *clock);
} debugGame_t;

typedef const debugGame_t *(__cdecl *debugGameFunction_t)(void);

#endif
