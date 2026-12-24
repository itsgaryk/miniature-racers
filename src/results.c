/* results.c -- the results screen */

#include <stdio.h>
#include <string.h>

#include "game.h"
#include "challenge.h"
#include "chalresult.h"
#include "collection.h"
#include "draw2d.h"
#include "loader.h"
#include "menustate.h"
#include "option.h"
#include "postrace.h"
#include "race.h"
#include "racescreen.h"
#include "results.h"
#include "sound.h"
#include "table.h"
#include "text.h"
#include "tween.h"
#include "video.h"
#include "standings.h"

// GLOBAL: 0x0046db60
spriteDef_t g_46db60 = { 149, 13, { 32, 32, 32 }, 1, 0 };

// GLOBAL: 0x00592e18
s32 g_592e18;
// GLOBAL: 0x00592e20
s32 g_592e20;

// FUNCTION: 0x0041a830
void sub_41a830(s32 screen, s16 x, s16 y)
{
    s32 result;

    if (screen == 3)
    {
        sub_40cda0("RACE RESULTS", &g_menuState.results.unk_280.title[0], 0xf4);
    }
    else if (g_game->gameType != 6 && g_game->gameType != 4)
    {
        sub_40cda0("CURRENT STANDINGS", &g_menuState.results.unk_280.title[0], 0xf4);
    }
    else
    {
        sprintf(g_menuState.common.text, "1ST TO %d WINS", sub_45ccb0(g_game->unk_2974));
        sub_40cda0(g_menuState.common.text, &g_menuState.results.unk_280.title[0], 0xf4);
    }
    sub_418680(screen, x);
    sub_41aa40(g_menuState.results.unk_280.drivers, screen, y);
    if (!sub_4192e0(0))
        return;
    if (screen == 3)
    {
        switch (g_game->gameType)
        {
        case 0:
            if (sub_414e60(&result))
                sub_41a570();
            else
                sub_41a5e0();
            break;
        case 7:
            sub_417350(7, 0, 1);
            break;
        default:
            sub_417350(4, 1, 0);
            break;
        }
    }
    else if (g_game->gameType != 6 && g_game->gameType != 4)
    {
        sub_417350(0xb, 1, 1);
    }
    else if ((g_race.unk_134 && sub_45ccb0(g_game->unk_2974) <=
                              (u16)g_game->teamWins[g_game->players[0].character >> 1]) ||
             (!g_race.unk_134 && (u16)g_game->characters[g_game->players[0].character].wins >=
                               sub_45ccb0(g_game->unk_2974)))
    {
        sub_417560();
    }
    else
    {
        g_game->unk_2975++;
        if (g_game->unk_2975 >= sub_45c840(g_game->unk_2974))
            g_game->unk_2975 = 0;
        sub_417350(0xc, 1, 1);
    }
}

// FUNCTION: 0x0041aa40
void sub_41aa40(textBox_t (*boxes)[8], s32 screen, s16 x)
{
    s32 count;
    s32 i;

    if (g_race.unk_134)
        count = (s8)(g_game->playerCount / 2);
    else if (!g_game->gameType)
        count = g_race.carCount;
    else
        count = g_game->playerCount;
    for (i = 0; i < count; i++)
        sub_41aab0(boxes, i, screen, x);
}

/* Not matched yet: base and index registers swapped in the slots[] accesses, and the
   last case of the final switch reloads g_game (6 bytes longer). */
