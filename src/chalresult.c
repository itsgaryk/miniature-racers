/* chalresult.c -- the challenge screens after a race */

#include <stdio.h>

#include "game.h"
#include "challenge.h"
#include "chalresult.h"
#include "credits.h"
#include "draw2d.h"
#include "geometry.h"
#include "loader.h"
#include "menu.h"
#include "menumodel.h"
#include "menustate.h"
#include "option.h"
#include "race.h"
#include "racesetup.h"
#include "sound.h"
#include "text.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"
#include "standings.h"

// GLOBAL: 0x0046dad0
lightSetup_t g_46dad0[3] =
{ { 265, 239, 190, 160, 145 }, { 188, 161, 125, 100, 75 }, { 277, 171, 90, 75, 40 } };
// GLOBAL: 0x0046db38
u8 g_46db38[16] = { 95, 0, 0, 0, 14, 0, 0, 0, 0, 0, 0, 1 };

// GLOBAL: 0x00592e1c
s32 g_592e1c;

// GLOBAL: 0x0051b610
u8 g_51b610;

// FUNCTION: 0x00417fe0
void sub_417fe0(s32 screen, s16 x, s16 y)
{
    s32 done = 0;

    sub_458060(g_menuState.chalresult.unk_704);
    switch (g_menuState.chalresult.unk_705)
    {
    case 0:
        if (!sub_458010(g_menuState.common.unk_1a6d) && !sub_458010(g_menuState.common.unk_1a6e))
        {
            sub_415a60(4);
            g_menuState.chalresult.unk_705 = 1;
            g_menuState.chalresult.unk_706 = 125;
        }
        break;
    case 1:
        if (g_menuState.chalresult.unk_706 > 0)
        {
            g_menuState.chalresult.unk_706--;
        }
        else if (!sub_45ccc0())
        {
            g_menuState.common.unk_1a64.text = g_levelData.credits;
            sub_458210(&g_menuState.chalresult.unk_704, TWEEN_LINEAR, 12, 0, 128, 64, 1);
            sub_458210(&g_menuState.common.unk_1a6e, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_415460();
            g_menuState.chalresult.unk_705 = 2;
        }
        break;
    case 2:
        if (!sub_458010(g_menuState.chalresult.unk_704))
        {
            sub_461930(&g_menuState.chalresult.unk_708, g_menuState.common.unk_1a64.text);
            g_menuState.chalresult.unk_705 = 3;
            sub_45ce60(0x6f);
        }
        break;
    }
    sub_40cca0(&g_menuState.chalresult.unk_6bc, 0, -y);
    sub_40cca0(&g_menuState.chalresult.unk_6e0, 0, y);
    sub_43c1b0(&g_levelData.images[23 + g_levelData.groups->first[21]], 0xf1, x - 0x43, -0x23);
    sub_43c1b0(g_menuState.challenge.unk_650, 0xf4, x - 0x40, -0x20);
    switch (g_menuState.chalresult.unk_705)
    {
    default:
        done = sub_461770(&g_menuState.chalresult.unk_708, 0);
        break;
    case 0:
    case 1:
    case 2:
        switch (g_game->gameType)
        {
        case 0:
            strcpy(g_menuState.common.text, "\nCHALLENGE\nCOMPLETED");
            break;
        case 1:
            strcpy(g_menuState.common.text, "\nHEAD-TO-HEAD\nCOMPLETED");
            break;
        case 2:
            strcpy(g_menuState.common.text, "TIME-TRIAL CHALLENGE\nCOMPLETED");
            break;
        }
        sub_40cda0(g_menuState.common.text, &g_menuState.chalresult.unk_6bc, 0xf4);
        if (sub_414ca0())
        {
            sprintf(g_menuState.common.text, "CONGRATULATIONS %s!!!\n", sub_4097e0(0));
            sub_40cda0(g_menuState.common.text, &g_menuState.chalresult.unk_6e0, 0xf4);
        }
        break;
    }
    if (g_menuState.chalresult.unk_705 == 3 && done && !g_race.unk_dc)
    {
        g_race.unk_dc = 1;
        g_menuState.common.unk_1a60 = 0;
        sub_417350(12, 1, 1);
        sub_4557c0(2, 3);
    }
}

// FUNCTION: 0x00418270
void sub_418270(s32 screen, s16 x, s16 y)
{
    SVECTOR position = {0, 0, 0, 0};

    sub_458060(g_menuState.common.unk_1a6c);
    if (g_menuState.common.unk_1a93)
    {
        g_menuState.challenge.unk_15c.vy += 45;
        position.vx = 200;
        position.vy = sub_458060(g_menuState.challenge.unk_aef) + 75;
        position.vz = 1000;
        sub_41c850(g_menuState.challenge.unk_178, &position, &g_menuState.challenge.unk_15c);
        sub_41c710(&g_4cdcb0[g_menuState.challenge.unk_178], &g_menuState.common.camera);
    }
    else if (!sub_458010(g_menuState.common.unk_1a6d) && !sub_458010(g_menuState.common.unk_1a6e))
    {
        sub_418580();
        sub_458210(&g_menuState.common.unk_1a6c, TWEEN_SLOW_IN, 12, 75, 320, 0, 1);
    }
    sub_418680(screen, x);
    sub_40cca0(&g_menuState.chalresult.unk_6bc, 0, x);
    sub_40cca0(&g_menuState.chalresult.unk_6e0, 0, y);
    switch (g_game->gameType)
    {
    case 0:
    case 1:
    case 2:
        sprintf(g_menuState.common.text, "%s\nCOMPLETED", sub_45c990(g_game->unk_2974));
        break;
    case 4:
    case 6:
        if (g_game->mode == 2)
            sprintf(g_menuState.common.text, "%s\n%s", sub_45c990(g_game->unk_2974), "WINNERS");
        else
            sprintf(g_menuState.common.text, "%s\n%s", sub_45c990(g_game->unk_2974), "WINNER");
        break;
    case 8:
        strcpy(g_menuState.common.text, "KNOCKOUT\nCHAMPION");
        break;
    }
    sub_40cda0(g_menuState.common.text, &g_menuState.chalresult.unk_6bc, 0xf4);
    if (sub_414ca0())
        sub_40cda0("CONGRATULATIONS!!!", &g_menuState.chalresult.unk_6e0, 0xf4);
    if (g_menuState.common.screen == 9 && (sub_450eb0() & 0x140) &&
        !sub_458010(g_menuState.common.unk_1a6c))
    {
        switch (g_game->gameType)
        {
        default:
            g_menuState.common.unk_1a60 = 0;
            sub_4557c0(5, 3);
            sub_417350(11, 1, 1);
            break;
        case 0:
        case 1:
        case 2:
            if (g_game->unk_2974 == 5)
            {
                sub_417350(10, 1, 1);
            }
            else
            {
                g_menuState.common.unk_1a60 = 0;
                sub_4557c0(5, 3);
                sub_417350(6, 1, 1);
            }
            break;
        }
        sub_458210(&g_menuState.challenge.unk_aef, TWEEN_SLOW_OUT, 12, 0, 0, 1000, 1);
    }
}

/* Load the trophy and its lights. */
// FUNCTION: 0x00418580
void sub_418580(void)
{
    SVECTOR position;
    s32 i;

    sub_458210(&g_menuState.challenge.unk_aef, TWEEN_BOUNCE, 12, 0, -1000, 0, 1);
    sub_41b780();
    g_51b610 = 0xff;
    g_menuState.common.unk_1a93 = 1;
    for (i = 0; i < 3; i++)
    {
        sub_448cd0(&g_menuState.challenge.unk_f8[i]);
        sub_448d10(&g_menuState.challenge.unk_f8[i], g_46dad0[i].x, g_46dad0[i].y);
        sub_448da0(&g_menuState.challenge.unk_f8[i], g_46dad0[i].r, g_46dad0[i].g, g_46dad0[i].b);
        sub_448cf0(&g_menuState.challenge.unk_f8[i]);
    }
    sub_427cc0(50, 50, 50);
    sub_448e50(0);
    g_menuState.challenge.unk_164.vx = position.vx = 0;
    g_menuState.challenge.unk_164.vy = position.vy = 0;
    g_menuState.challenge.unk_164.vz = position.vz = 0;
    g_menuState.challenge.unk_15c.vy = 0;
    g_menuState.challenge.unk_15c.vz = 0;
    g_menuState.challenge.unk_15c.vx = 0xe3;
    g_menuState.challenge.unk_178 =
        sub_41c380(g_592e1c + 10, &position, &g_menuState.challenge.unk_15c, 0, 0, 0);
    g_menuState.common.unk_1a60 = 1;
}

/* The trophy and the winner's name. */
// FUNCTION: 0x00418680
void sub_418680(s32 screen, s16 x)
{
    SVECTOR rotation[2] = {
        {-682, 0, (g_menuState.challenge.unk_668 << 12) / -360},
        {-682, 0, (g_menuState.challenge.unk_668 << 12) / 360},
    };
    SVECTOR position[2] = {
        {x - 75, 75, 512},
        {x - 175, 75, 512},
    };
    s32 i;

    sub_40cca0(&g_menuState.challenge.unk_2c8, x, 0);
    if (g_race.unk_134 && screen != 9)
    {
        for (i = 0; i < 2; i++)
        {
            sub_41c850(g_menuState.challenge.unk_658[i].model, &position[i], &rotation[i]);
            sub_41c710(&g_4cdcb0[g_menuState.challenge.unk_658[i].model],
                       &g_menuState.common.camera);
        }
        g_menuState.challenge.unk_668 += 6;
        sub_40cda0(sub_4097e0(0), &g_menuState.challenge.unk_2c8, 0xf4);
        if (screen == 3 || (screen == 5 && g_game->gameType == 6 &&
                            sub_45ccb0(g_game->unk_2974) <=
                                (u16)g_game->teamWins[g_game->players[0].character / 2]))
        {
            if (sub_414ca0())
                sub_40cda0("WINNERS", &g_menuState.challenge.unk_25c, 0xf4);
        }
    }
    else
    {
        sub_43c1b0(&g_menuState.challenge.unk_64c[0], 0xf1, x - 0x73, -0x33);
        sub_43c1b0(g_menuState.challenge.unk_650, 0xf4, x - 0x70, -0x30);
        sub_40cda0(sub_4097e0(0), &g_menuState.challenge.unk_2c8, 0xf2);
        sub_43c3b0(g_46db38, 0xf3, x - 0x70, 0x42);
        if (screen == 8)
        {
            sub_40cda0("LOSE A LIFE", &g_menuState.challenge.unk_25c, 0xf4);
        }
        else if (screen == 3 || (screen == 5 && g_game->mode == 1 &&
                                 (u16)g_game->characters[g_game->players[0].character].wins >=
                                     sub_45ccb0(g_game->unk_2974)))
        {
            if (!g_race.unk_e8 ||
                (g_game->mode == 1 && (u16)g_game->characters[g_game->players[0].character].wins >=
                                          sub_45ccb0(g_game->unk_2974)))
            {
                if (sub_414ca0())
                    sub_40cda0("WINNER", &g_menuState.challenge.unk_25c, 0xf4);
            }
        }
    }
}
