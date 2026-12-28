/* pause.c - the pause screen of a race, opened with Escape.

   The original has a pause on the P key, which stops the race and says PAUSED. Escape left the race at
   once. Here both open the same screen, where the player goes on or leaves for the main menu. It is
   made of the race's own letters and boxes, and stops the race in the way that the original does.
   A network game can't stand still, so Escape leaves it as before. */
#include <string.h>
#include <windows.h>
#include "game.h"
#include "gamemode.h"
#include "geometry.h"
#include "charsel.h"
#include "hud.h"
#include "music.h"
#include "race.h"
#include "racehud.h"
#include "scene.h"
#include "trackobj.h"
#include "debug_local.h"

#define KEY_ESCAPE      0x01            /* DirectInput's numbers */
#define KEY_ENTER       0x1c
#define KEY_ENTER_2     0x9c
#define KEY_UP          0xc8
#define KEY_DOWN        0xd0
#define IS_DOWN(key)    (g_5443f0[key] & 0x80)

#define PAD_UP          4
#define PAD_DOWN        8
#define PAD_SELECT      0x40
#define PADS            8
#define MODE_NETWORK    4               /* gameState_t.mode */
#define TYPE_SPLIT      9               /* gameState_t.gameType: two players share a keyboard or pad */

/* what is held down */
#define UP              1
#define DOWN            2
#define CHOOSE          4
#define ESCAPE          8

enum { CONTINUE, MAIN_MENU, CHOICES };

#define BOX_WIDTH       160             /* two of them side by side */
#define BOX_HEIGHT      140
#define TITLE_AT        16              /* from the top of the box */
#define FIRST_AT        64
#define NEXT_AT         32
#define MARK_HEIGHT     28
#define MARK_MARGIN     6
#define MARK_RED        16              /* the blue of the menus' buttons */
#define MARK_GREEN      32
#define MARK_BLUE       176

static struct
{
    int         held;
    int         choice;
    int         cheating;               /* well into the buttons of a cheat */
    int         chosen;                 /* but the key is still down */
    icon_t      *mark[2];
} g_pause;

/* -- the keys -- */

static int Held(void)
{
    int held = 0;
    int buttons = 0;
    int i;

    /* the first is the keyboard, whose keys mean something else when two players share it */
    for (i = g_game->gameType == TYPE_SPLIT; i < PADS; i++)
        buttons |= g_520090[i];
    if (g_pause.cheating)
        buttons = 0;
    if (IS_DOWN(KEY_UP) || buttons & PAD_UP)
        held |= UP;
    if (IS_DOWN(KEY_DOWN) || buttons & PAD_DOWN)
        held |= DOWN;
    if (IS_DOWN(KEY_ENTER) || IS_DOWN(KEY_ENTER_2) || buttons & PAD_SELECT)
        held |= CHOOSE;
    if (IS_DOWN(KEY_ESCAPE))
        held |= ESCAPE;
    return held;
}

/* -- the picture -- */

/* Each track has its own 256 colours. Gives the one nearest to that of the mark. */
static u16 MarkColour(void)
{
    int nearest = 0;
    int least = 0x7fffffff;
    int i;

    for (i = 0; i < 256; i++)
    {
        RGBQUAD *colour = &g_levelData.palette[i];
        int red = colour->rgbRed - MARK_RED;
        int green = colour->rgbGreen - MARK_GREEN;
        int blue = colour->rgbBlue - MARK_BLUE;
        int distance = red * red + green * green + blue * blue;

        if (distance < least)
        {
            least = distance;
            nearest = i;
        }
    }
    return (u16)nearest;
}

static void Draw(void)
{
    static char *const names[CHOICES] = { "CONTINUE", "MAIN MENU" };
    screenPoint_t position;
    int left = g_4734d8 / 2 - BOX_WIDTH;
    int top = (g_4734dc - BOX_HEIGHT) / 2;
    u16 colour = MarkColour();
    int i;

    sub_420c50();
    sub_420bd0("PAUSED", top + TITLE_AT, -1);
    for (i = 0; i < CHOICES; i++)
        sub_420bd0(names[i], top + FIRST_AT + i * NEXT_AT, -1);

    /* The newest is drawn first, so what lies behind comes last. */
    position.y = (s16)(top + FIRST_AT + g_pause.choice * NEXT_AT - MARK_MARGIN);
    for (i = 0; i < 2; i++)
    {
        position.x = (s16)(left + i * BOX_WIDTH);
        g_pause.mark[i] = sub_420d40(colour, &position, ICON_VISIBLE, BOX_WIDTH, MARK_HEIGHT);
    }
    position.x = (s16)left;
    position.y = (s16)top;
    g_race.unk_144 = sub_420d40(0, &position, ICON_VISIBLE, BOX_WIDTH, BOX_HEIGHT);
    position.x += BOX_WIDTH;
    g_race.unk_148 = sub_420d40(0, &position, ICON_VISIBLE, BOX_WIDTH, BOX_HEIGHT);
}

