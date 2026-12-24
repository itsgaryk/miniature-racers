/* winner.c -- the winner and standings screens */

#include <stdio.h>

#include "challenge.h"
#include "chalresult.h"
#include "comm_local.h"
#include "menustate.h"
#include "particles.h"
#include "draw2d.h"
#include "game.h"
#include "geometry.h"
#include "hud.h"
#include "loader.h"
#include "menu.h"
#include "menumodel.h"
#include "netmsg.h"
#include "option.h"
#include "panel.h"
#include "race.h"
#include "racescreen.h"
#include "racesetup.h"
#include "sound.h"
#include "text.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"
#include "winner.h"
#include "standings.h"

// GLOBAL: 0x0046e3c8
lightSetup_t g_46e3c8[3] =
{ { 265, 239, 190, 160, 145 }, { 188, 161, 125, 100, 75 }, { 277, 171, 90, 75, 40 } };
// GLOBAL: 0x0046e3e0
spriteDef_t g_46e3e0 = { 95, 14, { 0, 0, 0 }, 1, 0 };
// GLOBAL: 0x0046e3f0
s32 g_46e3f0[7][8] =
{
    { 8, 1 },
    { 8, 4, 1 },
    { 8, 5, 3, 1 },
    { 8, 6, 4, 2, 1 },
    { 8, 7, 5, 4, 3, 1, 0, 0 },
    { 8, 7, 6, 5, 4, 3, 1, 0 },
    { 8, 7, 6, 5, 4, 3, 2, 1 }
};


// FUNCTION: 0x0041e490
void sub_41e490(void)
{
    s32 i;

    sub_415630(0x15);
    sub_458210(&g_menuState.winner.unk_6bc.modelTween, 1, 0xc, 0, -1000, 0, 1);
    sub_41b780();
    g_51b610 = 0xff;
    for (i = 0; i < 3; i++)
    {
        sub_448cd0(&g_menuState.winner.unk_1368[i]);
        sub_448d10(&g_menuState.winner.unk_1368[i], g_46e3c8[i].x, g_46e3c8[i].y);
        sub_448da0(&g_menuState.winner.unk_1368[i], g_46e3c8[i].r, g_46e3c8[i].g, g_46e3c8[i].b);
        sub_448cf0(&g_menuState.winner.unk_1368[i]);
    }
    sub_427cc0(0x32, 0x32, 0x32);
    sub_448e50(0);
    g_menuState.winner.unk_13bc.vx = 200;
    g_menuState.winner.unk_13bc.vz = 1000;
    g_menuState.winner.unk_13c4.vx = 0xe3;
    g_menuState.winner.unk_13bc.vy = 0;
    g_menuState.winner.unk_13c4.vy = 0;
    g_menuState.winner.unk_13c4.vz = 0;
    g_menuState.winner.unk_13cc =
        sub_41c380(0xa, &g_menuState.winner.unk_13bc, &g_menuState.winner.unk_13c4, 0, 0, 0);
    sub_40cd30(&g_menuState.winner.unk_13d0, &g_517650, 1, 1, -0xa0, -0x78, 0x140, 0x40);
    sub_40cd30(&g_menuState.winner.unk_13f4, &g_517650, 1, 1, -0xa0, 0x58, 0x140, 0x20);
}

/* The finishing order of the last race. */
// FUNCTION: 0x0041e5c0
void sub_41e5c0(s16 x)
{
    s16 offset;
    s16 first;
    s32 i;

    offset = sub_458060(g_menuState.winner.unk_6bc.listTween);
    first = sub_458060(g_menuState.winner.unk_6bc.winsTween);
    for (i = 0; g_race.carCount > i; i++)
    {
        if (i == 0)
        {
            sub_40cca0(&g_menuState.winner.unk_6bc.order[0][i], x, first);
            sub_40cca0(&g_menuState.winner.unk_6bc.order[1][i], x, first);
        }
        else
        {
            sub_40cca0(&g_menuState.winner.unk_6bc.order[0][i], x, offset);
            sub_40cca0(&g_menuState.winner.unk_6bc.order[1][i], x, offset);
        }
        if (i > 0 && g_592630.results.places[i - 1] == g_592630.results.places[i])
            sub_40cda0(" = ", &g_menuState.winner.unk_6bc.order[0][i], 0xf4);
        else
            sub_40cda0(g_473a28[i], &g_menuState.winner.unk_6bc.order[0][i], 0xf4);
        sub_40cda0(sub_4097e0(g_592630.results.finished[i]),
                   &g_menuState.winner.unk_6bc.order[1][i], 0xf4);
    }
}