// STUB: 0x0041aab0
void sub_41aab0(textBox_t (*boxes)[8], s32 i, s32 screen, s16 x)
{
    s32 show;
    s32 highlight;
    s32 winner;
    s32 team;
    s32 slot;
    s32 value;

    if (g_menuState.common.screen == 4 || screen == 5 || i > 0 || sub_414ca0())
        show = 1;
    else
        show = 0;
    slot = i;
    highlight = 0;
    g_menuState.common.text[0] = 0;
    if (g_race.unk_134)
    {
        slot = i * 2;
        team = g_game->players[slot].character >> 1;
        if (screen == 3)
        {
            if (show)
            {
                if (g_game->gameType != 6)
                    sprintf(g_menuState.common.text, "PTS %d",
                            g_menuState.results.unk_280.points[i]);
                highlight = g_menuState.results.unk_280.points[i] == 0;
            }
            value = g_game->players[slot].unk_8;
        }
        else
        {
            if (show)
            {
                if (g_game->gameType == 6)
                    sprintf(g_menuState.common.text, "WINS %d ", (u16)g_game->teamWins[team]);
                else
                    sprintf(g_menuState.common.text, "PTS %d", (u16)g_game->teamWins[team]);
            }
            value = (u16)g_game->teamWins[team];
        }
    }
    else if (screen == 3)
    {
        winner = 0;
        switch (g_game->gameType)
        {
        default:
            if (g_game->unk_6b == 1)
                sub_43cbf0(g_game->players[i].unk_0, g_menuState.common.text);
            else
                sub_43cbf0(g_game->players[i].unk_4, g_menuState.common.text);
            break;
        case 5:
            sprintf(g_menuState.common.text, "PTS %d", g_menuState.results.unk_280.points[i]);
            break;
        case 1:
        case 6:
        case 7:
            break;
        }
        value = g_game->players[i].unk_8;
        switch (g_game->gameType)
        {
        default:
            highlight = g_menuState.results.unk_280.points[i] == 0;
            break;
        case 0:
        case 1:
        case 2:
            if (sub_45c840(g_game->unk_2974) - g_game->unk_2975 == 1)
                highlight = i >= 1;
            else
                highlight = i >= 2;
            winner = g_game->players[i].unk_9 == 0;
            break;
        }
        if (winner)
            sub_43c3b0(&g_46db60, 0xf5, x + 4, i * 14 - 47);
    }
    else
    {
        switch (g_game->gameType)
        {
        default:
            value = i;
            break;
        case 3:
        case 5:
        case 11:
            value = (u16)g_game->characters[g_game->players[i].character].points;
            sprintf(g_menuState.common.text, "PTS %d", value);
            break;
        case 4:
        case 6:
            value = (u16)g_game->characters[g_game->players[i].character].wins;
            sprintf(g_menuState.common.text, "WINS %d ", value);
            break;
        }
    }
    if (highlight)
    {
        sub_40cbe0(&boxes[0][i], 0, 0x80, 0x80, 0, 0x1000);
        sub_40cbe0(&boxes[1][i], 0, 0x80, 0x80, 0, 0x1000);
        sub_40cbe0(&boxes[2][i], 0, 0x80, 0x80, 0, 0x1000);
    }
    else
    {
        sub_40cbe0(&boxes[0][i], 0x80, 0x80, 0x80, 0, 0x1000);
        sub_40cbe0(&boxes[1][i], 0x80, 0x80, 0x80, 0, 0x1000);
        sub_40cbe0(&boxes[2][i], 0x80, 0x80, 0x80, 0, 0x1000);
    }
    if (screen != 3 || g_menuState.common.screen != 4)
        g_menuState.results.unk_1a70[i] = value;
    if (show)
    {
        if ((screen != 3 || g_menuState.common.screen != 4) && i > 0 &&
            g_menuState.results.unk_1a70[i - 1] == g_menuState.results.unk_1a70[i])
            sub_40cda0(" = ", &boxes[0][i], 0xf4);
        else
            sub_40cda0(g_473a28[i], &boxes[0][i], 0xf4);
        sub_40cda0(sub_4097e0(slot), &boxes[1][i], 0xf4);
        sub_40cda0(g_menuState.common.text, &boxes[2][i], 0xf4);
    }
}

