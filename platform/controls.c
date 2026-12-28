/* controls.c - the keys of the players, in place of the original's.

   The original has no arrow keys in a race: its first player steers with X and C, accelerates with
   Caps Lock, brakes with Left Shift, fires with A and jumps with the key beside Left Shift. The game
   never stores keys, only the buttons of joysticks, so these apply to everybody at once.

   The second player's keys are still those of the original (g_472bb8), and so are Enter and Escape.
   The arrow keys keep their place in the menus: a key can stand for several buttons. */
#include <dinput.h>
#include "gamemode.h"
#include "geometry.h"
#include "option.h"
#include "scene.h"
#include "text.h"
#include "trackobj.h"

#define COUNT(table)    (sizeof(table) / sizeof((table)[0]))

/* The buttons, as the game knows them */
#define LEFT            0x0001
#define RIGHT           0x0002
#define UP              0x0004
#define DOWN            0x0008
#define ACCELERATE      0x0010
#define REVERSE         0x0020
#define WEAPON          0x0040          /* also: choose */
#define JUMP            0x0080          /* also: go back */
#define START           0x0100
#define NAME_CHANGED    0x2000
#define NAME_DONE       0x4000
#define SECOND_KEYBOARD 0x8000

/* When two players share a controller, the first has these four, and always accelerates.
   They cannot jump: Z is only there for the menus. */
#define SHARED_REVERSE  0x0001
#define SHARED_WEAPON   0x0002
#define SHARED_LEFT     0x0004
#define SHARED_RIGHT    0x0008

#define NAME_WIDTH      340
#define NAME_LENGTH     50

typedef struct
{
    u8 key;
    u16 buttons;
} keyButtons_t;

static const keyButtons_t playerKeys[] =
{
    { DIK_LEFT, LEFT },
    { DIK_RIGHT, RIGHT },
    { DIK_UP, UP | ACCELERATE },
    { DIK_DOWN, DOWN | REVERSE },
    { DIK_Z, JUMP },
    { DIK_X, WEAPON }
};

static const keyButtons_t sharedKeys[] =
{
    { DIK_LEFT, SHARED_LEFT },
    { DIK_RIGHT, SHARED_RIGHT },
    { DIK_DOWN, SHARED_REVERSE },
    { DIK_X, SHARED_WEAPON },
    { DIK_Z, JUMP }
};

static int IsDown(int key)
{
    return g_5443f0[key] & 0x80;
}

static s32 ReadKeys(const keyButtons_t *keys, int count)
{
    s32 buttons = 0;
    int i;

    for (i = 0; i < count; i++)
        if (IsDown(keys[i].key))
            buttons |= keys[i].buttons;
    return buttons;
}

/* The buttons from one of the original's rows of keys, without the first few */
static s32 ReadOriginalKeys(const s16 *keys, int first)
{
    s32 buttons = 0;
    int i;

    for (i = first; i < 14; i++)
        if (IsDown(keys[i]))
            buttons |= 1 << i;
    return buttons;
}

/* Returns the buttons that a player holds on the keyboard: 0, 1, or -1 for two who share it. */
s32 sub_450d20(s32 player)
{
    s32 buttons;
    int inMenus = g_4734f0 == MODE_FRONTEND || g_4734f0 == MODE_MENU;

    if (player == -1)
        buttons = ReadKeys(sharedKeys, COUNT(sharedKeys)) | ReadOriginalKeys(g_472bb8[0], 4);
    else if (player == 1)
        buttons = ReadOriginalKeys(g_472bb8[2], 0) | SECOND_KEYBOARD;
    else
        buttons = ReadKeys(playerKeys, COUNT(playerKeys));

    if (inMenus)
    {
        /* Both players can move through the menus with the arrow keys. */
        if (player != -1)
        {
            if (IsDown(DIK_LEFT))
                buttons |= LEFT;
            if (IsDown(DIK_RIGHT))
                buttons |= RIGHT;
        }
        /* A chose in the original's menus, and still does. */
        if (player != 1 && IsDown(DIK_A))
            buttons |= player == -1 ? SHARED_WEAPON : WEAPON;
        if (IsDown(DIK_ESCAPE))
            buttons |= JUMP;
        if (IsDown(DIK_RETURN))
            buttons |= START;
    }
    else if (IsDown(DIK_ESCAPE))
        sub_404d40(0);

    /* The name being typed */
    if (g_473050 != 0)
    {
        if (g_473054 == 2)
        {
            if (g_544574 != g_5444f0)
                buttons |= NAME_CHANGED;
            buttons |= NAME_DONE;
            g_473054 = 0;
            g_473050 = 0;
        }
        if (sub_40cb40(&g_51763c, g_5444f0) > NAME_WIDTH || g_544574 - g_5444f0 >= NAME_LENGTH)
            buttons |= NAME_CHANGED;
    }
    return buttons;
}