/* The drivers in order of races won. */
// FUNCTION: 0x0041e6c0
void sub_41e6c0(s16 x)
{
    s32 i;

    for (i = 0; i < g_race.carCount; i++)
    {
        sub_40cca0(&g_menuState.winner.unk_6bc.wins[0][i], x, 0);
        sub_40cca0(&g_menuState.winner.unk_6bc.wins[1][i], x, 0);
        sub_40cca0(&g_menuState.winner.unk_6bc.wins[2][i], x, 0);
        if (i > 0 && g_592630.results.wins[i - 1] == g_592630.results.wins[i])
            sub_40cda0(" = ", &g_menuState.winner.unk_6bc.wins[0][i], 0xf4);
        else
            sub_40cda0(g_473a28[i], &g_menuState.winner.unk_6bc.wins[0][i], 0xf4);
        sub_40cda0(sub_4097e0(g_592630.results.order[i]), &g_menuState.winner.unk_6bc.wins[1][i],
                   0xf4);
        sprintf(g_menuState.common.text, "WINS %d ", g_592630.results.wins[i]);
        sub_40cda0(g_menuState.common.text, &g_menuState.winner.unk_6bc.wins[2][i], 0xf4);
    }
}

/* The winner's name and picture. */
// FUNCTION: 0x0041e7b0
void sub_41e7b0(s16 x, s32 driver)
{
    sub_43c1b0(g_menuState.winner.unk_6bc.sprites, 0xf1, x - 0x73, -0x33);
    sub_43c1b0(&g_menuState.winner.unk_6bc.sprites[sub_409870(driver) + 7], 0xf4, x - 0x70, -0x30);
    sub_40cda0(sub_4097e0(driver), &g_menuState.winner.unk_6bc.nameBox, 0xf2);
    sub_43c3b0(&g_46e3e0, 0xf3, x - 0x70, 0x42);
}

// FUNCTION: 0x0041e820
void sub_41e820(void)
{
    s16 head;
    s16 in;
    s16 out;
    s32 page;

    head = sub_458060(g_menuState.winner.unk_6bc.headTween);
    in = sub_458060(g_menuState.winner.unk_6bc.inTween);
    out = sub_458060(g_menuState.winner.unk_6bc.outTween);
    sub_40cca0(&g_menuState.winner.unk_6bc.topBox, -head, 0);
    sub_40cca0(&g_menuState.winner.unk_6bc.nameBox, head, 0);
    sub_40cca0(&g_menuState.winner.unk_6bc.bottomBox, head, 0);
    sub_4323c0(&g_menuState.winner.unk_6bc.title, 0, out);
    if (g_menuState.winner.unk_6bc.page == 0xe)
        page = g_menuState.winner.unk_6bc.oldPage;
    else
        page = g_menuState.winner.unk_6bc.page;
    switch (page)
    {
    case 1:
    case 2:
    case 3:
        sub_41e7b0(head, g_592630.results.finished[0]);
        sub_41e5c0(in);
        sub_40cda0("RACE RESULTS", &g_menuState.winner.unk_6bc.topBox, 0xf4);
        if (sub_414ca0())
            sub_40cda0("WINNER", &g_menuState.winner.unk_6bc.bottomBox, 0xf4);
        break;
    case 4:
    case 5:
    case 6:
        sub_41e5c0(head);
        sub_41e6c0(in);
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        sprintf(g_menuState.common.text, "1ST TO %d WINS", sub_45ccb0(g_game->unk_2974));
        sub_40cda0(g_menuState.common.text, &g_menuState.winner.unk_6bc.topBox, 0xf4);
        sub_41e6c0(in);
        sub_41e7b0(head, g_592630.results.order[0]);
        break;
    case 11:
    case 12:
    case 13:
        sub_41e7b0(head, g_592630.results.order[0]);
        g_menuState.winner.unk_13c4.vy += 0x2d;
        g_menuState.winner.unk_13bc.vy = sub_458060(g_menuState.winner.unk_6bc.modelTween) + 0x4b;
        sub_41c850(g_menuState.winner.unk_13cc, &g_menuState.winner.unk_13bc,
                   &g_menuState.winner.unk_13c4);
        sub_41c710(&g_4cdcb0[g_menuState.winner.unk_13cc], &g_menuState.common.camera);
        sub_40cca0(&g_menuState.winner.unk_13d0, 0, head);
        sub_40cca0(&g_menuState.winner.unk_13f4, 0, in);
        if (sub_414ca0())
            sub_40cda0("CONGRATULATIONS!!!", &g_menuState.winner.unk_13f4, 0xf4);
        sprintf(g_menuState.common.text, "%s\n%s", sub_45c990(g_game->unk_2974), "WINNER");
        sub_40cda0(g_menuState.common.text, &g_menuState.winner.unk_13d0, 0xf4);
        break;
    }
    if (page)
    {
        sub_4328f0(&g_menuState.winner.unk_6bc.title, 1, 0x1800);
        sub_432560("OK", &g_menuState.winner.unk_6bc.title, 0xf4);
    }
}