// FUNCTION: 0x0041af70
void sub_41af70(s32 screen, s16 x, s16 y)
{
    s32 offset;
    s32 i;
    s32 v;
    s32 mode;
    s16 top;

    offset = sub_458060(g_menuState.results.unk_280.offsetTween);
    switch (g_menuState.results.unk_280.state)
    {
    case 0:
        if (!sub_458010(g_menuState.common.unk_1a6d) && !sub_458010(g_menuState.common.unk_1a6e))
        {
            g_menuState.results.unk_280.state = 1;
            sub_458210(&g_menuState.results.unk_280.offsetTween, 3, 0xc, 0, 0, 0x140, 1);
        }
        break;
    case 1:
        if (!sub_458010(g_menuState.results.unk_280.offsetTween))
        {
            g_menuState.results.unk_280.state = 2;
            g_menuState.results.unk_280.wait = 0;
        }
        break;
    case 2:
        if (g_menuState.results.unk_280.wait > 0)
        {
            g_menuState.results.unk_280.wait--;
        }
        else if (g_menuState.results.unk_280.points[g_menuState.results.unk_280.row])
        {
            sub_41b230(g_menuState.results.unk_280.row, 1);
            g_menuState.results.unk_280.wait = 1;
            g_menuState.results.unk_280.points[g_menuState.results.unk_280.row]--;
        }
        else
        {
            sub_458210(&g_menuState.results.unk_280.pointTween, 3, 0xc, 0, 0, 0x140, 1);
            g_menuState.results.unk_280.state = 3;
        }
        break;
    case 3:
        if (!sub_458010(g_menuState.results.unk_280.pointTween))
        {
            g_menuState.results.unk_280.row--;
            if (g_menuState.results.unk_280.row < 0)
            {
                sub_417350(5, 0, 0);
                sub_416780();
                sub_458210(&g_menuState.common.unk_1a6e, 0, 1, 0, 0, 0, 1);
                sub_41aa40(g_menuState.results.unk_280.drivers, 5, y);
                return;
            }
            sub_458210(&g_menuState.results.unk_280.pointTween, 0, 1, 0, 0, 0, 1);
            g_menuState.results.unk_280.state = 1;
        }
        break;
    }
    if (screen == 3 && ((mode = g_game->gameType) == 1 || (mode >= 6 && mode <= 7)))
        top = y + 0x10;
    else
        top = y;
    for (i = 0; i < g_race.carCount; i++)
    {
        if (i > g_menuState.results.unk_280.row)
            v = offset;
        else if (i == g_menuState.results.unk_280.row)
            v = sub_458060(g_menuState.results.unk_280.pointTween);
        else
            v = 0;
        sub_40cca0(&g_menuState.results.unk_280.totals[0][i], x, v);
        sub_40cca0(&g_menuState.results.unk_280.totals[1][i], x, v);
        sub_40cca0(&g_menuState.results.unk_280.totals[2][i], x, v);
        sub_40cca0(&g_menuState.results.unk_280.drivers[0][i], top, 0);
        sub_40cca0(&g_menuState.results.unk_280.drivers[1][i], top, 0);
        sub_40cca0(&g_menuState.results.unk_280.drivers[2][i], top, 0);
    }
    sub_41aa40(g_menuState.results.unk_280.totals, 3, x);
    sub_4160b0();
    sub_41aa40(g_menuState.results.unk_280.drivers, 5, top);
    sub_415af0(0);
}

// FUNCTION: 0x0041b230
void sub_41b230(s32 i, s16 points)
{
    if (g_race.unk_134)
    {
        g_game->teamWins[g_game->players[i * 2].character >> 1] += points;
    }
    else
    {
        switch (g_game->gameType)
        {
        case 3:
        case 5:
        case 9:
            g_game->characters[g_game->players[i].character].points += points;
            break;
        case 4:
        case 6:
            g_game->characters[g_game->players[i].character].wins += points;
            break;
        }
    }
    switch (g_game->gameType)
    {
    case 4:
    case 6:
        sub_41d070(0x3c, 0, 0, 0x7f, 0);
        break;
    default:
        sub_41d070(0x3d, 0, 0, 0x7f, 0);
        break;
    }
}

