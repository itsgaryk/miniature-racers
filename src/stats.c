/* stats.c -- the statistics screen */

#include <string.h>

#include "cheat.h"
#include "codetext.h"
#include "draw2d.h"
#include "game.h"
#include "menu.h"
#include "option.h"
#include "panel.h"
#include "raster.h"
#include "sound.h"
#include "stats.h"
#include "table.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"

// FUNCTION: 0x0042c070
void sub_42c070(void)
{
    s32 i;

    sub_43c700(160, 120);
    sub_4557c0(5, 3);
    sub_40cd30(&g_517694, &g_517650, 0, 1, -18, -56, 64, 16);
    sub_40cd30(&g_stats_5176b8, &g_517650, 0, 1, 71, -56, 64, 16);
    sub_40cd30(&g_stats_5176dc, &g_51763c, 2, 0, -160, -70, 304, 12);
    sub_4323f0(&g_stats_5178b0, &g_51763c, 60, 88, 24, 24);
    sub_4323f0(&g_stats_5178f0, &g_51763c, 96, 88, 40, 24);
    sub_4323f0(&g_stats_517930, &g_51763c, 132, 88, 24, 24);
    for (i = 0; i < 4; i++)
    {
        sub_40cd30(&g_stats_517700[i][0], &g_51763c, 0, 1, -155, i * 28 - 36, 128, 24);
        sub_40cd30(&g_stats_517700[i][1], &g_51763c, 0, 1, -18, i * 28 - 36, 64, 24);
        sub_40cd30(&g_stats_517700[i][2], &g_51763c, 0, 1, 71, i * 28 - 36, 64, 24);
        sub_458210(&g_stats_517973[i], 2, 12, i * 4, 320, 0, 1);
    }
    g_stats_517970 = 0;
    g_stats_517971 = 0;
    sub_458210(&g_stats_517972, 2, 12, 0, 320, 0, 1);
    sub_41d3b0(9, 0);
    if (g_520084 == 1 || g_520084 == 3)
        sub_455190("TEST DRIVE\nSTATS", 0x23, 0);
    else
        sub_455190("TIME TRIAL\nSTATS", 0x24, 0);
}

/* Not matched yet: the original compares al without reusing it for the switch below, and reloads g_stats_517971
   into al before subtracting 4. */
