/* stats.c -- the statistics screen */

#include <string.h>

#include "cheat.h"
#include "codetext.h"
#include "draw2d.h"
#include "game.h"
#include "menu.h"
#include "menustate.h"
#include "option.h"
#include "panel.h"
#include "raster.h"
#include "sound.h"
#include "stats.h"
#include "table.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"

// GLOBAL: 0x0046c5e0
trackInfo_t g_46c5e0[43] =
{
    { "CHEESEY\nJUMPS", 9472, { 1358, 3924, 6500 } },
    { "DESTRUCTION\nDIRTBOX", 641, { 2902, 8492, 6800 } },
    { "SWERVE\nSHOT", 8960, { 1407, 3972, 5500 } },
    { "STINKY\nSINKS", 5122, { 2018, 5910, 0 } },
    { "PEBBLE\nDASH", 12352, { 2810, 7708, 6500 } },
    { "VINDALOO\nDRIVE-THRU", 12289, { 3040, 9148, 10200 } },
    { "CALCULATOR\nRISK", 385, { 2406, 7278, 0 } },
    { "CEREAL\nKILLER", 517, { 4517, 14084, 13000 } },
    { "BEWARE OF\nTHE DOG", 8452, { 3506, 10281, 10200 } },
    { "RACK\n'N ROLL", 321, { 5041, 15232, 14300 } },
    { "PULLING\nPOWER", 8705, { 3800, 11650, 11400 } },
    { "BIKINI\nBLAZER", 8768, { 2514, 7662, 0 } },
    { "BAGUETTE\nBALANCE", 8321, { 2831, 8567, 8200 } },
    { "TRUCKER'S\nLUCK", 8321, { 2094, 6471, 7200 } },
    { "BREAKFAST\nAT CHERRY'S", 9472, { 2315, 6634, 0 } },
    { "TOAD RAGE", 4120, { 4914, 14532, 0 } },
    { "RIGHT\nON CUE", 8705, { 2209, 6328, 7100 } },
    { "INTERESTING\nVOYAGE", 4384, { 6236, 18586, 19300 } },
    { "BEACHED\nBUGGIES", 12544, { 2264, 6756, 7300 } },
    { "THE MAIN\nCOURSE", 9472, { 2060, 5988, 6800 } },
    { "TEXT BOOK\nMANOEUVER", 769, { 3522, 12246, 9700 } },
    { "SUPER\nBOWL", 9217, { 2228, 6415, 7000 } },
    { "SNAIL\nTRAIL", 8328, { 4256, 12268, 11200 } },
    { "POT\nLUCK", 832, { 4259, 12672, 11000 } },
    { "FORMULA X", 545, { 2946, 8730, 9500 } },
    { "BUCKET\nAND SPEED", 4864, { 3040, 12806, 9200 } },
    { "TANKS\nALOT", 9472, { 3012, 8974, 8700 } },
    { "MUST TRY\nHARDER", 4225, { 2278, 6298, 6300 } },
    { "HAIR OF\nTHE DOG", 517, { 4020, 11532, 10900 } },
    { "SPLASH\n'N DASH", 2308, { 5138, 15170, 15000 } },
    { "LOVE\nTRIANGLE", 8512, { 4082, 11950, 0 } },
    { "BIO-HAZARD", 672, { 5362, 15972, 13400 } },
    { "SAND\nBLASTER", 12352, { 3576, 10513, 0 } },
    { "FAST FOOD", 12800, { 1186, 3408, 0 } },
    { "LEARNING\nCURVES", 8384, { 2726, 8381, 7900 } },
    { "WIPEUP", 9472, { 3420, 9781, 0 } },
    { "POND\nLIFE", 10248, { 2522, 7472, 8000 } },
    { "PERIODIC\nPARK", 13312, { 2232, 6674, 7100 } },
    { "DUNES OF\nHAZARD", 4736, { 3330, 9581, 8500 } },
    { "SCHOOL\nRULEZ", 4736, { 1771, 5409, 0 } },
    { "BRAKE-FAST\nBENDS", 261, { 3874, 11138, 0 } },
    { "CRASH AND\nFERN", 10752, { 2318, 6680, 6000 } },
    { "CHEMICAL\nWARFARE", 4225, { 2344, 6913, 0 } }
};

// GLOBAL: 0x00520084
u8 g_520084;

