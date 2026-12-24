/* gametype.c -- the players and game type screens */

#include <stdio.h>
#include <stdlib.h>

#include "cheat.h"
#include "ctrlsel.h"
#include "draw2d.h"
#include "game.h"
#include "gametype.h"
#include "geometry.h"
#include "menu.h"
#include "menustate.h"
#include "option.h"
#include "panel.h"
#include "sound.h"
#include "text.h"
#include "titlebar.h"
#include "trackmap.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"

// GLOBAL: 0x00470480
u8 g_470480 = 0;
// GLOBAL: 0x00470488
spriteDef_t g_470488 = { 144, 16, { 1, 1, 1 }, 1, 0 };

/* Not matched yet: the original keeps the row counter on the stack and y in ebp (ours the other
   way round); calls and structure agree. */
// STUB: 0x00432950
s32 sub_432950(void)
{
    s32 i, j, result;
    s16 slide, spin, y;
    u8 frame;
    character_t *player;
    image_t *icons;

    player = &g_game->characters[g_game->players[g_5191a0].character];
    slide = sub_458060(g_menuPage.gametype.unk_359);
    spin = sub_458060(g_menuPage.gametype.unk_35a);
    if (g_470480++ > 16)
        g_470480 = 0;
    sub_4323c0(&g_menuPage.gametype.unk_318, 0, slide);
    sub_40cca0((textBox_t *)&g_menuPage.menuModels.unk_24, slide, 0);
    for (i = 0; i < 6; i++)
    {
        sub_40cca0(&g_menuPage.gametype.unk_48[i], slide, 0);
        sub_4323c0(&g_menuPage.gametype.unk_158[i], slide, 0);
    }
    sub_4328f0(&g_menuPage.gametype.unk_318, g_menuPage.gametype.unk_358 == 2, 0x1800);
    if (g_520088 == 0)
        sub_432560("OK", &g_menuPage.gametype.unk_318, 1);

    switch (g_game->gameType)
    {
    case 0:
        icons = &g_levelData.images[g_levelData.groups->first[16] + 10];
        break;
    case 1:
    case 2:
        icons = &g_levelData.images[g_levelData.groups->first[16] + 5];
        break;
    }
    result = sub_4551e0();

    y = g_520088 == 0 ? -40 : -32;
    for (i = 0; i < 6; i++)
    {
        if (i < g_menuPage.gametype.unk_35c)
        {
            if (g_520088)
            {
                sub_4323c0(&g_menuPage.gametype.unk_158[i], slide, 0);
                sub_4328f0(&g_menuPage.gametype.unk_158[i], g_game->unk_2974 == i, 0x1800);
                sub_432560(sub_45c990(i), &g_menuPage.gametype.unk_158[i], 0);
            }
            else
            {
                sub_40cbe0(&g_menuPage.gametype.unk_48[i], 0x80, 0x80, 0x80, 0, 0x1000);
                sub_40cca0(&g_menuPage.gametype.unk_48[i], slide, 0);
                sub_40cda0(sub_45c990(i), &g_menuPage.gametype.unk_48[i], 1);
            }
            for (j = 0; j < sub_45c840(i); j++)
            {
                s32 type = sub_45c9c0(player, i, j);

                if (g_520088 == 0)
                {
                    frame = 2;
                }
                else if (g_game->unk_2974 == i)
                {
                    if (j == g_game->unk_2975 || g_game->unk_2975 == 0)
                        frame = abs((g_470480 >> 1) - 4);
                    else
                        frame = (j <= g_game->unk_2975) + 1;
                }
                else
                {
                    frame = 1;
                }
                if (type != 3)
                    sub_43c1b0(&icons[type * 5 + frame], 1, spin - 8 + j * 32, y);
                else
                    sub_43c1b0(&g_levelData.images[g_levelData.groups->first[16] + frame], 1, spin - 8 + j * 32, y);
            }
        }
        sub_43c3b0(&g_470488, 12, spin - 144, y);
        sub_43c3b0(&g_470488, 12, spin, y);
        y += 20;
    }
    sub_40cda0(g_game->characters[g_game->players[g_5191a0].character].name,
               (textBox_t *)&g_menuPage.menuModels.unk_24, 1);
    return result;
}