// FUNCTION: 0x0041eaa0
void sub_41eaa0(s32 page)
{
    if (g_menuState.winner.unk_6bc.page == 3 || g_menuState.winner.unk_6bc.page == 9 ||
        g_menuState.winner.unk_6bc.page == 0xd)
        return;
    g_menuState.winner.unk_6bc.page = page;
    switch (page)
    {
    case 1:
        sub_458210(&g_menuState.winner.unk_6bc.headTween, 2, 0xc, 0, -0x140, 0, 1);
        sub_458210(&g_menuState.winner.unk_6bc.inTween, 2, 0xc, 0, 0x140, 0, 1);
        sub_458210(&g_menuState.winner.unk_6bc.outTween, 2, 0xc, 0, 0x140, 0, 1);
        g_menuState.winner.unk_6bc.nextPage = 2;
        sub_415640();
        break;
    case 3:
        if (g_game->gameType != 6)
        {
            sub_4557c0(6, 3);
            sub_458210(&g_menuState.winner.unk_6bc.inTween, 3, 0xc, 0, 0, 0x140, 1);
        }
        else
        {
            g_menuState.winner.unk_6bc.nextPage = 4;
        }
        sub_458210(&g_menuState.winner.unk_6bc.headTween, 3, 0xc, 0, 0, -0x140, 1);
        sub_458210(&g_menuState.winner.unk_6bc.outTween, 3, 0xc, 0, 0, 0x140, 1);
        break;
    case 4:
        sub_458210(&g_menuState.winner.unk_6bc.inTween, 0, 0xc, 0, 0xa0, 0, 1);
        sub_458210(&g_menuState.winner.unk_6bc.headTween, 0, 0xc, 0, 0, -0x90, 1);
        g_menuState.winner.unk_6bc.nextPage = 5;
        break;
    case 5:
        sub_458210(&g_menuState.winner.unk_6bc.listTween, 3, 0xc, 0, 0, 0x140, 1);
        g_menuState.winner.unk_6bc.nextPage = 6;
        break;
    case 6:
        sub_458210(&g_menuState.winner.unk_6bc.winsTween, 3, 0xc, 0, 0, 0x140, 1);
        g_menuState.winner.unk_6bc.nextPage = 7;
        if (g_netActive)
            g_592a40[g_592630.results.finished[0]].wins++;
        break;
    case 7:
        sub_458210(&g_menuState.winner.unk_6bc.headTween, 2, 0xc, 0, -0x140, 0, 1);
        sub_458210(&g_menuState.winner.unk_6bc.outTween, 2, 0xc, 0, 0x140, 0, 1);
        g_menuState.winner.unk_6bc.nextPage = 8;
        break;
    case 9:
        sub_458210(&g_menuState.winner.unk_6bc.headTween, 3, 0xc, 0, 0, -0x140, 1);
        sub_458210(&g_menuState.winner.unk_6bc.inTween, 3, 0xc, 0, 0, 0x140, 1);
        sub_458210(&g_menuState.winner.unk_6bc.outTween, 3, 0xc, 0, 0, 0x140, 1);
        sub_4557c0(6, 3);
        g_game->unk_2975++;
        if (g_game->unk_2975 >= sub_45c840(g_game->unk_2974))
            g_game->unk_2975 = 0;
        break;
    case 10:
        sub_415640();
        g_menuState.winner.unk_6bc.nextPage = 0xb;
        sub_458210(&g_menuState.winner.unk_6bc.headTween, 3, 0xc, 0, 0, -0x140, 1);
        sub_458210(&g_menuState.winner.unk_6bc.inTween, 3, 0xc, 0, 0, 0x140, 1);
        sub_458210(&g_menuState.winner.unk_6bc.outTween, 3, 0xc, 0, 0, 0x140, 1);
        sub_4557c0(6, 3);
        break;
    case 11:
        sub_458210(&g_menuState.winner.unk_6bc.headTween, 2, 0xc, 0, -0x140, 0, 1);
        sub_458210(&g_menuState.winner.unk_6bc.inTween, 2, 0xc, 0, 0x140, 0, 1);
        sub_41e490();
        g_menuState.winner.unk_6bc.nextPage = 0xc;
        break;
    case 13:
        sub_458210(&g_menuState.winner.unk_6bc.headTween, 3, 0xc, 0, 0, -0x140, 1);
        sub_458210(&g_menuState.winner.unk_6bc.inTween, 3, 0xc, 0, 0, 0x140, 1);
        sub_458210(&g_menuState.winner.unk_6bc.modelTween, 3, 0xc, 0, 0, 1000, 1);
        break;
    }
}

