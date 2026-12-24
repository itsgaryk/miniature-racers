/* character.c -- drawing the character select screen */

#include <stdio.h>

#include "character.h"
#include "draw2d.h"
#include "game.h"
#include "memcard.h"
#include "menu.h"
#include "menustate.h"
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
    sub_40cd30(&g_menuPage.character.unk_e0, &g_517650, 1, 1, -160, -32, 320, 48);
    sub_40cd30(&g_menuPage.character.unk_104, &g_517650, 1, 1, -16, 0, 160, 48);
    sub_40cd30(&g_menuPage.character.unk_128, &g_517650, 1, 1, -16, -56, 160, 16);
    sub_4323f0(&g_menuPage.character.unk_14c, &g_51763c, -36, 32, 56, 24);
    sub_4323f0(&g_menuPage.character.unk_18c, &g_51763c, 36, 32, 56, 24);
    sub_4323f0(&g_menuPage.character.unk_1cc, &g_51763c, 32, 96, 56, 24);
    sub_4323f0(&g_menuPage.character.unk_20c, &g_51763c, 96, 96, 56, 24);
    g_menuPage.character.unk_24d = 0;
    g_menuPage.character.unk_252 = 25;
    g_menuPage.character.unk_258 = 1;
    sub_455190("UPDATING\nCHARACTERS", 38, 0);
    sub_4557c0(5, 3);
    sub_458210(&g_menuPage.character.unk_254, 2, 12, 0, 320, 0, 1);
    sub_41d3b0(9, 0);
}

