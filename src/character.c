/* character.c -- drawing the character select screen */

#include <stdio.h>

#include "character.h"
#include "draw2d.h"
#include "game.h"
#include "memcard.h"
#include "menu.h"
#include "option.h"
#include "panel.h"
#include "sound.h"
#include "text.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"

// FUNCTION: 0x0044a800
void sub_44a800(void)
{
    sub_43c700(160, 120);
    sub_40cd30(&g_character_517774, &g_517650, 1, 1, -160, -32, 320, 48);
    sub_40cd30(&g_character_517798, &g_517650, 1, 1, -16, 0, 160, 48);
    sub_40cd30(&g_character_5177bc, &g_517650, 1, 1, -16, -56, 160, 16);
    sub_4323f0(&g_character_5177e0, &g_51763c, -36, 32, 56, 24);
    sub_4323f0(&g_character_517820, &g_51763c, 36, 32, 56, 24);
    sub_4323f0(&g_character_517860, &g_51763c, 32, 96, 56, 24);
    sub_4323f0(&g_character_5178a0, &g_51763c, 96, 96, 56, 24);
    g_character_5178e1 = 0;
    g_character_5178e6 = 25;
    g_character_5178ec = 1;
    sub_455190("UPDATING\nCHARACTERS", 38, 0);
    sub_4557c0(5, 3);
    sub_458210(&g_character_5178e8, 2, 12, 0, 320, 0, 1);
    sub_41d3b0(9, 0);
}

