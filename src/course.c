/* course.c -- choosing a course */

#include <stdio.h>
#include <string.h>

#include "challenge.h"
#include "chalresult.h"
#include "comm.h"
#include "course.h"
#include "ctrlsel.h"
#include "draw2d.h"
#include "frontend.h"
#include "game.h"
#include "loader.h"
#include "menu.h"
#include "music.h"
#include "nameentry.h"
#include "netmsg.h"
#include "option.h"
#include "panel.h"
#include "race.h"
#include "scene.h"
#include "sprite.h"
#include "stats.h"
#include "table.h"
#include "text.h"
#include "titlebar.h"
#include "trackobj.h"
#include "ttresult.h"
#include "tween.h"
#include "video.h"
#include "standings.h"

// GLOBAL: 0x004705c8
s16 g_4705c8[8] = { 24, 48, 72, 112, 136 };
// GLOBAL: 0x004705d8
s16 g_4705d8[8] = { 136, 140, 164, 184, 180 };
// GLOBAL: 0x004705e8
s16 g_4705e8[24] =
{
     24,  48,  72, 112, 136, 160,   0,   0, 704,   0, 256,   0, 160,   0, 112,   0,
    864,   0, 256,   0, 160,   0, 112,   0
};
// GLOBAL: 0x00470618
u8 g_470618 = 0;
// GLOBAL: 0x004706b8
s32 g_4706b8 = 1;

// GLOBAL: 0x00592b0c
char g_592b0c[50];

#define MENU_STATE_SIZE 0x1a98
/* Slides in and draws the pre-race screen; returns nonzero once it has settled.
 */
