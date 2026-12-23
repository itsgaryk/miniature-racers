/* tourney.c -- choosing a tournament */

#include <stdlib.h>

#include "draw2d.h"
#include "game.h"
#include "gamemath.h"
#include "geometry.h"
#include "menu.h"
#include "option.h"
#include "panel.h"
#include "sound.h"
#include "text.h"
#include "titlebar.h"
#include "tourney.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"

// FUNCTION: 0x0043f030
void sub_43f030(void)
{
    g_470aec = 0;
    g_470af0 = 0x400;
}

// FUNCTION: 0x0043f050
void sub_43f050(void)
{
    s32 i;

    sub_43c700(160, 120);
    sub_448df0(50, 50, 50);
    sub_448cd0(&g_tourney_517994);
    sub_448d10(&g_tourney_517994, 318, 225);
    sub_448da0(&g_tourney_517994, 128, 128, 128);
    sub_448cf0(&g_tourney_517994);
    sub_448cd0(&g_tourney_5179b0);
    sub_448d10(&g_tourney_5179b0, 195, 161);
    sub_448da0(&g_tourney_5179b0, 50, 50, 50);
    sub_448cf0(&g_tourney_5179b0);
    sub_448cd0(&g_tourney_5179cc);
    sub_448d10(&g_tourney_5179cc, 278, 171);
    sub_448da0(&g_tourney_5179cc, 40, 40, 40);
    sub_448cf0(&g_tourney_5179cc);
    sub_448e50(0);
    sub_43c710(25, 320, 240);
    SetGeomOffset(320, 240);
    sub_4557c0(5, 3);
    sub_43f2c0();
    sub_40cd30(&g_517694, &g_51763c, 2, 1, -160, -70, 304, 12);
    sub_40cd30(&g_tourney_5176b8, &g_517650, 1, 1, -64, -32, 128, 48);
    sub_4323f0(&g_tourney_5176dc, &g_51763c, -36, 32, 64, 24);
    sub_4323f0(&g_tourney_51771c, &g_51763c, 36, 32, 64, 24);
    for (i = 0; i < TOURNAMENT_PANELS; i++)
        sub_4323f0(&g_tourney_51775c[i], &g_51763c, -48, i * 20 - 32, 160, 16);
    g_517a00 = 0;
    g_517a01 = 0;
    g_tourney_5179f8 = sub_45ccb0(0);
    g_tourney_5179fc = 0;
    sub_458210(&g_517a02, 2, 12, 0, -320, 0, 1);
    sub_458210(&g_517a04, 0, 1, 0, 0, 0, 1);
    sub_458210(&g_517a03, 2, 12, 0, -320, 0, 1);
    sub_41d3b0(9, 0);
    sub_43f030();
    switch (g_game->gameType)
    {
    default:
        sub_455190("TOURNAMENT", 22, 0);
        break;
    case 4:
        sub_455190("TIME TRIAL\nTOURNAMENT", 25, 0);
        break;
    }
}

/* Not matched yet: the original reserves 8 bytes of frame and sets up its registers before the saves */
// STUB: 0x0043f2c0
void sub_43f2c0(void)
{
    SVECTOR rot;
    s32 i;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    for (i = 0; i < MODEL_COUNT; i++)
    {
        g_tourney_51791c[i].angle.vx = rot.vx;
        g_tourney_51791c[i].angle.vy = rot.vy;
        g_tourney_51791c[i].angle.vz = rot.vz;
        g_tourney_51791c[i].scale.vx = 0x2666;
        g_tourney_51791c[i].scale.vy = 0x2666;
        g_tourney_51791c[i].scale.vz = 0x2666;
        g_tourney_51791c[i].pos.vx = 240;
        g_tourney_51791c[i].pos.vy = 64;
        g_tourney_51791c[i].pos.vz = 1000;
        g_tourney_51791c[i].model = i;
        g_tourney_51791c[i].colours = 0;
    }
}