// FUNCTION: 0x0042c070
void sub_42c070(void)
{
    s32 i;

    sub_43c700(160, 120);
    sub_4557c0(5, 3);
    sub_40cd30(&g_menuPage.common.unk_0, &g_517650, 0, 1, -18, -56, 64, 16);
    sub_40cd30(&g_menuPage.stats.unk_24, &g_517650, 0, 1, 71, -56, 64, 16);
    sub_40cd30(&g_menuPage.stats.unk_48, &g_51763c, 2, 0, -160, -70, 304, 12);
    sub_4323f0(&g_menuPage.stats.unk_21c, &g_51763c, 60, 88, 24, 24);
    sub_4323f0(&g_menuPage.stats.unk_25c, &g_51763c, 96, 88, 40, 24);
    sub_4323f0(&g_menuPage.stats.unk_29c, &g_51763c, 132, 88, 24, 24);
    for (i = 0; i < 4; i++)
    {
        sub_40cd30(&g_menuPage.stats.unk_6c[i][0], &g_51763c, 0, 1, -155, i * 28 - 36, 128, 24);
        sub_40cd30(&g_menuPage.stats.unk_6c[i][1], &g_51763c, 0, 1, -18, i * 28 - 36, 64, 24);
        sub_40cd30(&g_menuPage.stats.unk_6c[i][2], &g_51763c, 0, 1, 71, i * 28 - 36, 64, 24);
        sub_458210(&g_menuPage.stats.unk_2df[i], 2, 12, i * 4, 320, 0, 1);
    }
    g_menuPage.stats.unk_2dc = 0;
    g_menuPage.stats.unk_2dd = 0;
    sub_458210(&g_menuPage.stats.unk_2de, 2, 12, 0, 320, 0, 1);
    sub_41d3b0(9, 0);
    if (g_520084 == 1 || g_520084 == 3)
        sub_455190("TEST DRIVE\nSTATS", 0x23, 0);
    else
        sub_455190("TIME TRIAL\nSTATS", 0x24, 0);
}

// FUNCTION: 0x0042c230
s32 sub_42c230(void)
{
    u8 *tweens = g_menuPage.stats.unk_2df;
    u16 buttons;
    s32 i;

    buttons = sub_409bb0(sub_450eb0(), 5);
    sub_42c620();
    if ((buttons & 0x80) &&
        (g_menuPage.stats.unk_2dc == 2 || g_menuPage.stats.unk_2dc == 4 ||
         g_menuPage.stats.unk_2dc == 3))
    {
        sub_44ffb0();
        g_menuPage.stats.unk_2dc = 1;
        sub_458210(&g_menuPage.stats.unk_2de, 3, 12, 0, 0, 320, 1);
        sub_4557c0(6, 3);
        sub_41d3b0(10, 0);
        for (i = 0; i < 4; i++)
            sub_458210(&tweens[i], 3, 12, i * 4, 0, 320, 1);
        return 0;
    }
    switch (g_menuPage.stats.unk_2dc)
    {
    case 0:
        if (!sub_458010(g_menuPage.stats.unk_2de))
            g_menuPage.stats.unk_2dc = 3;
        break;
    case 1:
        if (!sub_458010(tweens[3]))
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
            g_menuPage.stats.unk_2dc = 3;
        }
        if (buttons & 0x140)
        {
            sub_41d3b0(6, 0);
            sub_41d3b0(10, 0);
            g_menuPage.stats.unk_2dc = 5;
            for (i = 0; i < 4; i++)
                sub_458210(&tweens[i], 3, 12, i * 4, 0, 320, 1);
        }
        break;
    case 3:
        if (buttons & 1)
        {
            sub_41d3b0(0, 0);
            g_menuPage.stats.unk_2dc = 2;
        }
        if (buttons & 2)
        {
            sub_41d3b0(0, 0);
            g_menuPage.stats.unk_2dc = 4;
        }
        if (buttons & 0x140)
        {
            sub_41d3b0(6, 0);
            g_menuPage.stats.unk_2dc = 1;
            sub_458210(&g_menuPage.stats.unk_2de, 3, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
            for (i = 0; i < 4; i++)
                sub_458210(&tweens[i], 3, 12, i * 4, 0, 320, 1);
        }
        break;
    case 4:
        if (buttons & 1)
        {
            sub_41d3b0(0, 0);
            g_menuPage.stats.unk_2dc = 3;
        }
        if (buttons & 0x140)
        {
            sub_41d3b0(6, 0);
            sub_41d3b0(10, 0);
            g_menuPage.stats.unk_2dc = 7;
            for (i = 0; i < 4; i++)
                sub_458210(&tweens[i], 3, 12, i * 4, 0, -320, 1);
        }
        break;
    case 5:
        if (!sub_458010(tweens[3]))
        {
            sub_41d3b0(9, 0);
            g_menuPage.stats.unk_2dc = 6;
            g_menuPage.stats.unk_2dd = g_menuPage.stats.unk_2dd - 4;
            if (g_menuPage.stats.unk_2dd < 0)
                g_menuPage.stats.unk_2dd = 40;
            for (i = 0; i < 4; i++)
                sub_458210(&tweens[i], 2, 12, i * 4, -320, 0, 1);
        }
        break;
    case 6:
        if (!sub_458010(tweens[3]))
            g_menuPage.stats.unk_2dc = 2;
        break;
    case 7:
        if (!sub_458010(tweens[3]))
        {
            sub_41d3b0(9, 0);
            g_menuPage.stats.unk_2dc = 8;
            g_menuPage.stats.unk_2dd += 4;
            if (g_menuPage.stats.unk_2dd > 40)
                g_menuPage.stats.unk_2dd = 0;
            for (i = 0; i < 4; i++)
                sub_458210(&tweens[i], 2, 12, i * 4, 320, 0, 1);
        }
        break;
    case 8:
        if (!sub_458010(tweens[3]))
            g_menuPage.stats.unk_2dc = 4;
        break;
    }
    return 0;
}