// FUNCTION: 0x00437f60
s32 sub_437f60(void)
{
    s16 x = sub_458060(g_frontend_51a848);
    s16 y = sub_458060(g_frontend_51a849);
    s32 slide;
    s32 iconX;
    s32 iconY;

    if (!g_race.unk_130 && g_game->gameType == 10)
        return sub_438b40(x, y);

    sub_40cca0(&g_frontend_519c50, y, 0);
    sub_40cca0(&g_frontend_519c74, 0, y);
    sub_40cca0(&g_frontend_519c98, -y, 0);
    sub_40cca0(&g_frontend_519cbc, -y, 0);
    sub_40cca0(&g_frontend_519ce0, y, 0);
    sub_40cca0(&g_frontend_519d04, y, 0);

    switch (g_frontend_51a856)
    {
    case 13:
    case 17:
    case 20:
    case 26:
        sub_43c1b0(g_frontend_519d2c, 0xfe, -100 - x, -60 - (s16)(x / 2));
        break;
    default:
        sub_43c1b0(g_frontend_519d2c, 0xfe, -100 - x, (s16)(x / 2) - 60);
        break;
    }

    if (g_frontend_51a84f)
    {
        slide = sub_458060(g_frontend_51a84c);
        sub_458060(g_frontend_51a84b);
        switch (g_frontend_51a856)
        {
        case 0:
        case 22:
        case 24:
        case 27:
            iconX = g_519b28 - x - 32;
            iconY = (s16)(x / 2) + g_519b29 - 16 + slide;
            break;
        case 20:
        case 26:
            iconX = g_519b28 - x - 32;
            iconY = g_519b29 - (s16)(x / 2) - 16 + slide;
            break;
        default:
            iconX = g_519b28 - 32;
            iconY = g_519b29 - 16 + slide;
            break;
        }
        sub_43c1b0(g_frontend_519d30, 10, iconX, iconY);
    }

    g_519b60 = sub_4551e0();
    if (g_frontend_51a850)
    {
        g_frontend_519c74.alignX = 0;
        sub_43cbd0(g_46c5e0[g_game->unk_72].name, g_519bd2);
        sub_40cda0(g_519bd2, &g_frontend_519c74, 0xfb);
        g_frontend_519c74.alignX = 1;
        if (sub_439810())
            g_frontend_51a850 = 0;
    }
    else
    {
        sub_40cda0("LOADING, PLEASE WAIT...", &g_frontend_519c74, 0xfb);
        if (g_race.unk_130)
        {
            sub_40cda0("DEMO MODE", &g_frontend_519c50, 0xfb);
        }
        else
        {
            if (g_game->gameType != 8)
            {
                sub_4386f0(g_519bd2, 0);
                sub_40cda0(g_519bd2, &g_frontend_519c98, 0xfb);
                sub_4387e0(g_519bd2, 0);
                sub_40cda0(g_519bd2, &g_frontend_519cbc, 0xfb);
                sub_4386f0(g_519bd2, 1);
                sub_40cda0(g_519bd2, &g_frontend_519ce0, 0xfb);
                sub_4387e0(g_519bd2, 1);
                sub_40cda0(g_519bd2, &g_frontend_519d04, 0xfb);
            }
            if (g_game->mode == 4)
            {
                if (g_game->gameType == 6)
                    sprintf(g_519bd2, "%s\n%s TOURNAMENT\n%s: 1ST TO %d WINS", g_592b0c,
                            g_game->unk_6e ? "SPRINT" : "BATTLE", sub_45c990(g_game->unk_2974),
                            sub_45ccb0(g_game->unk_2974));
                else
                    sprintf(g_519bd2, "%s\n%s SINGLE RACE\n", g_592b0c,
                            g_game->unk_6e ? "SPRINT" : "BATTLE");
            }
            else
            {
                switch (g_game->gameType)
                {
                case 0:
                    sprintf(g_519bd2, "CHALLENGE\n%s", sub_45c990(g_game->unk_2974));
                    break;
                case 1:
                    sprintf(g_519bd2, "HEAD-TO-HEAD\n%s", sub_45c990(g_game->unk_2974));
                    break;
                case 2:
                    sub_43cbf0(sub_43cc70(), g_frontend_519c36);
                    sprintf(g_519bd2, "TT CHALLENGE\n%s\n%d LAP TARGET\nTIME:\n%s",
                            sub_45c990(g_game->unk_2974), g_game->unk_6b, g_frontend_519c36);
                    break;
                case 3:
                case 4:
                    if (g_game->unk_6b == 1)
                        sub_43cbf0(g_game->records[g_game->unk_72][0].time, g_frontend_519c36);
                    else
                        sub_43cbf0(g_game->records[g_game->unk_72][1].time, g_frontend_519c36);
                    if (g_game->gameType == 3)
                        sprintf(g_519bd2, "%d PLAYER TT SINGLE RACE\n%d LAP RECORD:\n%s",
                                g_game->playerCount, g_game->unk_6b, g_frontend_519c36);
                    else
                        sprintf(g_519bd2,
                                "%d PLAYER TT TOURNAMENT\n1ST TO %d WINS\n%s\n%d LAP\nRECORD:\n%s",
                                g_game->playerCount, sub_45ccb0(g_game->unk_2974),
                                sub_45c990(g_game->unk_2974), g_game->unk_6b, g_frontend_519c36);
                    break;
                case 5:
                    if (g_game->mode == 2)
                        sprintf(g_519bd2, "%d PLAYER TEAMS SINGLE RACE", g_game->playerCount);
                    else
                        sprintf(g_519bd2, "%d PLAYER SINGLE RACE", g_game->playerCount);
                    break;
                case 6:
                    if (g_game->mode == 2)
                        sprintf(g_519bd2, "%d PLAYER TEAMS TOURNAMENT\n1ST TO %d WINS\n%s",
                                g_game->playerCount, sub_45ccb0(g_game->unk_2974),
                                sub_45c990(g_game->unk_2974));
                    else
                        sprintf(g_519bd2, "%d PLAYER TOURNAMENT\n1ST TO %d WINS\n%s",
                                g_game->playerCount, sub_45ccb0(g_game->unk_2974),
                                sub_45c990(g_game->unk_2974));
                    break;
                case 7:
                    sprintf(g_519bd2, "%d PLAYER KEEPSIES", g_game->playerCount);
                    break;
                case 8:
                    if (g_game->playerCount == 4)
                        strcpy(g_519bd2, "KNOCKOUT SEMI-FINALS");
                    else
                        strcpy(g_519bd2, "KNOCKOUT QUARTER-FINALS");
                    break;
                case 9:
                    sprintf(g_519bd2, "%d PLAYER SHARE", g_game->playerCount);
                    break;
                case 11:
                    if (g_game->unk_6b == 1)
                        sub_43cbf0(g_game->records[g_game->unk_72][2].time, g_frontend_519c36);
                    else
                        sub_43cbf0(g_game->records[g_game->unk_72][3].time, g_frontend_519c36);
                    sprintf(g_519bd2, "TEST DRIVE\n%d LAP RECORD:\n%s", g_game->unk_6b,
                            g_frontend_519c36);
                    break;
                default:
                    g_519bd2[0] = 0;
                    break;
                }
            }
            sub_40cda0(g_519bd2, &g_frontend_519c50, 0xfb);
        }
    }

    if (g_519b60 && !sub_458010(g_frontend_51a84a) && !sub_458010(g_frontend_51a848) &&
        !sub_458010(g_frontend_51a84c) && !sub_458010(g_frontend_51a84b) && !g_frontend_51a850)
        return 1;
    return 0;
}