// FUNCTION: 0x0044a930
s32 sub_44a930(void)
{
    u16 pressed = sub_409bb0(sub_450eb0(), -1);
    s32 done = sub_4551e0();

    switch (g_menuPage.character.unk_24d)
    {
    case 0:
        if (!sub_458010(g_menuPage.character.unk_254) && done)
            g_menuPage.character.unk_24d = 1;
        break;
    case 1:
        if ((pressed & 1) && !g_menuPage.character.unk_258)
        {
            sub_41d3b0(0, 0);
            g_menuPage.character.unk_258 = 1;
        }
        if ((pressed & 2) && g_menuPage.character.unk_258)
        {
            sub_41d3b0(0, 0);
            g_menuPage.character.unk_258 = 0;
        }
        if (pressed & 0x140)
        {
            sub_41d3b0(6, 0);
            g_menuPage.character.unk_24c = g_menuPage.character.unk_24d;
            g_menuPage.character.unk_24d = 6;
            if (g_menuPage.character.unk_258)
            {
                g_menuPage.character.unk_24e = 2;
                g_menuPage.character.unk_250 = 0;
            }
            else
            {
                g_menuPage.character.unk_24e = 3;
            }
            sub_458210(&g_menuPage.character.unk_254, 3, 12, 0, 0, -320, 1);
            sub_41d3b0(10, 0);
        }
        break;
    case 2:
        g_menuPage.character.unk_25c = 0;
        for (; g_menuPage.character.unk_250 < g_game->unk_9c; g_menuPage.character.unk_250++)
        {
            if (g_game->characters[g_menuPage.character.unk_250].unk_b &&
                !sub_42f9e0(g_menuPage.character.unk_250))
            {
                g_menuPage.character.unk_25c = 1;
                break;
            }
        }
        if (g_menuPage.character.unk_25c)
        {
            g_menuPage.character.unk_24c = g_menuPage.character.unk_24d;
            g_menuPage.character.unk_24d = 6;
            g_menuPage.character.unk_24e = 4;
            sub_458210(&g_menuPage.character.unk_254, 3, 12, 0, 0, -320, 1);
            sub_41d3b0(10, 0);
        }
        else
        {
            g_menuPage.character.unk_24c = g_menuPage.character.unk_24d;
            g_menuPage.character.unk_24d = 6;
            g_menuPage.character.unk_24e = 5;
            sub_458210(&g_menuPage.character.unk_254, 3, 12, 0, 0, -320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
        break;
    case 3:
        if (g_menuPage.character.unk_252 > 0)
        {
            g_menuPage.character.unk_252--;
        }
        else
        {
            sub_44ad70();
            sub_458210(&g_menuPage.character.unk_254, 3, 12, 0, 0, -320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
            g_menuPage.character.unk_24e = 5;
            g_menuPage.character.unk_24c = g_menuPage.character.unk_24d;
            g_menuPage.character.unk_24d = 6;
        }
        break;
    case 4:
        if ((pressed & 1) && !g_menuPage.character.unk_258)
        {
            sub_41d3b0(0, 0);
            g_menuPage.character.unk_258 = 1;
        }
        if ((pressed & 2) && g_menuPage.character.unk_258)
        {
            sub_41d3b0(0, 0);
            g_menuPage.character.unk_258 = 0;
        }
        if (pressed & 0x140)
        {
            sub_41d3b0(6, 0);
            g_menuPage.character.unk_24c = g_menuPage.character.unk_24d;
            g_menuPage.character.unk_24d = 6;
            g_menuPage.character.unk_24e = 2;
            if (!g_menuPage.character.unk_258)
                g_menuPage.character.unk_24e = 3;
            sub_458210(&g_menuPage.character.unk_254, 3, 12, 0, 0, -320, 1);
            sub_41d3b0(10, 0);
        }
        break;
    case 5:
        if (!sub_458010(g_menuPage.character.unk_254))
        {
            sub_43c700(0, 0);
            return done;
        }
        break;
    case 6:
        if (!sub_458010(g_menuPage.character.unk_254))
        {
            if (g_menuPage.character.unk_24e == 5)
            {
                sub_43c700(0, 0);
                return done;
            }
            sub_458210(&g_menuPage.character.unk_254, 2, 12, 0, 320, 0, 1);
            sub_41d3b0(9, 0);
            g_menuPage.character.unk_24d = 7;
        }
        break;
    case 7:
        if (!sub_458010(g_menuPage.character.unk_254))
            g_menuPage.character.unk_24d = g_menuPage.character.unk_24e;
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

// FUNCTION: 0x0044adc0
void sub_44adc0(void)
{
    image_t *portrait = &g_menuPage.character.unk_58;
    u32 state;
    char buffer[80];
    u16 x = sub_458060(g_menuPage.character.unk_254);

    if (g_menuPage.character.unk_24d == 6)
        state = g_menuPage.character.unk_24c;
    else if (g_menuPage.character.unk_24d == 7)
        state = g_menuPage.character.unk_24e;
    else
        state = g_menuPage.character.unk_24d;
    switch (state)
    {
    default:
        sub_40cca0(&g_menuPage.character.unk_e0, x, 0);
        sub_40cda0("UPDATING CHARACTERS,\nPLEASE WAIT...", &g_menuPage.character.unk_e0, 0xfb);
        break;
    case 0:
    case 1:
        sub_40cca0(&g_menuPage.character.unk_e0, x, 0);
        sub_40cda0("UPDATE SAVED CHARACTERS?", &g_menuPage.character.unk_e0, 0xfb);
        sub_4323c0(&g_menuPage.character.unk_14c, x, 0);
        sub_4323c0(&g_menuPage.character.unk_18c, x, 0);
        sub_4328f0(&g_menuPage.character.unk_14c, g_menuPage.character.unk_258, 0x1800);
        sub_4328f0(&g_menuPage.character.unk_18c, !g_menuPage.character.unk_258, 0x1800);
        sub_432560("YES", &g_menuPage.character.unk_14c, 0xfd);
        sub_432560("NO", &g_menuPage.character.unk_18c, 0xfd);
        break;
    case 3:
        sub_40cca0(&g_menuPage.character.unk_e0, x, 0);
        sub_40cda0("REMOVING ALL CHARACTERS,\nPLEASE WAIT...", &g_menuPage.character.unk_e0, 0xfb);
        break;
    case 4:
    {
        character_t *player = &g_game->characters[g_menuPage.character.unk_250];

        sub_4323c0(&g_menuPage.character.unk_1cc, x, 0);
        sub_4323c0(&g_menuPage.character.unk_20c, x, 0);
        sub_40cca0(&g_menuPage.character.unk_e0, x, 0);
        sub_40cca0(&g_menuPage.character.unk_104, x, 0);
        sub_40cca0(&g_menuPage.character.unk_128, x, 0);
        sub_4328f0(&g_menuPage.character.unk_1cc, g_menuPage.character.unk_258, 0x1800);
        sub_4328f0(&g_menuPage.character.unk_20c, !g_menuPage.character.unk_258, 0x1800);
        sub_43c1b0(&g_menuPage.character.unk_58, 0xfc, (s16)(x - (portrait->size.w >> 1) - 80),
                   (s16)(24 - (portrait->size.h >> 1)));
        sub_44fd70(&g_menuPage.character.unk_128, 1);
        sub_40cda0(player->name, &g_menuPage.character.unk_128, 0xfb);
        sprintf(buffer, "PLEASE REPLACE\nYOUR MEMORY CARD\nIN MEMORY CARD\nSLOT %d.", 0);
        sub_40cda0(buffer, &g_menuPage.character.unk_104, 0xfb);
        sub_432560("RETRY", &g_menuPage.character.unk_1cc, 0xfd);
        sub_432560("CANCEL", &g_menuPage.character.unk_20c, 0xfd);
    }
    break;
    }
}