// FUNCTION: 0x0043f320
s32 sub_43f320(void)
{
    u16 pressed = sub_409bb0(sub_450eb0(), 5);
    s32 done = sub_43f600();
    s32 i;

    switch (g_517a00)
    {
    case 0:
        if (!sub_458010(g_517a02) && !sub_458010(g_517a03) && done)
        {
            g_517a00 = 1;
            sub_458210(&g_517a04, 2, 6, 0, 0, 0x2666, 1);
        }
        break;
    case 1:
        if (!sub_458010(g_517a04))
        {
            if (g_tourney_5179fc)
            {
                sub_43f030();
                g_tourney_5179f8 = sub_45ccb0(g_517a01);
                g_tourney_5179fc = 0;
                sub_458210(&g_517a04, 2, 6, 0, 0, 0x2666, 1);
            }
            else if (sub_45ccb0(g_517a01) != g_tourney_5179f8)
            {
                sub_458210(&g_517a04, 3, 6, 0, 0x2666, 0, 1);
                g_tourney_5179fc = 1;
            }
        }
        if ((pressed & 4) && g_517a01 != 0)
        {
            sub_41d3b0(0, 0);
            g_517a01--;
        }
        if ((pressed & 8) && g_517a01 < 6)
        {
            sub_41d3b0(0, 0);
            g_517a01++;
        }
        if (pressed & 0x140)
        {
            g_game->unk_2974 = g_517a01;
            g_517a00 = 2;
            sub_458210(&g_517a04, 3, 6, 0, 0x2666, 0, 1);
            sub_41d3b0(6, 0);
        }
        if (pressed & 0x80)
        {
            g_517a00 = 2;
            sub_44ffb0();
            sub_458210(&g_517a04, 3, 6, 0, 0x2666, 0, 1);
            sub_41d3b0(10, 0);
        }
        break;
    case 2:
        if (!sub_458010(g_517a04))
        {
            g_517a00 = 3;
            sub_41d3b0(10, 0);
            sub_458210(&g_517a03, 3, 12, 0, 0, -320, 1);
            sub_4557c0(6, 3);
        }
        break;
    case 3:
        if (!sub_458010(g_517a02) && !sub_458010(g_517a03) && done)
        {
            for (i = 0; i < MODEL_COUNT; i++)
            {
                if (g_tourney_51791c[i].colours)
                    free(g_tourney_51791c[i].colours);
            }
            if (g_5191cc)
                return 1;
            switch (g_game->gameType)
            {
            case 4:
                g_517690 = 12;
                break;
            case 6:
                g_517690 = 11;
                break;
            }
            sub_44fde0(g_517690);
        }
        break;
    }
    return 0;
}

/* Not matched yet: the original reads g_tourney_5179f8 twice; register allocation differs after that */
// STUB: 0x0043f600
s32 sub_43f600(void)
{
    s16 x;
    s32 scale;
    s32 i;

    sub_458060(g_517a02);
    x = sub_458060(g_517a03);
    scale = sub_458060(g_517a04);
    switch (g_517a00)
    {
    case 1:
    case 2:
        i = g_tourney_5179f8 == 7 ? 2 : g_tourney_5179f8 == 5;
        g_tourney_51791c[i].scale.vx = g_tourney_51791c[i].scale.vy = g_tourney_51791c[i].scale.vz =
            scale;
        g_tourney_51791c[i].angle.vx = sub_43f720();
        g_tourney_51791c[i].angle.vy = sub_43f750();
        sub_4512f0(&g_tourney_51791c[i]);
        break;
    }
    sub_40cca0(&g_517694, x, 0);
    sub_40cda0("SELECT TOURNAMENT", &g_517694, 0xfb);
    for (i = 0; i < TOURNAMENT_PANELS; i++)
    {
        sub_4323c0(&g_tourney_51775c[i], x, 0);
        sub_4328f0(&g_tourney_51775c[i], g_517a00 == 1 && g_517a01 == i, 0x1000);
        sub_432560(sub_45c990(i), &g_tourney_51775c[i], 0xfd);
    }
    return sub_4551e0();
}

// FUNCTION: 0x0043f720
u16 sub_43f720(void)
{
    g_470aec += 32;
    return Sin(g_470aec) >> 4;
}

// FUNCTION: 0x0043f750
u16 sub_43f750(void)
{
    g_470af0 += 32;
    return Sin(g_470af0) >> 4;
}