// FUNCTION: 0x004386f0
void sub_4386f0(char *text, s32 i)
{
    if (g_game->mode == 4)
    {
        *text = 0;
        for (; i < g_race.carCount; i += 2)
            text += sprintf(text, "%s\n\n", sub_4097e0(i));
    }
    else
    {
        if (g_race.unk_134)
        {
            *text = 0;
            for (; i < g_game->playerCount / 2; i += 2)
                text += sprintf(text, "%s\n\n", sub_4097e0(i * 2));
        }
        else
        {
            *text = 0;
            for (; i < g_game->playerCount; i += 2)
                text += sprintf(text, "%s\n\n", sub_4097e0(i));
        }
    }
    text[-1] = 0;
}

// FUNCTION: 0x004387e0
void sub_4387e0(char *text, s32 i)
{
    s32 count;

    if (g_game->mode == 4)
    {
        *text = 0;
        for (; g_race.carCount > i; i += 2)
        {
            if (g_game->gameType == 6)
                text += sprintf(text, "\n%s %d\n", "WINS", g_592630.setup.unk_8[i]);
            else
                text += sprintf(text, "\n%s %d\n", "RANK", g_592630.setup.unk_8[i]);
        }
    }
    else
    {
        if (g_race.unk_134)
            count = g_game->playerCount / 2;
        else
            count = g_game->playerCount;
        *text = 0;
        for (; count > i; i += 2)
        {
            switch (g_game->gameType)
            {
            case 0:
            case 1:
            case 2:
                text += sprintf(text, "\n%s %d\n", "LIVES", g_game->unk_2976);
                break;
            case 3:
                if (g_game->unk_6b == 1)
                    sub_43cbf0(
                        g_game->characters[g_game->players[i].character].times[2][g_game->unk_72],
                        g_frontend_519c36);
                else
                    sub_43cbf0(
                        g_game->characters[g_game->players[i].character].times[3][g_game->unk_72],
                        g_frontend_519c36);
                text += sprintf(text, "\n%s\n", g_frontend_519c36);
                break;
            case 4:
            case 6:
                if (g_game->mode == 2)
                    text += sprintf(text, "\n%s %d\n", "WINS", (u16)g_game->teamWins[i]);
                else
                    text += sprintf(text, "\n%s %d\n", "WINS",
                                    (u16)g_game->characters[g_game->players[i].character].wins);
                break;
            case 5:
            case 9:
                if (g_race.unk_134)
                    text += sprintf(text, "\n%s %d\n", "PTS", (u16)g_game->teamWins[i]);
                else
                    text += sprintf(text, "\n%s %d\n", "PTS",
                                    (u16)g_game->characters[g_game->players[i].character].points);
                break;
            case 7:
                text += sprintf(text, "\n%s (%d)\n", sub_409af0(g_game->unk_76[i]),
                                g_game->characters[g_game->players[i].character]
                                    .carStats[g_game->unk_76[i]]
                                    .unk_0);
                break;
            case 11:
                if (g_game->unk_6b == 1)
                    sub_43cbf0(
                        g_game->characters[g_game->players[i].character].times[2][g_game->unk_72],
                        g_frontend_519c36);
                else
                    sub_43cbf0(
                        g_game->characters[g_game->players[i].character].times[3][g_game->unk_72],
                        g_frontend_519c36);
                text += sprintf(text, "\n%s\n", g_frontend_519c36);
                break;
            }
        }
    }
    text[-1] = 0;
}

