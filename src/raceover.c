/* raceover.c -- the screen after a challenge has been lost or won */

#include <stdio.h>

#include "challenge.h"
#include "collection.h"
#include "draw2d.h"
#include "game.h"
#include "loader.h"
#include "menu.h"
#include "menustate.h"
#include "option.h"
#include "panel.h"
#include "race.h"
#include "raceover.h"
#include "stats.h"
#include "table.h"
#include "text.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"
#include "standings.h"

// GLOBAL: 0x0051b618
s32 g_51b618;

/* Not matched yet: esi and edi are swapped in the medal grid, the loop over the panels is set up in a
 * different order and the store of state 4 is scheduled two instructions early. */
// STUB: 0x00419c00
void sub_419c00(s32 screen, s16 x, s16 y)
{
    u8 blink = abs((g_menuState.raceover.unk_881 >> 1) - 4);
    character_t *player = &g_game->characters[g_game->unk_2977];
    u16 buttons;
    s32 group;
    s32 race;
    s32 medal;
    u8 frame;

    switch (g_menuState.raceover.unk_880)
    {
    case 0:
        if (!sub_458010(g_menuState.common.unk_1a6d) && !sub_458010(g_menuState.common.unk_1a6e))
        {
            g_menuState.raceover.unk_880 = 1;
            g_menuState.raceover.unk_886 = 0;
        }
        break;
    case 1:
        if (g_menuState.raceover.unk_886 < 75)
        {
            g_menuState.raceover.unk_886++;
        }
        else if (!g_menuState.raceover.unk_884)
        {
            g_menuState.raceover.unk_884 = 1;
            g_game->unk_2975++;
            g_menuState.raceover.unk_880 = 4;
            if (sub_45c840(g_game->unk_2974) > g_game->unk_2975)
                g_menuState.raceover.unk_880 = 3;
            sub_458210(&g_menuState.raceover.unk_885, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
        }
        break;
    }
    sub_40cca0(&g_menuState.challenge.unk_25c, 0, sub_458060(g_menuState.raceover.unk_885));
    if (g_menuState.raceover.unk_880 == 2)
    {
        buttons = sub_409bb0(sub_450eb0(), 5);
        if ((buttons & 4) && g_game->unk_2974 > 0)
        {
            sub_415400();
            g_game->unk_2974--;
        }
        if ((buttons & 8) && g_game->unk_2974 < g_menuState.raceover.unk_882 - 1)
        {
            sub_415400();
            g_game->unk_2974++;
        }
        sub_40cda0("SELECT NEXT\nGROUP TO RACE", &g_menuState.challenge.unk_25c, 0xf4);
    }
    else if (g_menuState.raceover.unk_880 == 3)
    {
        sprintf(g_menuState.common.text, "%s:\n", "NEXT RACE");
        sub_43cbd0(g_46c5e0[sub_45c8b0()].name,
                   g_menuState.common.text + strlen(g_menuState.common.text));
        sub_40cbe0(&g_menuState.challenge.unk_25c, blink, blink, blink, 0, 0x1000);
        sub_40cda0(g_menuState.common.text, &g_menuState.challenge.unk_25c, 0xf4);
    }
    switch (g_game->gameType)
    {
    default:
        sprintf(g_menuState.common.text, "%s - %s %d", player->name, "LIVES", g_game->unk_2976);
        sub_40cda0(g_menuState.common.text, &g_menuState.challenge.unk_280, 0xf4);
        for (group = 0; group < g_menuState.raceover.unk_882; group++)
        {
            if (g_game->unk_2974 == group)
                sub_40cbe0(&g_menuState.challenge.unk_2ec[8 + group], 0x80, 0x80, 0x80, 0, 0x1000);
            else
                sub_40cbe0(&g_menuState.challenge.unk_2ec[8 + group], 0, 0x60, 0x60, 0, 0x1000);
            sub_40cca0(&g_menuState.challenge.unk_2ec[8 + group], x, 0);
            sub_40cda0(sub_45c990(group), &g_menuState.challenge.unk_2ec[8 + group], 0xf4);
            for (race = 0; race < sub_45c840(group); race++)
            {
                medal = sub_45c9c0(player, group, race);
                if (g_game->unk_2974 == group)
                {
                    if (race == g_game->unk_2975)
                    {
                        if (g_menuState.raceover.unk_880 == 0 || g_menuState.raceover.unk_880 == 1)
                            frame = 2;
                        else
                            frame = blink;
                        if (g_menuState.raceover.unk_880 == 0 ||
                            (g_menuState.raceover.unk_880 == 1 && !sub_414ca0()))
                            medal = 3;
                    }
                    else
                    {
                        if (g_menuState.raceover.unk_880 == 2)
                            frame = blink;
                        else
                            frame = (race <= g_game->unk_2975) + 1;
                    }
                }
                else
                {
                    frame = 1;
                }
                if (medal != 3)
                {
                    if (g_game->gameType != 1 && g_game->gameType != 2)
                        sub_43c1b0(&g_menuState.raceover.unk_87c[medal * 5 + frame], 0xf4,
                                   y - 9 + race * 32 - 1, group * 20 - 56 - 1);
                    else
                        sub_43c1b0(&g_menuState.raceover.unk_87c[medal * 5 + frame], 0xf4,
                                   y - 9 + race * 32,
                                   group * 20 - 56);
                }
                sub_43c1b0(&g_levelData.images[g_levelData.groups->first[16] + frame], 0xf4, y - 9 + race * 32,
                           group * 20 - 56);
            }
        }
        break;
    case 4:
    case 6:
        for (group = 0; group <= 6; group++)
        {
            sub_4323c0(&g_menuState.raceover.unk_6bc[group], y, 0);
            sub_4328f0(&g_menuState.raceover.unk_6bc[group], g_game->unk_2974 == group, 0x1800);
            sub_432560(sub_45c990(group), &g_menuState.raceover.unk_6bc[group], 0xf4);
        }
        break;
    }
    if (sub_4192e0(g_menuState.raceover.unk_880 == 2))
    {
        if (g_menuState.common.unk_1a92)
        {
            g_race.unk_dc = 1;
            sub_417350(12, 1, 1);
        }
        else
        {
            if (!g_menuState.raceover.unk_884)
            {
                g_menuState.raceover.unk_884 = 1;
                g_game->unk_2975++;
            }
            if (g_menuState.raceover.unk_880 == 2)
            {
                g_51b618 = 1;
                sub_417350(12, 1, 1);
            }
            else if (sub_45c840(g_game->unk_2974) <= g_game->unk_2975)
            {
                if (g_game->gameType == 0)
                {
                    for (race = 0; race < sub_45c840(g_game->unk_2974); race++)
                    {
                        s32 car = g_473f90[sub_45c870(g_game->unk_2974, race)];
                        u8 bit = 1;

                        bit <<= car % 10 - 1;
                        player->unk_372[0x20 + car / 10] |= bit;
                    }
                }
                sub_417560();
            }
            else
            {
                sub_417350(12, 1, 1);
            }
        }
        sub_458210(&g_menuState.raceover.unk_885, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
    }
    if (g_menuState.raceover.unk_881++ > 16)
        g_menuState.raceover.unk_881 = 0;
}