// STUB: 0x0042c230
s32 sub_42c230(void)
{
    u16 buttons;
    s32 i;

    buttons = sub_409bb0(sub_450eb0(), 5);
    sub_42c620();
    if ((buttons & 0x80) && (g_stats_517970 == 2 || g_stats_517970 == 4 || g_stats_517970 == 3))
    {
        sub_44ffb0();
        g_stats_517970 = 1;
        sub_458210(&g_stats_517972, 3, 12, 0, 0, 320, 1);
        sub_4557c0(6, 3);
        sub_41d3b0(10, 0);
        for (i = 0; i < 4; i++)
            sub_458210(&g_stats_517973[i], 3, 12, i * 4, 0, 320, 1);
        return 0;
    }
    switch (g_stats_517970)
    {
    case 0:
        if (!sub_458010(g_stats_517972))
            g_stats_517970 = 3;
        break;
    case 1:
        if (!sub_458010(g_stats_517973[3]))
        {
            if (g_5191cc == 0 && (g_520084 == 2 || g_520084 == 3))
            {
                g_517690 = 6;
                sub_44fde0(6);
                return 0;
            }
            return 1;
        }
        break;
    case 2:
        if (buttons & 2)
        {
            sub_41d3b0(0, 0);
            g_stats_517970 = 3;
        }
        if (buttons & 0x140)
        {
            sub_41d3b0(6, 0);
            sub_41d3b0(10, 0);
            g_stats_517970 = 5;
            for (i = 0; i < 4; i++)
                sub_458210(&g_stats_517973[i], 3, 12, i * 4, 0, 320, 1);
        }
        break;
    case 3:
        if (buttons & 1)
        {
            sub_41d3b0(0, 0);
            g_stats_517970 = 2;
        }
        if (buttons & 2)
        {
            sub_41d3b0(0, 0);
            g_stats_517970 = 4;
        }
        if (buttons & 0x140)
        {
            sub_41d3b0(6, 0);
            g_stats_517970 = 1;
            sub_458210(&g_stats_517972, 3, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
            for (i = 0; i < 4; i++)
                sub_458210(&g_stats_517973[i], 3, 12, i * 4, 0, 320, 1);
        }
        break;
    case 4:
        if (buttons & 1)
        {
            sub_41d3b0(0, 0);
            g_stats_517970 = 3;
        }
        if (buttons & 0x140)
        {
            sub_41d3b0(6, 0);
            sub_41d3b0(10, 0);
            g_stats_517970 = 7;
            for (i = 0; i < 4; i++)
                sub_458210(&g_stats_517973[i], 3, 12, i * 4, 0, -320, 1);
        }
        break;
    case 5:
        if (!sub_458010(g_stats_517973[3]))
        {
            sub_41d3b0(9, 0);
            g_stats_517970 = 6;
            g_stats_517971 = g_stats_517971 - 4;
            if (g_stats_517971 < 0)
                g_stats_517971 = 40;
            for (i = 0; i < 4; i++)
                sub_458210(&g_stats_517973[i], 2, 12, i * 4, -320, 0, 1);
        }
        break;
    case 6:
        if (!sub_458010(g_stats_517973[3]))
            g_stats_517970 = 2;
        break;
    case 7:
        if (!sub_458010(g_stats_517973[3]))
        {
            sub_41d3b0(9, 0);
            g_stats_517970 = 8;
            g_stats_517971 += 4;
            if (g_stats_517971 > 40)
                g_stats_517971 = 0;
            for (i = 0; i < 4; i++)
                sub_458210(&g_stats_517973[i], 2, 12, i * 4, 320, 0, 1);
        }
        break;
    case 8:
        if (!sub_458010(g_stats_517973[3]))
            g_stats_517970 = 4;
        break;
    }
    return 0;
}

/* Not matched yet: the first loop has the box pointer and the counter in each other's registers (16 bytes). */
// FUNCTION: 0x0042c620
void sub_42c620(void)
{
    char second[32];
    char first[32];
    s32 track;
    s32 i;
    s16 offset;

    offset = sub_458060(g_stats_517972);
    sub_4323c0(&g_stats_5178b0, 0, offset);
    sub_4323c0(&g_stats_5178f0, 0, offset);
    sub_4323c0(&g_stats_517930, 0, offset);
    sub_40cca0(&g_517694, offset, 0);
    sub_40cca0(&g_stats_5176b8, offset, 0);
    sub_40cca0(&g_stats_5176dc, offset, 0);
    for (i = 0; i < 4; i++)
    {
        offset = sub_458060(g_stats_517973[i]);
        sub_40cca0(&g_stats_517700[i][0], offset, 0);
        sub_40cca0(&g_stats_517700[i][1], offset, 0);
        sub_40cca0(&g_stats_517700[i][2], offset, 0);
    }
    sub_4328f0(&g_stats_5178b0, g_stats_517970 == 2, 0x1800);
    sub_4328f0(&g_stats_5178f0, g_stats_517970 == 3, 0x1800);
    sub_4328f0(&g_stats_517930, g_stats_517970 == 4, 0x1800);
    sub_432560("<", &g_stats_5178b0, 1);
    sub_432560("OK", &g_stats_5178f0, 1);
    sub_432560(">", &g_stats_517930, 1);
    sub_4551e0();
    sub_40cda0("1 LAP", &g_517694, 1);
    sub_40cda0("3 LAPS", &g_stats_5176b8, 1);
    for (i = 0; i < 4; i++)
    {
        track = g_stats_517971 + i;
        if (track < 43)
        {
            sub_43cbd0(g_46c5e0[track].name, first);
            sub_40cda0(first, &g_stats_517700[i][0], 1);
            switch (g_520084)
            {
            case 0:
                sub_42cb40(&g_game->records[track][0], first);
                sub_42cb40(&g_game->records[track][1], second);
                break;
            case 1:
                sub_42cb40(&g_game->records[track][2], first);
                sub_42cb40(&g_game->records[track][3], second);
                break;
            case 2:
                sub_40cda0(g_game->characters[g_game->players[g_5191a0].character].name,
                           &g_stats_5176dc, 1);
                sub_42ca20(g_game->characters[g_game->players[g_5191a0].character].times[0][track],
                           track, 1, 0,
                           g_game->characters[g_game->players[g_5191a0].character].times[0][track],
                           first);
                sub_42ca20(g_game->characters[g_game->players[g_5191a0].character].times[1][track],
                           track, 3, 0,
                           g_game->characters[g_game->players[g_5191a0].character].times[1][track],
                           second);
                break;
            case 3:
                sub_40cda0(g_game->characters[g_game->players[g_5191a0].character].name,
                           &g_stats_5176dc, 1);
                sub_42ca20(g_game->characters[g_game->players[g_5191a0].character].times[2][track],
                           track, 1, 1,
                           g_game->characters[g_game->players[g_5191a0].character].unk_312[track],
                           first);
                sub_42ca20(g_game->characters[g_game->players[g_5191a0].character].times[3][track],
                           track, 3, 1,
                           g_game->characters[g_game->players[g_5191a0].character].unk_33d[track],
                           second);
                break;
            }
            sub_40cda0(first, &g_stats_517700[i][1], 1);
            sub_40cda0(second, &g_stats_517700[i][2], 1);
        }
    }
}

// FUNCTION: 0x0042ca20
void sub_42ca20(s32 time, u8 track, u8 laps, s32 testDrive, u8 value, char *out)
{
    u8 trackBits = track & 0x3f;
    u8 lapsBit = laps == 3;
    u8 driveBit = testDrive & 1;
    u8 code[4];
    u8 scrambled[4];
    char text[16];

    sub_43cbf0(time, out);
    if (time != NO_TIME)
    {
        *(u16 *)code = time;
        code[2] = (trackBits * 2 | lapsBit) * 2 | driveBit;
        code[3] = value;
        sub_422730(0, code, 4, scrambled);
        sub_452800(scrambled, 4, text);
        strcat(out, "\n(");
        strcat(out, text);
        strcat(out, ")");
    }
}

// FUNCTION: 0x0042cb40
void sub_42cb40(record_t *record, char *out)
{
    sub_43cbf0(record->time, out);
    if (record->time != NO_TIME)
    {
        strcat(out, "\n(");
        strcat(out, record->name);
        strcat(out, ")");
    }
}