/* The menu that drops in over the screen: five entries with a tick against those done. */
// FUNCTION: 0x00438b40
s32 sub_438b40(s16 x, s16 y)
{
    s32 done;
    s32 result = 0;
    u8 bit = 1;
    s32 i;
    u16 buttons;

    switch (g_course_519e7d)
    {
    case 0:
    case 1:
    case 2:
        done = sub_4551e0();
        sub_43c1b0(g_course_519e80, 1, -(g_course_519e80->size.w >> 1),
                   x - (g_course_519e80->size.h >> 1) + 0x10);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        sub_43c1b0(g_frontend_519d28, 2, -(g_frontend_519d28->size.w >> 1),
                   x - (g_frontend_519d28->size.h >> 1));
        if (g_470618 >= 4)
            sub_43c1b0(g_frontend_519d28 + 1, 1, 0x1a - (g_frontend_519d28->size.w >> 1) - g_470618,
                       g_4705e8[g_519b1d] - (g_frontend_519d28->size.h >> 1) + x);
        else
            sub_43c1b0(g_frontend_519d28 + 1, 1, g_470618 - (g_frontend_519d28->size.w >> 1) + 0x12,
                       g_4705e8[g_519b1d] - (g_frontend_519d28->size.h >> 1) + x);
        for (i = 0; i < 5; i++, bit <<= 1)
        {
            if (bit & g_519b1c)
                sub_43c1b0(g_frontend_519d28 + 2, 1, g_4705d8[i] - (g_frontend_519d28->size.w >> 1),
                           g_4705c8[i] - (g_frontend_519d28->size.h >> 1) + x - 4);
        }
        if ((g_course_519e7d == 5 || g_course_519e7d == 6 || g_course_519e7d == 7) && !g_race.unk_dc)
            sub_43c1b0(g_frontend_519d28 + 3, 1, -(g_frontend_519d28[3].size.w >> 1), y + 0x3c);
        break;
    }

    switch (g_course_519e7d)
    {
    case 0:
        if (!sub_458010(g_frontend_51a848) && done)
        {
            sub_45ce60(100);
            g_course_519e7d = 1;
        }
        break;
    case 1:
        if (!sub_45ccc0())
        {
            g_frontend_519d28 = &g_levelData.images[g_levelData.groups->first[12]];
            sub_458210(&g_frontend_51a848, 3, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            g_course_519e7d = 2;
            sub_415460();
        }
        break;
    case 2:
        if (!sub_458010(g_frontend_51a848) && done)
        {
            g_course_519e7d = 3;
            sub_458210(&g_frontend_51a848, 2, 12, 0, 320, 0, 1);
            sub_415440();
        }
        break;
    case 3:
        if (!sub_458010(g_frontend_51a848))
        {
            g_course_519e7e = 0;
            for (i = 0; i < 5; i++)
            {
                if (g_519b1c & (1 << i))
                    g_course_519e7e++;
            }
            g_course_519e7d = 4;
        }
        break;
    case 4:
        buttons = sub_409bb0(sub_451180(0), 5);
        g_470618 = (g_470618 + 1) % 8;
        if (buttons & 0x140)
        {
            if (g_519b1d == 5)
            {
                g_course_519e7d = 6;
                g_race.unk_dc = 1;
                sub_458210(&g_frontend_51a84a, 0, 12, 50, 48, 0, 1);
                sub_458210(&g_frontend_51a849, 3, 12, 50, 0, 320, 1);
                sub_458210(&g_frontend_51a848, 3, 12, 50, 0, 320, 1);
                sub_458210(&g_course_519e7c, 0, 50, 0, 0, 0, 0);
                sub_45eed0(g_46da48 + 2, 0);
            }
            else
            {
                g_course_519e7d = 5;
                g_race.track = g_519b1d + 41;
                sub_458210(&g_frontend_51a849, 0, 1, 0, 0, 0, 1);
            }
            sub_415420();
        }
        if ((buttons & 4) && g_519b1d != 0)
        {
            sub_415400();
            if (g_519b1d == 5 && g_course_519e7e < 5)
                g_519b1d = g_course_519e7e;
            else
                g_519b1d--;
        }
        if ((buttons & 8) && g_519b1d <= g_course_519e7e)
        {
            sub_415400();
            if (g_519b1d == g_course_519e7e)
                g_519b1d = 5;
            else
                g_519b1d++;
        }
        break;
    case 5:
        if (!sub_458010(g_frontend_51a849))
            result = 1;
        break;
    case 6:
        sub_458060(g_course_519e7c);
        if (!sub_458010(g_course_519e7c))
        {
            sub_415460();
            g_course_519e7d = 7;
        }
        break;
    case 7:
        if (!sub_458010(g_frontend_51a849))
            result = 1;
        break;
    }
    return result;
}

// FUNCTION: 0x004390b0
void sub_4390b0(void)
{
    s32 i;

    if (sub_45ccc0())
        sub_45cce0();
    if (g_frontend_51a851)
    {
        if (g_game->gameType == 9)
        {
            g_race.carCount = g_game->playerCount;
            g_race.humanCount = g_race.carCount;
            sub_4098f0();
        }
        for (i = 0; g_race.carCount > i; i++)
        {
            g_game->players[i].unk_0 = 0x7fffffff;
            g_game->players[i].unk_4 = 0x7fffffff;
            g_game->players[i].unk_9 = i;
            g_game->players[i].unk_8 = i + 1;
            if (g_race.unk_134)
                g_game->players[i].character = i;
        }
        sub_414f50();
    }
    sub_414de0();
    g_race.unk_3d4 = g_58fcdc;
    g_race.unk_3d0 = g_58fcd8;
    g_51b610 = g_race.track;
    g_race.unk_108 = g_game->gameType == 10;
}

// FUNCTION: 0x004391b0
void sub_4391b0(s32 event)
{
    g_frontend_51a854 = event;
    switch (event)
    {
    case 19:
        sub_415420();
        sub_458210(&g_frontend_519e78, 0, 12, 0, 128, 0, 1);
        sub_458210(&g_frontend_51a849, 3, 12, 0, 0, 320, 1);
        sub_458210(&g_frontend_51a848, 3, 12, 0, 0, -320, 1);
        g_frontend_51a856 = 20;
        sub_415460();
        break;
    case 20:
        if (g_game->mode != 4 || g_netActive)
        {
            g_519b1e.group = sub_4397e0((g_519b1e.group + 7) % 8);
            g_game->unk_72 = sub_433e20(g_519b1e.group, g_519b1e.course[g_519b1e.group]);
        }
        sub_4351d0();
        sub_435210();
        sub_435290();
        g_58f868 = 1;
        sub_458210(&g_frontend_519e78, 0, 12, 0, 0, 128, 1);
        sub_458210(&g_frontend_51a849, 2, 12, 0, 320, 0, 1);
        sub_458210(&g_frontend_51a848, 2, 12, 0, 320, 0, 1);
        sub_415440();
        g_frontend_51a856 = 13;
        sub_415280("SELECT\nCOURSE", g_46c5e0[g_game->unk_72].buttons);
        break;
    case 21:
        sub_415420();
        sub_458210(&g_frontend_519e78, 0, 12, 0, 128, 0, 1);
        sub_458210(&g_frontend_51a849, 3, 12, 0, 0, 320, 1);
        sub_458210(&g_frontend_51a848, 3, 12, 0, 0, -320, 1);
        g_frontend_51a856 = 22;
        sub_415460();
        break;
    case 22:
        if (g_game->mode != 4 || g_netActive)
        {
            g_519b1e.course[g_519b1e.group] =
                (g_519b1e.course[g_519b1e.group] - 1 + g_519b2a[g_519b1e.group]) %
                g_519b2a[g_519b1e.group];
            g_game->unk_72 = sub_433e20(g_519b1e.group, g_519b1e.course[g_519b1e.group]);
        }
        sub_4351d0();
        sub_435210();
        sub_435290();
        g_58f868 = 1;
        sub_458210(&g_frontend_519e78, 0, 12, 0, 0, 128, 1);
        sub_458210(&g_frontend_51a849, 2, 12, 0, 320, 0, 1);
        sub_458210(&g_frontend_51a848, 2, 12, 0, 320, 0, 1);
        sub_415440();
        g_frontend_51a856 = 14;
        sub_415280("SELECT\nCOURSE", g_46c5e0[g_game->unk_72].buttons);
        break;
    case 23:
        sub_415420();
        sub_458210(&g_frontend_519e78, 0, 12, 0, 128, 0, 1);
        sub_458210(&g_frontend_51a849, 3, 12, 0, 0, 320, 1);
        sub_458210(&g_frontend_51a848, 3, 12, 0, 0, 320, 1);
        g_frontend_51a856 = 24;
        sub_415460();
        break;
    case 24:
        if (g_game->mode != 4 || g_netActive)
        {
            g_519b1e.course[g_519b1e.group] =
                (g_519b1e.course[g_519b1e.group] + 1) % g_519b2a[g_519b1e.group];
            g_game->unk_72 = sub_433e20(g_519b1e.group, g_519b1e.course[g_519b1e.group]);
        }
        sub_4351d0();
        sub_435210();
        sub_435290();
        g_58f868 = 1;
        sub_458210(&g_frontend_519e78, 0, 12, 0, 0, 128, 1);
        sub_458210(&g_frontend_51a849, 2, 12, 0, 320, 0, 1);
        sub_458210(&g_frontend_51a848, 2, 12, 0, -320, 0, 1);
        sub_415440();
        g_frontend_51a856 = 16;
        sub_415280("SELECT\nCOURSE", g_46c5e0[g_game->unk_72].buttons);
        break;
    case 25:
        sub_415420();
        sub_458210(&g_frontend_519e78, 0, 12, 0, 128, 0, 1);
        sub_458210(&g_frontend_51a849, 3, 12, 0, 0, 320, 1);
        sub_458210(&g_frontend_51a848, 3, 12, 0, 0, 320, 1);
        g_frontend_51a856 = 26;
        sub_415460();
        break;
    case 26:
        if (g_game->mode != 4 || g_netActive)
        {
            g_519b1e.group = sub_434160((g_519b1e.group + 1) % 8);
            g_game->unk_72 = sub_433e20(g_519b1e.group, g_519b1e.course[g_519b1e.group]);
        }
        sub_4351d0();
        sub_435210();
        sub_435290();
        g_58f868 = 1;
        sub_458210(&g_frontend_519e78, 0, 12, 0, 0, 128, 1);
        sub_458210(&g_frontend_51a849, 2, 12, 0, 320, 0, 1);
        sub_458210(&g_frontend_51a848, 2, 12, 0, -320, 0, 1);
        sub_415440();
        g_frontend_51a856 = 17;
        sub_415280("SELECT\nCOURSE", g_46c5e0[g_game->unk_72].buttons);
        break;
    case 27:
        sub_415420();
        sub_415460();
        sub_458210(&g_frontend_51a849, 3, 12, 0, 0, 320, 1);
        sub_458210(&g_frontend_519e79, 3, 12, 0, 0, 320, 1);
        if (sub_434ff0() || g_51b610 != g_race.track)
            sub_4557c0(6, 1);
        else
            sub_4557c0(6, 3);
        if (g_51b610 == g_race.track)
            sub_458210(&g_frontend_51a848, 3, 12, 0, 0, 320, 1);
        g_frontend_51a856 = 0;
        break;
    }
}

// FUNCTION: 0x004397e0
s32 sub_4397e0(s32 group)
{
    while (!g_519b2a[group])
        group = (group + 7) % 8;
    return group;
}

// FUNCTION: 0x00439810
s32 sub_439810(void)
{
    u16 pressed = sub_409bb0(sub_450eb0(), 5);
    s16 y = sub_458060(g_frontend_519e79);

    if (!g_frontend_51a84f)
    {
        sub_4352d0();
        sub_458210(&g_frontend_51a84c, 4, 6, 0, -256, 0, 1);
        sub_458210(&g_frontend_51a84b, 2, 6, 0, 0, 0x1000, 1);
    }
    switch (g_frontend_51a854)
    {
    case 12:
        if (!sub_458010(g_frontend_51a848))
        {
            g_frontend_51a854 = 18;
            g_frontend_51a856 = 15;
        }
        break;
    case 13:
        if (g_game->mode != 4 || g_netActive)
        {
            if (pressed & 1)
            {
                sub_415400();
                g_frontend_51a854 = 14;
            }
            if (pressed & 8)
            {
                sub_415400();
                g_frontend_51a854 = 15;
            }
            if (pressed & 2)
            {
                sub_415400();
                g_frontend_51a854 = 16;
            }
            if (pressed & 0x140)
                sub_4391b0(19);
        }
        break;
    case 14:
        if (g_game->mode != 4 || g_netActive)
        {
            if (pressed & 4)
            {
                sub_415400();
                g_frontend_51a854 = 13;
            }
            if (pressed & 2)
            {
                sub_415400();
                g_frontend_51a854 = 15;
            }
            if (pressed & 8)
            {
                sub_415400();
                g_frontend_51a854 = 17;
            }
            if (pressed & 0x140)
                sub_4391b0(21);
        }
        break;
    case 15:
        if (g_game->mode != 4 || g_netActive)
        {
            if (pressed & 1)
            {
                sub_415400();
                g_frontend_51a854 = 14;
            }
            if (pressed & 2)
            {
                sub_415400();
                g_frontend_51a854 = 16;
            }
            if (pressed & 4)
            {
                sub_415400();
                g_frontend_51a854 = 13;
            }
            if (pressed & 8)
            {
                sub_415400();
                g_frontend_51a854 = 17;
            }
            if (pressed & 0x140)
                sub_4391b0(27);
        }
        break;
    case 16:
        if (g_game->mode != 4 || g_netActive)
        {
            if (pressed & 4)
            {
                sub_415400();
                g_frontend_51a854 = 13;
            }
            if (pressed & 1)
            {
                sub_415400();
                g_frontend_51a854 = 15;
            }
            if (pressed & 8)
            {
                sub_415400();
                g_frontend_51a854 = 17;
            }
            if (pressed & 0x140)
                sub_4391b0(23);
        }
        break;
    case 17:
        if (g_game->mode != 4 || g_netActive)
        {
            if (pressed & 1)
            {
                sub_415400();
                g_frontend_51a854 = 14;
            }
            if (pressed & 4)
            {
                sub_415400();
                g_frontend_51a854 = 15;
            }
            if (pressed & 2)
            {
                sub_415400();
                g_frontend_51a854 = 16;
            }
            if (pressed & 0x140)
                sub_4391b0(25);
        }
        break;
    case 18:
        if (g_game->mode == 4)
        {
            if (g_netActive)
            {
                if (sub_423cb0(5000))
                    sub_4391b0(g_frontend_51a856);
                sub_423c20();
            }
        }
        else
        {
            sub_4391b0(g_frontend_51a856);
        }
        break;
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
        if (!sub_458010(g_frontend_51a848))
            g_frontend_51a854 = 18;
        break;
    case 27:
        if (!sub_458010(g_frontend_519e79))
        {
            if (g_51b610 != g_race.track)
            {
                sub_458210(&g_frontend_51a849, 2, 12, 0, 320, 0, 1);
                sub_4557c0(5, 1);
                sub_415440();
            }
            sub_415280(g_46c5e0[g_game->unk_72].name, g_46c5e0[g_game->unk_72].buttons);
            return 1;
        }
        break;
    }
    if (g_game->mode == 4)
        sub_423000(g_frontend_51a854);
    sub_455180(sub_458060(g_frontend_519e78));
    sub_4323c0(&g_frontend_519d38, 0, y);
    sub_4323c0(&g_frontend_519d78, 0, y);
    sub_4323c0(&g_frontend_519db8, 0, y);
    sub_4323c0(&g_frontend_519df8, 0, y);
    sub_4323c0(&g_frontend_519e38, 0, y);
    sub_4328f0(&g_frontend_519d38, g_frontend_51a854 == 13, 0x1800);
    sub_4328f0(&g_frontend_519d78, g_frontend_51a854 == 14, 0x1800);
    sub_4328f0(&g_frontend_519db8, g_frontend_51a854 == 15, 0x1800);
    sub_4328f0(&g_frontend_519df8, g_frontend_51a854 == 16, 0x1800);
    sub_4328f0(&g_frontend_519e38, g_frontend_51a854 == 17, 0x1800);
    sub_432560("^", &g_frontend_519d38, 0xfd);
    sub_432560("<", &g_frontend_519d78, 0xfd);
    sub_432560("OK", &g_frontend_519db8, 0xfd);
    sub_432560(">", &g_frontend_519df8, 0xfd);
    sub_432560("v", &g_frontend_519e38, 0xfd);
    if (g_game->gameType == 3)
    {
        if (g_game->unk_6b == 1)
            sub_43cbf0(
                g_game->records[sub_433e20(g_519b1e.group, g_519b1e.course[g_519b1e.group])][0]
                    .time,
                g_frontend_519c36);
        else
            sub_43cbf0(
                g_game->records[sub_433e20(g_519b1e.group, g_519b1e.course[g_519b1e.group])][1]
                    .time,
                g_frontend_519c36);
        sprintf(g_519bd2, "%d LAP RECORD:\n%s", g_game->unk_6b, g_frontend_519c36);
        sub_40cda0(g_519bd2, &g_frontend_519c50, 0xfb);
    }
    return 0;
}

// FUNCTION: 0x00439e50
void sub_439e50(void)
{
    sub_458410();
    sub_414f70();
    sub_435870();
    g_519b98 = 0;
    g_frontend_51a84f = 0;
    if (!g_race.unk_130 && (g_game->gameType == 11 || g_game->gameType == 3 || g_game->gameType == 5 ||
                      g_game->gameType == 9 || g_game->gameType == 7 ||
                      (g_game->gameType == 8 && g_game->playerCount <= 4 && g_game->unk_29a1 == 1 &&
                       !g_game->unk_29a2) ||
                      (g_game->gameType == 8 && g_game->playerCount > 4 && !g_game->unk_29a1 &&
                       !g_game->unk_29a2)))
        g_frontend_51a850 = 1;
    else
        g_frontend_51a850 = 0;
    sub_458210(&g_frontend_51a848, 2, 12, 0, -320, 0, 1);
    sub_458210(&g_frontend_51a849, 2, 12, 0, 320, 0, 1);
    if (g_4706b8)
    {
        sub_458210(&g_frontend_51a84a, 0, 12, 0, 0, 48, 1);
        g_4706b8 = 0;
    }
    else
    {
        sub_458210(&g_frontend_51a84a, 0, 1, 0, 48, 48, 0);
    }
    sub_435090();
    sub_458210(&g_frontend_51a84c, 4, 6, 0, -256, 0, 1);
    sub_458210(&g_frontend_51a84b, 2, 6, 0, 0, 0x1000, 1);
    sub_4557c0(5, 3);
    sub_4151b0(0);
    sub_43cb00();
    sub_40cd30(&g_frontend_519c50, &g_51763c, 2, 0, -160, -70, 304, 12);
    sub_40cd30(&g_frontend_519c74, &g_517650, 1, 1, -136, 98, 272, 16);
    sub_40cd30(&g_frontend_519ce0, &g_51763c, 2, 2, 48, -28, 96, 128);
    sub_40cd30(&g_frontend_519d04, &g_51763c, 2, 2, 48, -29, 96, 128);
    sub_40cd30(&g_frontend_519c98, &g_51763c, 0, 2, -144, -28, 96, 128);
    sub_40cd30(&g_frontend_519cbc, &g_51763c, 0, 2, -144, -29, 96, 128);
    if (g_frontend_51a850)
    {
        sub_43a110();
    }
    else if (!g_race.unk_130 && g_game->gameType == 10)
    {
        sub_415280("DRIVING\nSCHOOL", 0);
        sub_415630(0);
        sub_415640();
        g_51b610 = 0xff;
        g_51b794 = 0;
    }
    else
    {
        sub_415280(g_46c5e0[g_game->unk_72].name, g_46c5e0[g_game->unk_72].buttons);
    }
    if (!g_race.unk_130)
    {
        sub_415630(g_46da48);
        sub_415640();
    }
}

// FUNCTION: 0x0043a110
void sub_43a110(void)
{
    s32 i;
    s32 j;

    sub_4323f0(&g_frontend_519d38, &g_51763c, 108, 42, 24, 24);
    sub_4323f0(&g_frontend_519d78, &g_51763c, 82, 68, 24, 24);
    sub_4323f0(&g_frontend_519db8, &g_51763c, 108, 68, 24, 24);
    sub_4323f0(&g_frontend_519df8, &g_51763c, 134, 68, 24, 24);
    sub_4323f0(&g_frontend_519e38, &g_51763c, 108, 94, 24, 24);
    if (g_game->mode == 4 && !g_netActive)
    {
        sub_432320(&g_frontend_519d38, 0x40);
        sub_432320(&g_frontend_519d78, 0x40);
        sub_432320(&g_frontend_519db8, 0x40);
        sub_432320(&g_frontend_519df8, 0x40);
        sub_432320(&g_frontend_519e38, 0x40);
    }
    g_frontend_51a854 = 18;
    g_frontend_51a856 = 12;
    if (g_game->mode == 4)
        sub_423000(18);
    sub_458210(&g_frontend_519e78, 0, 1, 0, 128, 128, 0);
    sub_458210(&g_frontend_519e79, 2, 12, 0, 320, 0, 1);
    sub_415280("SELECT\nCOURSE", g_46c5e0[g_game->unk_72].buttons);
    for (i = 0; i < 8; i++)
    {
        for (j = 0; j < g_519b2a[i]; j++)
        {
            if (sub_433e20(i, j) == g_game->unk_72)
            {
                g_519b1e.group = i;
                g_519b1e.course[i] = j;
                return;
            }
        }
    }
}

// FUNCTION: 0x0043a2d0
s32 sub_43a2d0(void)
{
    sub_415230(g_frontend_519c4c, sub_458060(g_frontend_51a84a));
    return sub_437f60();
}

// FUNCTION: 0x0043a2f0
s32 sub_43a2f0(void)
{
    if (sub_45ccc0())
        sub_45cce0();
    memcpy(g_spritePool, &g_519b78, MENU_STATE_SIZE);
    if (g_51b610 == g_race.track)
        return 0;
    if (g_game->gameType != 10)
        g_race.track = g_46c5b0[g_game->unk_72];
    return 1;
}