static void Free(icon_t **icon)
{
    if (*icon)
        sub_420eb0(*icon);
    *icon = NULL;
}

static void Clear(void)
{
    sub_420c50();
    Free(&g_pause.mark[0]);
    Free(&g_pause.mark[1]);
    Free(&g_race.unk_144);
    Free(&g_race.unk_148);
}

/* -- the race -- */

/* What Escape did in the original. The menus then ask in most kinds of race whether to race again. */
static void LeaveRace(void)
{
    g_race.unk_10c = 1;
    g_race.unk_110 = 1;
    g_471de0 = 0;
    g_race.unk_dc = 1;
}

/* The race is gone, and its icons and sounds with it. */
void PauseForget(void)
{
    memset(&g_pause, 0, sizeof(g_pause));
    g_4734d4 = 0;
    g_race.unk_11c = 0;
    g_race.unk_124 = 0;
    StateHoldSound(HOLD_PAUSE, 0, 0);
}

/* The debug menu loads a state while its Enter key is still down. That key is not for this screen. */
void PauseLoaded(void)
{
    g_pause.held = ~0;
}

static void Close(void)
{
    Clear();
    g_4734d4 = 0;
    g_race.unk_11c = 0;
    g_race.unk_124 = 0;
    StateHoldSound(HOLD_PAUSE, 0, 1);
    sub_45f340(g_race.track);
}

static void Leave(void)
{
    Clear();
    PauseForget();
    LeaveRace();
    g_race.unk_130 = 1;                 /* go straight to the main menu, as after the demo */
}

/* Escape during a race, called by the keyboard reader. A race that can stand still gets the pause
   screen instead, from sub_448ad0. */
void sub_404d40(s32 toMenu)
{
    s32 i;

    if (g_game->mode != MODE_NETWORK)
    {
        if (g_race.unk_130)
            LeaveRace();
        return;
    }
    sub_422e50();
    if (toMenu)
    {
        g_race.unk_10c = 1;
        g_race.unk_dc = 1;
        for (i = 0; i < g_game->unk_9c; i++)
            sub_409340(&g_game->characters[i]);
        g_game->unk_9c = 0;
        g_4734f0 = MODE_FRONTEND;
    }
    else if (g_4734f0 == MODE_RACE)
    {
        g_race.unk_10c = 1;
        g_race.unk_110 = 1;
        g_471de0 = 0;
    }
    else
    {
        memcpy(g_levelData.palette, g_levelData.epal[9], 0x3d4);
        g_58f868 = 1;
        g_471ddc = 5;
        sub_404e50(1);
        g_race.unk_dc = 0;
    }
}

/* Every frame of a race, before the cars move */
void sub_448ad0(void)
{
    int held;

    sub_450fd0(g_game->gameType == TYPE_SPLIT);
    if (g_race.unk_11c)
    {
        /* The cheats are entered on this screen. Some have the button that chooses, late in the row.
           The keys for up and down also press the pedals, which is what a cheat wants to see. */
        if (g_471e5c != -1 && g_471e58 >= 3)
            g_pause.cheating = 1;
        else if (!(sub_450eb0() & PAD_SELECT))
            g_pause.cheating = 0;
        sub_448990(sub_450eb0() & ~(PAD_UP | PAD_DOWN));
    }
    if (g_race.unk_130 && (sub_4512c0() || (sub_450eb0() & 0x7fff)))
        g_race.unk_dc = g_race.unk_10c = 1;
    if (g_race.unk_130 || g_race.unk_11c)
        return;
    held = Held();
    if (held & ESCAPE && !(g_pause.held & ESCAPE))
        g_4734d4 = 1;
    g_pause.held = held;
    if (g_4734d4)
        g_race.unk_11c = 1;             /* stops the race from this frame on */
}

/* Every frame of the pause, instead of moving the cars */
void sub_448b30(void)
{
    int held = Held();
    int pressed = held & ~g_pause.held;

    if (!g_race.unk_124)
    {
        g_race.unk_124 = 1;
        g_pause.choice = CONTINUE;
        g_pause.chosen = 0;
        StateHoldSound(HOLD_PAUSE, 1, 1);
        sub_45f020();
        Draw();
        pressed = 0;                    /* the player may still accelerate */
    }
    g_pause.held = held;
    if (g_pause.chosen)
    {
        /* Wait until the key is up: the car would fire with it, and the menus take it for theirs. */
        if (held & CHOOSE)
            return;
        if (g_pause.choice == MAIN_MENU)
            Leave();
        else
            Close();
        return;
    }
    if (pressed & (UP | DOWN))
    {
        g_pause.choice = (g_pause.choice + (pressed & UP ? CHOICES - 1 : 1)) % CHOICES;
        Clear();
        Draw();
    }
    if (pressed & CHOOSE)
        g_pause.chosen = 1;
    else if (pressed & ESCAPE || !g_4734d4)
        Close();
}