// FUNCTION: 0x0044a930
s32 sub_44a930(void)
{
    u16 pressed = sub_409bb0(sub_450eb0(), -1);
    s32 done = sub_4551e0();

    switch (g_character_5178e1)
    {
    case 0:
        if (!sub_458010(g_character_5178e8) && done)
            g_character_5178e1 = 1;
        break;
    case 1:
        if ((pressed & 1) && !g_character_5178ec)
        {
            sub_41d3b0(0, 0);
            g_character_5178ec = 1;
        }
        if ((pressed & 2) && g_character_5178ec)
        {
            sub_41d3b0(0, 0);
            g_character_5178ec = 0;
        }
        if (pressed & 0x140)
        {
            sub_41d3b0(6, 0);
            g_character_5178e0 = g_character_5178e1;
            g_character_5178e1 = 6;
            if (g_character_5178ec)
            {
                g_character_5178e2 = 2;
                g_character_5178e4 = 0;
            }
            else
            {
                g_character_5178e2 = 3;
            }
            sub_458210(&g_character_5178e8, 3, 12, 0, 0, -320, 1);
            sub_41d3b0(10, 0);
        }
        break;
    case 2:
        g_character_5178f0 = 0;
        for (; g_character_5178e4 < g_game->unk_9c; g_character_5178e4++)
        {
            if (g_game->characters[g_character_5178e4].unk_b && !sub_42f9e0(g_character_5178e4))
            {
                g_character_5178f0 = 1;
                break;
            }
        }
        if (g_character_5178f0)
        {
            g_character_5178e0 = g_character_5178e1;
            g_character_5178e1 = 6;
            g_character_5178e2 = 4;
            sub_458210(&g_character_5178e8, 3, 12, 0, 0, -320, 1);
            sub_41d3b0(10, 0);
        }
        else
        {
            g_character_5178e0 = g_character_5178e1;
            g_character_5178e1 = 6;
            g_character_5178e2 = 5;
            sub_458210(&g_character_5178e8, 3, 12, 0, 0, -320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
        break;
    case 3:
        if (g_character_5178e6 > 0)
        {
            g_character_5178e6--;
        }
        else
        {
            sub_44ad70();
            sub_458210(&g_character_5178e8, 3, 12, 0, 0, -320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
            g_character_5178e2 = 5;
            g_character_5178e0 = g_character_5178e1;
            g_character_5178e1 = 6;
        }
        break;
    case 4:
        if ((pressed & 1) && !g_character_5178ec)
        {
            sub_41d3b0(0, 0);
            g_character_5178ec = 1;
        }
        if ((pressed & 2) && g_character_5178ec)
        {
            sub_41d3b0(0, 0);
            g_character_5178ec = 0;
        }
        if (pressed & 0x140)
        {
            sub_41d3b0(6, 0);
            g_character_5178e0 = g_character_5178e1;
            g_character_5178e1 = 6;
            g_character_5178e2 = 2;
            if (!g_character_5178ec)
                g_character_5178e2 = 3;
            sub_458210(&g_character_5178e8, 3, 12, 0, 0, -320, 1);
            sub_41d3b0(10, 0);
        }
        break;
    case 5:
        if (!sub_458010(g_character_5178e8))
        {
            sub_43c700(0, 0);
            return done;
        }
        break;
    case 6:
        if (!sub_458010(g_character_5178e8))
        {
            if (g_character_5178e2 == 5)
            {
                sub_43c700(0, 0);
                return done;
            }
            sub_458210(&g_character_5178e8, 2, 12, 0, 320, 0, 1);
            sub_41d3b0(9, 0);
            g_character_5178e1 = 7;
        }
        break;
    case 7:
        if (!sub_458010(g_character_5178e8))
            g_character_5178e1 = g_character_5178e2;
        break;
    }
    sub_44adc0();
    return 0;
}

// FUNCTION: 0x0044ad70
void sub_44ad70(void)
{
    s32 i;

    for (i = 0; i < g_game->unk_9c; i++)
        sub_409340(&g_game->characters[i]);
    g_game->unk_9c = 0;
}

/* Not matched yet: the state byte is reloaded for each comparison and x is kept in another register */
// STUB: 0x0044adc0
void sub_44adc0(void)
{
    char buffer[80];
    s16 x = sub_458060(g_character_5178e8);
    s32 state;

    if (g_character_5178e1 == 6)
        state = g_character_5178e0;
    else if (g_character_5178e1 == 7)
        state = g_character_5178e2;
    else
        state = g_character_5178e1;
    switch (state)
    {
    default:
        sub_40cca0(&g_character_517774, x, 0);
        sub_40cda0("UPDATING CHARACTERS,\nPLEASE WAIT...", &g_character_517774, 0xfb);
        break;
    case 0:
    case 1:
        sub_40cca0(&g_character_517774, x, 0);
        sub_40cda0("UPDATE SAVED CHARACTERS?", &g_character_517774, 0xfb);
        sub_4323c0(&g_character_5177e0, x, 0);
        sub_4323c0(&g_character_517820, x, 0);
        sub_4328f0(&g_character_5177e0, g_character_5178ec, 0x1800);
        sub_4328f0(&g_character_517820, !g_character_5178ec, 0x1800);
        sub_432560("YES", &g_character_5177e0, 0xfd);
        sub_432560("NO", &g_character_517820, 0xfd);
        break;
    case 3:
        sub_40cca0(&g_character_517774, x, 0);
        sub_40cda0("REMOVING ALL CHARACTERS,\nPLEASE WAIT...", &g_character_517774, 0xfb);
        break;
    case 4:
    {
        character_t *player = &g_game->characters[g_character_5178e4];

        sub_4323c0(&g_character_517860, x, 0);
        sub_4323c0(&g_character_5178a0, x, 0);
        sub_40cca0(&g_character_517774, x, 0);
        sub_40cca0(&g_character_517798, x, 0);
        sub_40cca0(&g_character_5177bc, x, 0);
        sub_4328f0(&g_character_517860, g_character_5178ec, 0x1800);
        sub_4328f0(&g_character_5178a0, !g_character_5178ec, 0x1800);
        sub_43c1b0(&g_character_5176ec, 0xfc, (s16)(x - (g_character_5176ec.size.w >> 1) - 80),
                   (s16)(24 - (g_character_5176ec.size.h >> 1)));
        sub_44fd70(&g_character_5177bc, 1);
        sub_40cda0(player->name, &g_character_5177bc, 0xfb);
        sprintf(buffer, "PLEASE REPLACE\nYOUR MEMORY CARD\nIN MEMORY CARD\nSLOT %d.", 0);
        sub_40cda0(buffer, &g_character_517798, 0xfb);
        sub_432560("RETRY", &g_character_517860, 0xfd);
        sub_432560("CANCEL", &g_character_5178a0, 0xfd);
    }
    break;
    }
}