// FUNCTION: 0x00432cf0
void sub_432cf0(void)
{
    s32 i;

    sub_43c700(160, 120);
    sub_4557c0(5, 3);
    for (i = 0; i < 7; i++)
    {
        sub_4323f0(&g_menuPage.gametype.unk_158[i], &g_51763c, -80, i * 20 - 24, 128, 16);
        sub_40cd30(&g_menuPage.gametype.unk_48[i], &g_51763c, 0, 1, -124, i * 20 - 40, 128, 12);
    }
    sub_40cd30((textBox_t *)&g_menuPage.menuModels.unk_24, &g_51763c, 2, 0, -160, -70, 304, 12);
    sub_4323f0(&g_menuPage.gametype.unk_318, &g_51763c, 96, 88, 40, 24);
    g_menuPage.gametype.unk_35c =
        sub_45cbe0(&g_game->characters[g_game->players[g_5191a0].character]);
    g_game->unk_2974 = 0;
    g_menuPage.gametype.unk_358 = 0;
    sub_458210(&g_menuPage.gametype.unk_35a, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    sub_458210(&g_menuPage.gametype.unk_359, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    sub_41d3b0(9, 0);
    switch (g_game->gameType)
    {
    case 0:
        sub_455190("CHALLENGE", 17, 0);
        break;
    case 1:
        sub_455190("HEAD TO\nHEAD", 18, 0);
        break;
    case 2:
        sub_455190("TIME TRIAL\nCHALLENGE", 23, 0);
        break;
    }
}

// FUNCTION: 0x00432e90
s32 sub_432e90(void)
{
    s32 done = sub_432950();
    u16 buttons;

    switch (g_menuPage.gametype.unk_358)
    {
    case 0:
        if (!sub_458010(g_menuPage.gametype.unk_359) && done)
        {
            g_menuPage.gametype.unk_358 = 2;
            return 0;
        }
        break;
    case 1:
        if (!sub_458010(g_menuPage.gametype.unk_359) && done)
        {
            if (g_52008c == 0)
            {
                if (g_5191cc == 0)
                    sub_45cc50();
                return 1;
            }
            g_517690 = 6;
            sub_44fde0(6);
            return 0;
        }
        break;
    case 2:
        buttons = sub_409bb0(sub_451180(0), 5);
        if (g_520088)
        {
            if ((buttons & 4) && g_game->unk_2974 != 0)
            {
                sub_41d3b0(0, 0);
                g_game->unk_2974--;
            }
            if ((buttons & 8) && g_game->unk_2974 < g_menuPage.gametype.unk_35c - 1)
            {
                sub_41d3b0(0, 0);
                g_game->unk_2974++;
            }
        }
        if (buttons & 0x80)
        {
            sub_44ffb0();
            g_menuPage.gametype.unk_358 = 1;
            sub_458210(&g_menuPage.gametype.unk_35a, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_458210(&g_menuPage.gametype.unk_359, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
            return 0;
        }
        if (buttons & 0x140)
        {
            sub_41d3b0(6, 0);
            g_menuPage.gametype.unk_358 = 1;
            sub_458210(&g_menuPage.gametype.unk_35a, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_458210(&g_menuPage.gametype.unk_359, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
        break;
    }
    return 0;
}

// FUNCTION: 0x00433080
void sub_433080(void)
{
    s32 i;
    s32 icon;
    char buf[40];

    sub_43c700(160, 120);
    sub_43c710(25, 320, 240);
    SetGeomOffset(320, 240);
    sub_448df0(50, 50, 50);
    sub_448cd0(&g_menuPage.menuModels.unk_8c);
    sub_448d10(&g_menuPage.menuModels.unk_8c, 318, 225);
    sub_448da0(&g_menuPage.menuModels.unk_8c, 200, 200, 200);
    sub_448cf0(&g_menuPage.menuModels.unk_8c);
    sub_448cd0(&g_menuPage.menuModels.unk_a8);
    sub_448d10(&g_menuPage.menuModels.unk_a8, 195, 161);
    sub_448da0(&g_menuPage.menuModels.unk_a8, 50, 50, 50);
    sub_448cf0(&g_menuPage.menuModels.unk_a8);
    sub_448cd0(&g_menuPage.menuModels.unk_c4);
    sub_448d10(&g_menuPage.menuModels.unk_c4, 278, 171);
    sub_448da0(&g_menuPage.menuModels.unk_c4, 40, 40, 40);
    sub_448cf0(&g_menuPage.menuModels.unk_c4);
    sub_448e50(0);
    sub_433390();
    sub_40cd30(&g_menuPage.common.unk_0, &g_51763c, 2, 1, -160, -70, 304, 12);
    sub_4323f0(&g_menuPage.menuModels.unk_24, &g_51763c, 0, 88, 192, 24);
    g_menuPage.menuModels.unk_f2 = 0;
    g_menuPage.menuModels.unk_f3 = 0;
    sub_458210(&g_menuPage.menuModels.unk_f4, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    sub_458210(&g_menuPage.menuModels.unk_f6, TWEEN_LINEAR, 1, 0, 0, 0, 1);
    sub_458210(&g_menuPage.menuModels.unk_f5, TWEEN_LINEAR, 1, 0, 0, 0, 1);
    sub_4557c0(5, 3);
    sub_41d3b0(9, 0);
    sub_422550(g_game->playerCount);
    for (i = 0; i < g_game->playerCount; i++)
        sub_422710(i, i / 2);
    sub_450f60(g_menuPage.menuModels.unk_e0);

    if (g_game->mode == 2)
    {
        sub_455190("TEAMS", 32, 0);
        return;
    }
    switch (g_game->gameType)
    {
    case 3:
        sub_455190("TIME TRIAL\nSINGLE RACE", 24, 0);
        break;
    case 4:
        sub_455190("TIME TRIAL\nTOURNAMENT", 25, 0);
        break;
    case 9:
        sprintf(buf, "%d PLAYER\nSHARE", g_game->playerCount);
        switch (g_game->playerCount)
        {
        case 4:
            icon = 26;
            break;
        case 6:
            icon = 27;
            break;
        case 8:
            icon = 28;
            break;
        }
        sub_455190(buf, icon, 0);
        break;
    case 10:
        sub_455190("DRIVING\nSCHOOL", 29, 0);
        break;
    default:
        sub_455190("KNOCKOUT", 20, 0);
        break;
    }
}

// FUNCTION: 0x00433390
void sub_433390(void)
{
    SVECTOR angle = {0, 0, 0}; /* never read; the original keeps its 8 bytes of stack */

    g_menuPage.menuModels.unk_64.angle.vx = 0;
    g_menuPage.menuModels.unk_64.angle.vy = 0;
    g_menuPage.menuModels.unk_64.scale.vx = 0x3000;
    g_menuPage.menuModels.unk_64.angle.vz = 0;
    g_menuPage.menuModels.unk_64.scale.vy = 0x3000;
    g_menuPage.menuModels.unk_64.scale.vz = 0x3000;
    g_menuPage.menuModels.unk_64.pos.vx = 0;
    g_menuPage.menuModels.unk_64.pos.vy = 0;
    g_menuPage.menuModels.unk_64.pos.vz = 1000;
    g_menuPage.menuModels.unk_64.model = 3;
    g_menuPage.menuModels.unk_64.colours = 0;
}

// FUNCTION: 0x004333f0
s32 sub_4333f0(void)
{
    s32 done = sub_433860();
    s32 i;

    switch (g_menuPage.menuModels.unk_f2)
    {
    case 0:
        if (!sub_458010(g_menuPage.menuModels.unk_f4) && done)
        {
            g_menuPage.menuModels.unk_f2 = 1;
            sub_458210(&g_menuPage.menuModels.unk_f6, TWEEN_SLOW_IN, 12, 0, 0, 0x3000, 1);
        }
        sub_41d3b0(9, 0);
        break;
    case 1:
        if (!sub_458010(g_menuPage.menuModels.unk_f6))
        {
            g_menuPage.menuModels.unk_f2 = 2;
            return 0;
        }
        break;
    case 2:
        if (sub_450eb0() & 0x80)
        {
            sub_44ffb0();
            g_menuPage.menuModels.unk_f2 = 4;
            sub_4557c0(6, 3);
            sub_458210(&g_menuPage.menuModels.unk_f4, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            if (g_game->gameType == 9)
                sub_458210(&g_menuPage.menuModels.unk_f5, TWEEN_SLOW_OUT, 12, 0, 0, 1000, 1);
            else
                sub_458210(&g_menuPage.menuModels.unk_f6, TWEEN_SLOW_IN, 12, 0, 0x3000, 0, 1);
            sub_41d3b0(10, 0);
        }
        if (sub_4336e0())
        {
            if ((g_game->gameType == 8 && g_menuPage.menuModels.unk_f3 != 0) ||
                g_game->gameType == 3 ||
                g_game->gameType == 4 ||
                (g_game->gameType == 9 &&
                 g_game->playerCount - 2 <= g_menuPage.menuModels.unk_f3) ||
                g_game->playerCount - 1 <= g_menuPage.menuModels.unk_f3)
            {
                g_menuPage.menuModels.unk_f2 = 4;
                sub_4557c0(6, 3);
            }
            else
            {
                g_menuPage.menuModels.unk_f2 = 3;
            }
            sub_458210(&g_menuPage.menuModels.unk_f4, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_41d3b0(10, 0);
            sub_458210(&g_menuPage.menuModels.unk_f6, TWEEN_SLOW_IN, 12, 0, 0x3000, 0, 1);
            return 0;
        }
        break;
    case 3:
        if (!sub_458010(g_menuPage.menuModels.unk_f6))
        {
            if (g_game->gameType == 9)
                g_menuPage.menuModels.unk_f3 += 2;
            else
                g_menuPage.menuModels.unk_f3++;
            g_menuPage.menuModels.unk_f2 = 1;
            sub_458210(&g_menuPage.menuModels.unk_f4, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
            sub_458210(&g_menuPage.menuModels.unk_f6, TWEEN_SLOW_IN, 12, 0, 0, 0x3000, 1);
            sub_41d3b0(9, 0);
            return 0;
        }
        break;
    case 4:
        if (!sub_458010(g_menuPage.menuModels.unk_f4) && done)
        {
            if (g_menuPage.menuModels.unk_64.colours)
                free(g_menuPage.menuModels.unk_64.colours);
            for (i = 0; i < 18; i++)
                g_game->controllers[i] = g_menuPage.menuModels.unk_e0[i];
            if ((g_game->gameType == 8 || g_game->gameType == 3 || g_game->gameType == 4) &&
                g_5191cc == 0)
            {
                g_517690 = 0;
                sub_44fde0(0);
                return 0;
            }
            return 1;
        }
        break;
    }
    return 0;
}

// FUNCTION: 0x004336e0
s32 sub_4336e0(void)
{
    s32 device, i;

    if (sub_409bb0(sub_450eb0(), -1) & 0x40)
    {
        sub_41d3b0(6, 0);
        device = sub_450f80(0x40);
        if (g_game->mode == 2)
        {
            for (i = 0; i < g_menuPage.menuModels.unk_f3; i++)
                if (i == g_menuPage.menuModels.unk_e0[device])
                    return 0;
            g_menuPage.menuModels.unk_e0[device] = g_menuPage.menuModels.unk_f3;
            return 1;
        }
        switch (g_game->gameType)
        {
        case 3:
        case 4:
        case 10:
            sub_450f60(g_menuPage.menuModels.unk_e0);
            g_menuPage.menuModels.unk_e0[device] = 0;
            return 1;
        case 9:
            for (i = 0; i < g_menuPage.menuModels.unk_f3; i += 2)
                if (g_game->unk_2988[i / 2] == device)
                    return 0;
            g_game->unk_2988[g_menuPage.menuModels.unk_f3 >> 1] = device;
            return 1;
        }
        for (i = 0; i < g_menuPage.menuModels.unk_f3; i++)
            if ((&g_game->unk_299f)[i] == device)
                return 0;
        (&g_game->unk_299f)[g_menuPage.menuModels.unk_f3] = device;
        return 1;
    }
    return 0;
}