// FUNCTION: 0x0041ee90
s32 sub_41ee90(void)
{
    u16 buttons;
    s32 i;

    buttons = sub_409bb0(sub_450eb0(), 5);
    sub_414c80();
    sub_415230(g_menuState.winner.unk_d4, 0);
    sub_41e820();
    if (!sub_4551e0())
        return 0;
    switch (g_menuState.winner.unk_6bc.page)
    {
    case 0:
    case 1:
    case 4:
    case 7:
    case 10:
    case 11:
        if (!sub_458010(g_menuState.winner.unk_6bc.headTween) &&
            !sub_458010(g_menuState.winner.unk_6bc.inTween))
        {
            g_menuState.winner.unk_6bc.oldPage = g_menuState.winner.unk_6bc.page;
            g_menuState.winner.unk_6bc.page = 0xe;
        }
        break;
    case 2:
        if (g_netActive && (buttons & 0x140))
        {
            for (i = 0; i < g_592af0.playerCount; i++)
            {
                g_592af0.players[i].races++;
                g_592af0.players[i].points +=
                    g_46e3f0[g_592af0.playerCount - 2][g_592630.results.places[i] - 1];
            }
            sub_41eaa0(3);
        }
        break;
    case 3:
        if (!sub_458010(g_menuState.winner.unk_6bc.headTween) &&
            !sub_458010(g_menuState.winner.unk_6bc.inTween))
        {
            if (g_game->gameType != 6)
            {
                g_race.unk_dc = 1;
                return 1;
            }
            g_menuState.winner.unk_6bc.oldPage = 3;
            g_menuState.winner.unk_6bc.page = 0xe;
        }
        break;
    case 5:
    case 6:
        if (!sub_458010(g_menuState.winner.unk_6bc.listTween) &&
            !sub_458010(g_menuState.winner.unk_6bc.winsTween))
        {
            g_menuState.winner.unk_6bc.oldPage = g_menuState.winner.unk_6bc.page;
            g_menuState.winner.unk_6bc.page = 0xe;
        }
        break;
    case 8:
        if (g_netActive && (buttons & 0x140))
        {
            if (sub_45ccb0(g_game->unk_2974) <= g_592a40[g_592630.results.order[0]].wins)
                sub_41eaa0(10);
            else
                sub_41eaa0(9);
        }
        break;
    case 9:
        if (!sub_458010(g_menuState.winner.unk_6bc.headTween) &&
            !sub_458010(g_menuState.winner.unk_6bc.inTween))
            return 1;
        break;
    case 12:
        sub_45b6c0(1);
        if (g_netActive && (buttons & 0x140))
            sub_41eaa0(0xd);
        break;
    case 13:
        if (!sub_45b6c0(0))
        {
            g_race.unk_dc = 1;
            return 1;
        }
        break;
    case 14:
        if (g_netActive)
        {
            if (sub_423cb0(5000))
                sub_41eaa0(g_menuState.winner.unk_6bc.nextPage);
            sub_423c20();
        }
        break;
    }
    sub_423000(g_menuState.winner.unk_6bc.page);
    return 0;
}

// FUNCTION: 0x0041f160
void sub_41f160(void)
{
    sub_41c800();
}
