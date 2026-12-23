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
    g_51b60e = screen;
    g_51b60c = g_51b60d;
    g_51b60d = 2;
    g_challenge_51a1ce = 0;
    if (hideLeft)
        sub_458210(&g_51b5e5, TWEEN_SLOW_OUT, 12, 0, 0, -320, 1);
    if (hideRight)
        sub_458210(&g_51b5e6, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
    sub_458210(&g_51b5e4, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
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
        g_challenge_51a3fb = 0;
        switch (g_game->gameType)
        {
        case 0:
        case 1:
        case 2:
        case 4:
        case 6:
            if (g_51b60c == 9)
            {
                g_challenge_51a3fb = 1;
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
            sub_458210(&g_51b5e7, TWEEN_LINEAR, 6, 6, 48, 0, 1);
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
    s16 x = sub_458060(g_51b5e5);
    s16 y = sub_458060(g_51b5e6);
    s32 screen;
    s32 i;

    sub_40cca0(&g_challenge_519e1c, 0, y);
    sub_40cca0(&g_challenge_519df8, -x, 0);
    sub_40cca0(&g_challenge_519dd4, x, 0);
    sub_40cca0(&g_challenge_519e40, x, 0);
    for (i = 0; i < 8; i++)
    {
        sub_40cca0(&g_challenge_519e64[i], y, 0);
        sub_40cca0(&g_challenge_519e64[i + 8], y, 0);
        sub_40cca0(&g_challenge_519e64[i + 16], y, 0);
    }
    screen = g_51b60d;
    switch (screen)
    {
    case 1:
        screen = g_51b60e;
        break;
    case 2:
        screen = g_51b60c;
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
            g_51b5d8 = 0;
            g_race.unk_dc = g_51b60a == 0;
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
                g_challenge_51a3fb = 1;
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
    if (screen == 3 && g_challenge_51a663 != 0 && g_challenge_51a663 != 5 &&
        g_challenge_51a663 != 6)
        sub_4179b0();
    sub_4551e0();
}

// FUNCTION: 0x00417830
s32 sub_417830(void)
{
    s16 x = sub_458060(g_51b5e4);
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
    sub_40cda0(text, &g_challenge_519e1c, 0xf4);
    sub_4323c0(&g_challenge_519d0c, 0, x);
    sub_4323c0(&g_challenge_519d4c, 0, x);
    sub_4328f0(&g_challenge_519d0c, g_51b60a, 0x1800);
    sub_4328f0(&g_challenge_519d4c, g_51b60a == 0, 0x1800);
    sub_432560("YES", &g_challenge_519d0c, 0xf4);
    sub_432560("NO", &g_challenge_519d4c, 0xf4);
    if (g_51b60d == 11 && sub_417960())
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
    if (g_51b60a)
    {
        if (buttons & 2)
        {
            g_51b60a = 0;
            sub_415400();
        }
    }
    else if (buttons & 1)
    {
        g_51b60a = 1;
        sub_415400();
    }
    return 0;
}

/* Unlock notice: the new car spins in, with its level number. */
// FUNCTION: 0x004179b0
void sub_4179b0(void)
{
    SVECTOR position;

    switch (g_challenge_51a663)
    {
    case 1:
        if (sub_458010(g_challenge_51a666))
        {
            g_challenge_51a638 = sub_458060(g_challenge_51a666);
        }
        else
        {
            sub_417c30();
            sub_458210(&g_challenge_51a667, TWEEN_LINEAR, 12, 0, 0x3555, 0x444, 1);
            g_challenge_51a663 = 2;
        }
        break;
    case 2:
        if (sub_458010(g_challenge_51a667))
        {
            g_challenge_519cdc.vz = sub_458060(g_challenge_51a667);
        }
        else
        {
            sub_40cd30(&g_challenge_51a63c, &g_517650, 1, 1, -160, 56, 320, 12);
            g_challenge_51a663 = 3;
        }
        break;
    case 3:
        if (sub_450eb0() & 0x140)
        {
            g_challenge_51a663 = 4;
            sub_458210(&g_challenge_51a666, TWEEN_LINEAR, 12, 0, 0x444, 0x3555, 1);
            sub_458210(&g_challenge_51a667, TWEEN_LINEAR, 12, 0, 0x444, 0x3555, 1);
        }
        sprintf(g_519bd2, "LEVEL %d", g_challenge_51a661);
        sub_40cda0(g_519bd2, &g_challenge_51a63c, 0);
        if (sub_414ca0())
            sub_43c1b0(&g_challenge_51a1c4[1], 0, -(g_challenge_51a1c4[1].size.w >> 1), -80);
        break;
    case 4:
        if (!sub_458010(g_challenge_51a666) && !sub_458010(g_challenge_51a667))
        {
            g_challenge_51a663 = 5;
        }
        else
        {
            g_challenge_519cdc.vz = sub_458060(g_challenge_51a667);
            g_challenge_51a638 = sub_458060(g_challenge_51a666);
        }
        break;
    }
    if (g_challenge_51a663 == 1 || g_challenge_51a663 == 2 || g_challenge_51a663 == 3 ||
        g_challenge_51a663 == 4)
    {
        sub_417ce0(g_challenge_51a634, g_challenge_51a638);
        g_challenge_519cd4.vz += 45;
        g_challenge_51a634 -= 2;
    }
    SetGeomOffset(g_4734d8 / 2, g_4734dc / 2);
    if (g_challenge_51a663 == 2 || g_challenge_51a663 == 3 || g_challenge_51a663 == 4)
    {
        position.vx = g_challenge_519cdc.vx;
        position.vy = g_challenge_519cdc.vy;
        position.vz = g_challenge_519cdc.vz - 20;
        sub_41c850(g_challenge_519cf0, &position, &g_challenge_519cd4);
        sub_41c710(g_challenge_519cc4, &g_519b78);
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
    g_challenge_519cdc.vx = position.vx = 0;
    g_challenge_519cdc.vy = position.vy = 60;
    g_challenge_519cdc.vz = position.vz = 0x3555;
    g_challenge_519cd4.vx = -682;
    g_challenge_519cd4.vy = 0;
    g_challenge_519cd4.vz = 0;
    g_challenge_519cf0 = sub_41c380(0x80, &position, &g_challenge_519cd4, 0, 0, 1);
    model = &models[g_challenge_519cf0];
    models[g_challenge_519cf0].unk_54 = 0;
    g_challenge_519cc4 = model;
}

/* The sunburst behind the unlocked car. */
/* Not matched yet: registers used to build the two colours, induction variable of the projection loop and
 * two registers in the drawing loop. */
// STUB: 0x00417ce0
void sub_417ce0(s16 angle, s32 distance)
{
    poly_t quad;
    MATRIX matrix;
    s32 flag;
    VECTOR translation;
    s32 colours[4];
    SVECTOR rotation;
    s32 i;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = (angle << 12) / 360;
    translation.vx = 0;
    translation.vy = 0;
    translation.vz = distance;
    rotation.pad = 0;
    g_challenge_51a664 = (g_challenge_51a664 + 1) % 32;
    if (g_4734c8)
    {
        s32 g;
        s32 c;

        c = (sub_417fa0(g_46db48[0] + 1) | 0xff00) << 16;
        g = sub_417fa0(g_46db48[1] + 1);
        c |= (g << 8) | sub_417fa0(g_46db48[2] + 1);
        colours[3] = c;
        c = (sub_417fa0(g_46db48[0]) | 0xff00) << 16;
        g = sub_417fa0(g_46db48[1]);
        c |= (g << 8) | sub_417fa0(g_46db48[2]);
        colours[0] = colours[1] = colours[2] = c;
    }
    SetGeomOffset(0, 0);
    RotMatrix(&rotation, &matrix);
    TransMatrix(&matrix, &translation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    for (i = 0; i < 64; i++)
    {
        SVECTOR *out = &g_challenge_51a434[i];

        RotTransPers(&g_challenge_51a234[i], &g_5445a0, &out->vx, &flag);
        out->vy = out->vy * 3 / 4;
    }
    quad.corners[0].texture = 0x40;
    quad.cornerCount = 4;
    quad.corners[1].vertex = 2;
    quad.corners[0].vertex = 0;
    g_7ad8c0[0].z = g_7ad8c0[1].z = g_7ad8c0[2].z = g_7ad8c0[3].z = 0x898;
    quad.corners[2].vertex = 1;
    quad.corners[3].vertex = 3;
    quad.corners[4].vertex = 0;
    g_7ad8c0[3].pos.x = g_4734d8 / 2;
    g_7ad8c0[3].pos.y = g_4734dc / 2;
    for (i = 0; i < 64; i += 2)
    {
        g_7ad8c0[0].pos.x = g_challenge_51a434[i].vx + g_4734d8 / 2;
        g_7ad8c0[0].pos.y = g_challenge_51a434[i].vy + g_4734dc / 2;
        g_7ad8c0[1].pos.x = g_challenge_51a434[(i + 2) % 64].vx + g_4734d8 / 2;
        g_7ad8c0[1].pos.y = g_challenge_51a434[(i + 2) % 64].vy + g_4734dc / 2;
        g_7ad8c0[2].pos.x = g_challenge_51a434[(i + 1) % 64].vx + g_4734d8 / 2;
        g_7ad8c0[2].pos.y = g_challenge_51a434[(i + 1) % 64].vy + g_4734dc / 2;
        if (g_4734c8)
            sub_443590(&quad, g_7ad8c0, colours);
        else
            sub_40ad00(&quad);
    }
}

// FUNCTION: 0x00417fa0
u8 sub_417fa0(u8 *ramp)
{
    s32 i = g_challenge_51a664 >> 3;

    return ramp[i] + (ramp[i + 1] - ramp[i]) * (g_challenge_51a664 & 7) / 8;
}