/* Set while the race that just ended cannot enter the record tables. */
static __inline u8 noRecords(void)
{
    u8 off;

    if (g_race.unk_178 || g_race.unk_174 || g_race.unk_184)
        off = 1;
    else
        off = 0;
    return off;
}

/* Records the times of the race that just ended. */
// FUNCTION: 0x0041b320
void sub_41b320(void)
{
    s32 i;

    if (!noRecords())
    {
        switch (g_game->gameType)
        {
        case 2:
        case 3:
        case 4:
            for (i = 0; i < g_game->playerCount; i++)
            {
                switch (g_game->unk_6b)
                {
                case 1:
                    if (g_game->characters[g_game->players[i].character].times[0][g_game->unk_72] >
                        g_game->players[i].unk_0)
                    {
                        g_game->characters[g_game->players[i].character].times[0][g_game->unk_72] =
                            g_game->players[i].unk_0;
                        g_game->characters[g_game->players[i].character].unk_2bc[g_game->unk_72] =
                            sub_41b760();
                        if (g_game->records[g_game->unk_72][0].time > g_game->players[i].unk_0)
                        {
                            g_game->records[g_game->unk_72][0].time = g_game->players[i].unk_0;
                            strcpy(g_game->records[g_game->unk_72][0].name, sub_4097e0(i));
                        }
                    }
                    break;
                case 3:
                    if (g_game->characters[g_game->players[i].character].times[1][g_game->unk_72] >
                        g_game->players[i].unk_4)
                    {
                        g_game->characters[g_game->players[i].character].times[1][g_game->unk_72] =
                            g_game->players[i].unk_4;
                        g_game->characters[g_game->players[i].character].unk_2e7[g_game->unk_72] =
                            sub_41b760();
                        if (g_game->records[g_game->unk_72][1].time > g_game->players[i].unk_4)
                        {
                            g_game->records[g_game->unk_72][1].time = g_game->players[i].unk_4;
                            strcpy(g_game->records[g_game->unk_72][1].name, sub_4097e0(i));
                        }
                    }
                    break;
                }
            }
            break;
        case 11:
            switch (g_game->unk_6b)
            {
            case 1:
                if (g_game->characters[g_game->players[0].character].times[2][g_game->unk_72] >
                    g_game->players[0].unk_0)
                {
                    g_game->characters[g_game->players[0].character].times[2][g_game->unk_72] =
                        g_game->players[0].unk_0;
                    g_game->characters[g_game->players[0].character].unk_312[g_game->unk_72] =
                        sub_41b760();
                    if (g_game->records[g_game->unk_72][2].time > g_game->players[0].unk_0)
                    {
                        g_game->records[g_game->unk_72][2].time = g_game->players[0].unk_0;
                        strcpy(g_game->records[g_game->unk_72][2].name, sub_4097e0(0));
                    }
                }
                break;
            case 3:
                if (g_game->characters[g_game->players[0].character].times[3][g_game->unk_72] >
                    g_game->players[0].unk_4)
                {
                    g_game->characters[g_game->players[0].character].times[3][g_game->unk_72] =
                        g_game->players[0].unk_4;
                    g_game->characters[g_game->players[0].character].unk_33d[g_game->unk_72] =
                        sub_41b760();
                    if (g_game->records[g_game->unk_72][3].time > g_game->players[0].unk_4)
                    {
                        g_game->records[g_game->unk_72][3].time = g_game->players[0].unk_4;
                        strcpy(g_game->records[g_game->unk_72][3].name, sub_4097e0(0));
                    }
                }
                break;
            }
            break;
        }
    }
    g_race.unk_3d4 = g_592e20;
    g_race.unk_3d0 = g_592e18;
    sub_41c470();
    sub_41c800();
    sub_414de0();
    sub_43cb00();
}

// FUNCTION: 0x0041b760
u8 sub_41b760(void)
{
    return (g_race.unk_17c != 0) | (g_539d80[0] << 3);
}