// FUNCTION: 0x0042c620
void sub_42c620(void)
{
    char second[32];
    char first[32];
    s32 track;
    s32 i;
    s16 offset;

    offset = sub_458060(g_menuPage.stats.unk_2de);
    sub_4323c0(&g_menuPage.stats.unk_21c, 0, offset);
    sub_4323c0(&g_menuPage.stats.unk_25c, 0, offset);
    sub_4323c0(&g_menuPage.stats.unk_29c, 0, offset);
    sub_40cca0(&g_menuPage.common.unk_0, offset, 0);
    sub_40cca0(&g_menuPage.stats.unk_24, offset, 0);
    sub_40cca0(&g_menuPage.stats.unk_48, offset, 0);
    for (i = 0; i < 4; i++)
    {
        offset = sub_458060(g_menuPage.stats.unk_2df[i]);
        sub_40cca0(&g_menuPage.stats.unk_6c[i][0], offset, 0);
        sub_40cca0(&g_menuPage.stats.unk_6c[i][1], offset, 0);
        sub_40cca0(&g_menuPage.stats.unk_6c[i][2], offset, 0);
    }
    sub_4328f0(&g_menuPage.stats.unk_21c, g_menuPage.stats.unk_2dc == 2, 0x1800);
    sub_4328f0(&g_menuPage.stats.unk_25c, g_menuPage.stats.unk_2dc == 3, 0x1800);
    sub_4328f0(&g_menuPage.stats.unk_29c, g_menuPage.stats.unk_2dc == 4, 0x1800);
    sub_432560("<", &g_menuPage.stats.unk_21c, 1);
    sub_432560("OK", &g_menuPage.stats.unk_25c, 1);
    sub_432560(">", &g_menuPage.stats.unk_29c, 1);
    sub_4551e0();
    sub_40cda0("1 LAP", &g_menuPage.common.unk_0, 1);
    sub_40cda0("3 LAPS", &g_menuPage.stats.unk_24, 1);
    for (i = 0; i < 4; i++)
    {
        track = g_menuPage.stats.unk_2dd + i;
        if (track < 43)
        {
            sub_43cbd0(g_46c5e0[track].name, first);
            sub_40cda0(first, &g_menuPage.stats.unk_6c[i][0], 1);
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
                           &g_menuPage.stats.unk_48, 1);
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
                           &g_menuPage.stats.unk_48, 1);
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
            sub_40cda0(first, &g_menuPage.stats.unk_6c[i][1], 1);
            sub_40cda0(second, &g_menuPage.stats.unk_6c[i][2], 1);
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
