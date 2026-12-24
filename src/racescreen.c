/* racescreen.c -- screens between the races of a challenge */

#include <stdio.h>

#include "challenge.h"
#include "chalresult.h"
#include "collection.h"
#include "draw2d.h"
#include "game.h"
#include "loader.h"
#include "menu.h"
#include "menustate.h"
#include "option.h"
#include "racescreen.h"
#include "table.h"
#include "text.h"
#include "tween.h"
#include "video.h"
#include "standings.h"

// GLOBAL: 0x00473a28
char *g_473a28[8] = { "1ST", "2ND", "3RD", "4TH", "5TH", "6TH", "7TH", "8TH" };

/* A life lost. */
// FUNCTION: 0x0041a220
void sub_41a220(s32 screen, s16 x, s16 y)
{
    s16 shift = g_menuState.common.screen != 8 ? x : 0;
    s16 slide = sub_458060(g_menuState.racescreen.unk_6bc);
    s32 ready;

    sub_414e60(&ready);
    if (g_menuState.racescreen.unk_1a90 < 38)
    {
        g_menuState.racescreen.unk_1a90++;
        if (g_menuState.racescreen.unk_1a90 == 25)
            sub_458210(&g_menuState.racescreen.unk_6bc, TWEEN_SLOW_IN, 12, 0, 0, 320, 1);
    }
    else if (g_menuState.racescreen.unk_1a90 == 38)
    {
        g_menuState.racescreen.unk_1a90++;
        g_game->unk_2976--;
        sub_458210(&g_menuState.racescreen.unk_6bc, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    }
    else if (g_menuState.racescreen.unk_1a90 < 50)
    {
        g_menuState.racescreen.unk_1a90++;
    }
    sub_418680(screen, shift);
    if (sub_458010(g_menuState.common.unk_1a6e))
        sub_40cca0(&g_menuState.challenge.unk_238, y, 0);
    else
        sub_40cca0(&g_menuState.challenge.unk_238, 0, slide);
    if (g_menuState.racescreen.unk_1a90 >= 25 && g_menuState.racescreen.unk_1a90 <= 38 &&
        g_game->unk_2976 == 1)
        sub_40cca0(&g_menuState.challenge.unk_214, 0, slide);
    else
        sub_40cca0(&g_menuState.challenge.unk_214, y, 0);
    if (g_menuState.racescreen.unk_1a90 >= 38 && g_game->unk_2976 == 0)
    {
        sub_43c1b0(&g_levelData.images[13 + g_levelData.groups->first[6]], 0xf3, slide, 0);
    }
    else if (g_menuState.racescreen.unk_1a90 >= 50 && g_game->unk_2976 == 0)
    {
        sub_43c1b0(&g_levelData.images[13 + g_levelData.groups->first[6]], 0xf3, y, 0);
    }
    else
    {
        sprintf(g_menuState.common.text, "%d", g_game->unk_2976);
        sub_40cda0("LIVES\nREMAINING:", &g_menuState.challenge.unk_214, 0xf4);
        sub_40cda0(g_menuState.common.text, &g_menuState.challenge.unk_238, 0xf4);
    }
    sub_40cda0("NUMBER OF LIVES", &g_menuState.challenge.unk_280, 0xf4);
    if (sub_4192e0(0))
    {
        if (g_game->unk_2976 == 0)
            sub_417350(11, 1, 1);
        else
            sub_417350(12, 1, 1);
        sub_458210(&g_menuState.racescreen.unk_6bc, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
    }
}

/* Head to head. */
// FUNCTION: 0x0041a480
void sub_41a480(s32 screen, s16 x, s16 y)
{
    s32 result;

    if (screen == 3)
    {
        sub_40cda0("RACE RESULTS", &g_menuState.challenge.unk_280, 0xf4);
        sub_418680(screen, x);
        if (sub_414ca0())
        {
            sprintf(g_menuState.common.text, "%s %s", g_473a28[0], sub_4097e0(0));
            sub_40cda0(g_menuState.common.text, &g_menuState.challenge.unk_2ec[8], 0xf4);
        }
        sub_40cda0("LOSER:", &g_menuState.challenge.unk_2ec[9], 0xf4);
        sub_40cda0(sub_4097e0(1), &g_menuState.challenge.unk_2ec[17], 0xf4);
        if (sub_414ca0())
            sub_40cda0("WINNER", &g_menuState.challenge.unk_25c, 0xf4);
        if (sub_4192e0(0))
        {
            if (sub_414e60(&result))
                sub_41a570();
            else
                sub_41a5e0();
        }
    }
}

// FUNCTION: 0x0041a570
void sub_41a570(void)
{
    if (sub_45c840(g_game->unk_2974) - 1 <= g_game->unk_2975)
    {
        if (g_game->gameType == 6 || g_game->gameType == 4)
            sub_417350(5, 1, 1);
        else
            sub_417350(6, 1, 1);
    }
    else
    {
        sub_417350(6, 1, 1);
    }
}

// FUNCTION: 0x0041a5e0
void sub_41a5e0(void)
{
    sub_417350(8, 1, 1);
}

/* Time trial. */
/* Not matched yet: the original loads and tests g_race.unk_178 on entry and does nothing with it (7 bytes). */
// STUB: 0x0041a600
void sub_41a600(s32 screen, s16 x, s16 y)
{
    s32 target;
    s32 time;
    s32 result;

    sub_416030(&time, &target);
    sub_418680(screen, x);
    sub_43cbf0(target, g_menuState.common.text);
    sub_40cda0("TARGET TIME:", &g_menuState.challenge.unk_2ec[8], 0xf4);
    sub_40cda0(g_menuState.common.text, &g_menuState.challenge.unk_2ec[16], 0xf4);
    sub_43cbf0(time, g_menuState.common.text);
    sub_40cda0("YOUR TIME:", &g_menuState.challenge.unk_2ec[9], 0xf4);
    if (time >= target || sub_414ca0())
        sub_40cda0(g_menuState.common.text, &g_menuState.challenge.unk_2ec[17], 0xf4);
    if (time < target && time < 0x7fffffff)
    {
        if (sub_414ca0())
            sub_40cda0("A NEW RECORD!", &g_menuState.challenge.unk_25c, 0xf4);
    }
    else
    {
        sub_40cda0("BAD LUCK!", &g_menuState.challenge.unk_25c, 0xf4);
    }
    if (sub_4192e0(0))
    {
        switch (g_game->gameType)
        {
        case 2:
            if (sub_414e60(&result))
                sub_41a570();
            else
                sub_41a5e0();
            break;
        case 3:
        case 11:
            sub_417350(11, 1, 1);
            break;
        }
    }
}

/* Knockout. */
// FUNCTION: 0x0041a760
void sub_41a760(s32 screen, s16 x, s16 y)
{
    s32 i;

    sub_418680(screen, x);
    sub_40cda0("KNOCKOUT\nCHAMPION", &g_menuState.challenge.unk_280, 0xf4);
    sub_40cda0(g_game->characters[g_game->unk_299e].name, &g_menuState.challenge.unk_2c8, 0xf4);
    if (sub_4192e0(0))
    {
        sub_417560();
        if (g_game->playerCount > 4)
        {
            g_game->unk_29a1 = 0;
            for (i = 0; i < 4; i++)
                g_game->unk_2998[i] = 0x80;
        }
        else
        {
            g_game->unk_29a1 = 1;
        }
        g_game->unk_29a2 = 0;
        g_game->unk_299e = 0x80;
        for (i = 0; i < 2; i++)
            (&g_game->unk_299c[0])[i] = 0x80;
    }
}
