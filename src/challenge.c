/* challenge.c -- the challenge screens before a race */

#include <stdio.h>

#include "challenge.h"
#include "chalresult.h"
#include "collection.h"
#include "directx.h"
#include "draw2d.h"
#include "game.h"
#include "geometry.h"
#include "hud.h"
#include "loader.h"
#include "menu.h"
#include "menumodel.h"
#include "menustate.h"
#include "option.h"
#include "panel.h"
#include "quad.h"
#include "race.h"
#include "racehud.h"
#include "raceover.h"
#include "racescreen.h"
#include "raster.h"
#include "results.h"
#include "sound.h"
#include "text.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"
#include "standings.h"

// GLOBAL: 0x0046da48
s32 g_46da48 = 0;
// GLOBAL: 0x0046db48
u8 g_46db48[3][8] =
{
    { 255, 255, 255, 255, 255, 255, 0, 0 },
    { 76, 207, 207, 76, 76, 207, 0, 0 },
    { 72, 0, 0, 72, 72 }
};

// FUNCTION: 0x00417350
void sub_417350(s32 screen, s32 hideLeft, s32 hideRight)
{
    g_menuState.common.nextScreen = screen;
    g_menuState.common.previousScreen = g_menuState.common.screen;
    g_menuState.common.screen = 2;
    g_menuState.challenge.unk_656 = 0;
    if (hideLeft)
        sub_458210(&g_menuState.common.unk_1a6d, TWEEN_SLOW_OUT, 12, 0, 0, -320, 1);
    if (hideRight)
        sub_458210(&g_menuState.common.unk_1a6e, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
    sub_458210(&g_menuState.common.unk_1a6c, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
    sub_415460();
    if (sub_45ccc0())
        sub_45cce0();
    switch (screen)
    {
    default:
        sub_415ef0();
        break;
    case 4:
        break;
    case 5:
        if (!g_race.unk_134 && (g_game->gameType == 5 || g_game->gameType == 6 || g_game->gameType == 4))
            sub_415ef0();
        sub_415630(17);
        break;
    case 6:
        g_menuState.raceover.unk_883 = 0;
        switch (g_game->gameType)
        {
        case 0:
        case 1:
        case 2:
        case 4:
        case 6:
            if (g_menuState.common.previousScreen == 9)
            {
                g_menuState.raceover.unk_883 = 1;
                sub_415280("SELECT\nGROUP", 0);
            }
            break;
        }
        break;
    case 7:
    case 11:
        sub_415630(g_46da48 + 1);
        break;
    case 8:
        sub_415ef0();
        if (g_game->unk_2976 == 1)
            sub_415630(0);
        else
            sub_415630(20);
        break;
    case 9:
        sub_415ef0();
        sub_4557c0(6, 3);
        sub_415630(21);
        break;
    case 10:
        sub_415630(0);
        break;
    case 12:
        if (g_race.unk_dc)
            sub_458210(&g_menuState.common.unk_1a6f, TWEEN_LINEAR, 6, 6, 48, 0, 1);
        sub_4557c0(6, 3);
        sub_41d380(0);
        break;
    }
}

// FUNCTION: 0x00417560
void sub_417560(void)
{
    sub_4557c0(6, 1);
    sub_417350(9, 1, 1);
}

// FUNCTION: 0x00417590
u8 sub_417590(void)
{
    s16 x = sub_458060(g_menuState.common.unk_1a6d);
    s16 y = sub_458060(g_menuState.common.unk_1a6e);
    s32 screen;
    s32 i;

    sub_40cca0(&g_menuState.challenge.unk_2a4, 0, y);
    sub_40cca0(&g_menuState.challenge.unk_280, -x, 0);
    sub_40cca0(&g_menuState.challenge.unk_25c, x, 0);
    sub_40cca0(&g_menuState.challenge.unk_2c8, x, 0);
    for (i = 0; i < 8; i++)
    {
        sub_40cca0(&g_menuState.challenge.unk_2ec[i], y, 0);
        sub_40cca0(&g_menuState.challenge.unk_2ec[i + 8], y, 0);
        sub_40cca0(&g_menuState.challenge.unk_2ec[i + 16], y, 0);
    }
    screen = g_menuState.common.screen;
    switch (screen)
    {
    case 1:
        screen = g_menuState.common.nextScreen;
        break;
    case 2:
        screen = g_menuState.common.previousScreen;
        break;
    }
    switch (screen)
    {
    default:
        switch (g_game->gameType)
        {
        default:
            sub_41a830(screen, x, y);
            break;
        case 1:
            sub_41a480(screen, x, y);
            break;
        case 2:
        case 3:
        case 4:
        case 11:
            if (g_game->mode == 0)
                sub_41a600(screen, x, y);
            else
                sub_41a830(screen, x, y);
            break;
        case 8:
            sub_41a760(screen, x, y);
            break;
        }
        break;
    case 0:
    case 12:
        break;
    case 4:
        sub_41af70(screen, x, y);
        break;
    case 6:
        sub_419c00(screen, x, y);
        break;
    case 7:
        sub_418950(screen, x, y);
        break;
    case 8:
        sub_41a220(screen, x, y);
        break;
    case 9:
        sub_418270(screen, x, y);
        break;
    case 10:
        sub_417fe0(screen, x, y);
        break;
    case 11:
        if (sub_417830())
        {
            g_menuState.common.unk_1a60 = 0;
            g_race.unk_dc = g_menuState.common.unk_1a92 == 0;
            if (g_race.unk_dc)
            {
                sub_417350(12, 1, 1);
                break;
            }
            switch (g_game->gameType)
            {
            case 0:
            case 1:
            case 2:
            case 4:
            case 6:
                sub_408f90();
                sub_417350(6, 1, 1);
                g_menuState.raceover.unk_883 = 1;
                break;
            case 8:
                sub_408f90();
            default:
                sub_417350(12, 1, 1);
                break;
            }
        }
        break;
    }
    if (screen == 3 && g_menuState.challenge.unk_aeb != 0 && g_menuState.challenge.unk_aeb != 5 &&
        g_menuState.challenge.unk_aeb != 6)
        sub_4179b0();
    sub_4551e0();
}

// FUNCTION: 0x00417830
s32 sub_417830(void)
{
    s16 x = sub_458060(g_menuState.common.unk_1a6c);
    char *text = "";

    switch (g_game->gameType)
    {
    case 0:
        text = "RACE THE\nCHALLENGE\nAGAIN?";
        break;
    case 1:
        text = "RACE ANOTHER\nHEAD-TO-HEAD\nTOURNAMENT?";
        break;
    case 2:
        text = "RACE ANOTHER\nTIME-TRIAL CHALLENGE?";
        break;
    case 3:
    case 5:
    case 9:
    case 11:
        text = "RACE ANOTHER\nCOURSE?";
        break;
    case 4:
        text = "RACE ANOTHER\nTIME-TRIAL TOURNAMENT?";
        break;
    case 6:
        text = "RACE ANOTHER\nTOURNAMENT?";
        break;
    case 8:
        text = "RACE ANOTHER\nKNOCKOUT TOURNAMENT?";
        break;
    }
    sub_40cda0(text, &g_menuState.challenge.unk_2a4, 0xf4);
    sub_4323c0(&g_menuState.challenge.unk_194, 0, x);
    sub_4323c0(&g_menuState.challenge.unk_1d4, 0, x);
    sub_4328f0(&g_menuState.challenge.unk_194, g_menuState.common.unk_1a92, 0x1800);
    sub_4328f0(&g_menuState.challenge.unk_1d4, g_menuState.common.unk_1a92 == 0, 0x1800);
    sub_432560("YES", &g_menuState.challenge.unk_194, 0xf4);
    sub_432560("NO", &g_menuState.challenge.unk_1d4, 0xf4);
    if (g_menuState.common.screen == 11 && sub_417960())
        return 1;
    return 0;
}

// FUNCTION: 0x00417960
s32 sub_417960(void)
{
    u16 buttons = sub_450eb0();

    if (buttons & 0x140)
    {
        sub_415420();
        return 1;
    }
    if (g_menuState.common.unk_1a92)
    {
        if (buttons & 2)
        {
            g_menuState.common.unk_1a92 = 0;
            sub_415400();
        }
    }
    else if (buttons & 1)
    {
        g_menuState.common.unk_1a92 = 1;
        sub_415400();
    }
    return 0;
}

/* Unlock notice: the new car spins in, with its level number. */
// FUNCTION: 0x004179b0
void sub_4179b0(void)
{
    SVECTOR position;

    switch (g_menuState.challenge.unk_aeb)
    {
    case 1:
        if (sub_458010(g_menuState.challenge.unk_aee))
        {
            g_menuState.challenge.unk_ac0 = sub_458060(g_menuState.challenge.unk_aee);
        }
        else
        {
            sub_417c30();
            sub_458210(&g_menuState.challenge.unk_aef, TWEEN_LINEAR, 12, 0, 0x3555, 0x444, 1);
            g_menuState.challenge.unk_aeb = 2;
        }
        break;
    case 2:
        if (sub_458010(g_menuState.challenge.unk_aef))
        {
            g_menuState.challenge.unk_164.vz = sub_458060(g_menuState.challenge.unk_aef);
        }
        else
        {
            sub_40cd30(&g_menuState.challenge.unk_ac4, &g_517650, 1, 1, -160, 56, 320, 12);
            g_menuState.challenge.unk_aeb = 3;
        }
        break;
    case 3:
        if (sub_450eb0() & 0x140)
        {
            g_menuState.challenge.unk_aeb = 4;
            sub_458210(&g_menuState.challenge.unk_aee, TWEEN_LINEAR, 12, 0, 0x444, 0x3555, 1);
            sub_458210(&g_menuState.challenge.unk_aef, TWEEN_LINEAR, 12, 0, 0x444, 0x3555, 1);
        }
        sprintf(g_menuState.common.text, "LEVEL %d", g_menuState.challenge.unk_ae9);
        sub_40cda0(g_menuState.common.text, &g_menuState.challenge.unk_ac4, 0);
        if (sub_414ca0())
            sub_43c1b0(&g_menuState.challenge.unk_64c[1], 0,
                       -(g_menuState.challenge.unk_64c[1].size.w >> 1), -80);
        break;
    case 4:
        if (!sub_458010(g_menuState.challenge.unk_aee) &&
            !sub_458010(g_menuState.challenge.unk_aef))
        {
            g_menuState.challenge.unk_aeb = 5;
        }
        else
        {
            g_menuState.challenge.unk_164.vz = sub_458060(g_menuState.challenge.unk_aef);
            g_menuState.challenge.unk_ac0 = sub_458060(g_menuState.challenge.unk_aee);
        }
        break;
    }
    if (g_menuState.challenge.unk_aeb == 1 || g_menuState.challenge.unk_aeb == 2 ||
        g_menuState.challenge.unk_aeb == 3 ||
        g_menuState.challenge.unk_aeb == 4)
    {
        sub_417ce0(g_menuState.challenge.unk_abc, g_menuState.challenge.unk_ac0);
        g_menuState.challenge.unk_15c.vz += 45;
        g_menuState.challenge.unk_abc -= 2;
    }
    SetGeomOffset(g_4734d8 / 2, g_4734dc / 2);
    if (g_menuState.challenge.unk_aeb == 2 || g_menuState.challenge.unk_aeb == 3 ||
        g_menuState.challenge.unk_aeb == 4)
    {
        position.vx = g_menuState.challenge.unk_164.vx;
        position.vy = g_menuState.challenge.unk_164.vy;
        position.vz = g_menuState.challenge.unk_164.vz - 20;
        sub_41c850(g_menuState.challenge.unk_178, &position, &g_menuState.challenge.unk_15c);
        sub_41c710(g_menuState.challenge.unk_14c, &g_menuState.common.camera);
    }
}

// FUNCTION: 0x00417c30
void sub_417c30(void)
{
    SVECTOR position;
    worldObject_t *models = g_4cdcb0;
    worldObject_t *model;

    sub_41b780();
    sub_4085f0();
    g_race.unk_3d0 = 0x800;
    g_race.unk_3d4 = 0;
    sub_41c470();
    g_menuState.challenge.unk_164.vx = position.vx = 0;
    g_menuState.challenge.unk_164.vy = position.vy = 60;
    g_menuState.challenge.unk_164.vz = position.vz = 0x3555;
    g_menuState.challenge.unk_15c.vx = -682;
    g_menuState.challenge.unk_15c.vy = 0;
    g_menuState.challenge.unk_15c.vz = 0;
    g_menuState.challenge.unk_178 =
        sub_41c380(0x80, &position, &g_menuState.challenge.unk_15c, 0, 0, 1);
    model = &models[g_menuState.challenge.unk_178];
    models[g_menuState.challenge.unk_178].unk_54 = 0;
    g_menuState.challenge.unk_14c = model;
}

/* The sunburst behind the unlocked car. */
// FUNCTION: 0x00417ce0
void sub_417ce0(s16 angle, s32 distance)
{
    poly_t quad;
    MATRIX matrix;
    s32 flag;
    s32 colours[4];
    SVECTOR rotation = {0, 0, (angle << 12) / 360};
    VECTOR translation = {0, 0, distance};
    s32 i;

    g_menuState.challenge.unk_aec = (g_menuState.challenge.unk_aec + 1) % 32;
    if (g_4734c8)
    {
        s32 r, g, b;

        r = sub_417fa0(g_46db48[0] + 1);
        g = sub_417fa0(g_46db48[1] + 1);
        b = sub_417fa0(g_46db48[2] + 1);
        colours[3] = 0xff000000 | (r << 16) | (g << 8) | b;
        r = sub_417fa0(g_46db48[0]);
        g = sub_417fa0(g_46db48[1]);
        b = sub_417fa0(g_46db48[2]);
        colours[0] = 0xff000000 | (r << 16) | (g << 8) | b;
        colours[1] = 0xff000000 | (r << 16) | (g << 8) | b;
        colours[2] = 0xff000000 | (r << 16) | (g << 8) | b;
    }
    SetGeomOffset(0, 0);
    RotMatrix(&rotation, &matrix);
    TransMatrix(&matrix, &translation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    for (i = 0; i < 64; i++)
    {
        RotTransPers(&g_menuState.challenge.unk_6bc.points[i], &g_5445a0,
                     &g_menuState.challenge.unk_6bc.screen[i].vx,
                     &flag);
        g_menuState.challenge.unk_6bc.screen[i].vy =
            g_menuState.challenge.unk_6bc.screen[i].vy * 3 / 4;
    }
    quad.corners[0].texture = 0x40;
    quad.cornerCount = 4;
    quad.corners[4].vertex = quad.corners[0].vertex = 0;
    quad.corners[1].vertex = 2;
    quad.corners[2].vertex = 1;
    quad.corners[3].vertex = 3;
    g_7ad8c0[0].z = g_7ad8c0[1].z = g_7ad8c0[2].z = g_7ad8c0[3].z = 0x898;
    g_7ad8c0[3].pos.x = g_4734d8 / 2;
    g_7ad8c0[3].pos.y = g_4734dc / 2;
    for (i = 0; i < 64; i += 2)
    {
        g_7ad8c0[0].pos.x = g_menuState.challenge.unk_6bc.screen[i].vx + g_4734d8 / 2;
        g_7ad8c0[0].pos.y = g_menuState.challenge.unk_6bc.screen[i].vy + g_4734dc / 2;
        g_7ad8c0[1].pos.x = g_menuState.challenge.unk_6bc.screen[(i + 2) % 64].vx + g_4734d8 / 2;
        g_7ad8c0[1].pos.y = g_menuState.challenge.unk_6bc.screen[(i + 2) % 64].vy + g_4734dc / 2;
        g_7ad8c0[2].pos.x = g_menuState.challenge.unk_6bc.screen[(i + 1) % 64].vx + g_4734d8 / 2;
        g_7ad8c0[2].pos.y = g_menuState.challenge.unk_6bc.screen[(i + 1) % 64].vy + g_4734dc / 2;
        if (g_4734c8)
            sub_443590(&quad, g_7ad8c0, colours);
        else
            sub_40ad00(&quad);
    }
}

// FUNCTION: 0x00417fa0
u8 sub_417fa0(u8 *ramp)
{
    s32 i = g_menuState.challenge.unk_aec >> 3;

    return ramp[i] + (ramp[i + 1] - ramp[i]) * (g_menuState.challenge.unk_aec & 7) / 8;
}
