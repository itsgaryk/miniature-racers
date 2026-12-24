/* frontend.c -- setting up a race */

#include <string.h>

#include "trackobj.h"
#include "carphys.h"
#include "course.h"
#include "draw2d.h"
#include "comm_local.h"
#include "challenge.h"
#include "menustate.h"
#include "race.h"
#include "objectpool.h"
#include "game.h"
#include "tween.h"
#include "netmsg.h"
#include "gamemath.h"
#include "geometry.h"
#include "racesetup.h"
#include "squarefx.h"
#include "table.h"
#include "quad.h"
#include "sprite.h"
#include "chalresult.h"
#include "option.h"
#include "frontend.h"
#include "music.h"
#include "loader.h"
#include "car.h"
#include "panel.h"
#include "menumodel.h"
#include "scene.h"
#include "hud.h"
#include "sound.h"
#include "text.h"
#include "titlebar.h"
#include "trackcol.h"
#include "ttresult.h"
#include "directx.h"
#include "winner.h"
#include "ctrlsel.h"
#include "standings.h"
#include "menu.h"

// GLOBAL: 0x004705a8
SVECTOR g_4705a8 = { 0, 0, 0, 0 };
// GLOBAL: 0x004705b0
SVECTOR g_4705b0 = { 0, 0, 0, 0 };
// GLOBAL: 0x004705b8
u8 g_4705b8[8][2] =
{
    { 252, 254 },
    { 2, 1 },
    { 254, 255 },
    { 254, 254 },
    { 0, 0 },
    { 252, 244 },
    { 252, 254 },
    { 254, 255 }
};
// GLOBAL: 0x00470650
s16 g_470650[2] = { -138, 10 };
// GLOBAL: 0x00470654
s16 g_470654[2] = { -104, 16 };
// GLOBAL: 0x00470658
u8 g_470658[8][3] =
{
    { 0, 5, 6 },
    { 5, 6, 4 },
    { 6, 4, 7 },
    { 4, 7, 1 },
    { 7, 1, 2 },
    { 1, 2, 3 },
    { 0, 0, 0 },
    { 0, 0, 0 }
};
// GLOBAL: 0x00470670
u8 g_470670[6][5] =
{
    { 4, 6, 5, 0, 7 },
    { 7, 4, 5, 0, 1 },
    { 1, 4, 6, 5, 7 },
    { 2, 1, 4, 6, 7 },
    { 3, 1, 7, 6, 4 },
    { 3, 2, 1, 7, 4 }
};
// GLOBAL: 0x00470690
s32 g_470690 = 0;
// GLOBAL: 0x004706a0
u16 g_4706a0[12] = { 16, 16, 16, 16, 16, 16, 16, 16, 17, 18, 1, 2 };

// GLOBAL: 0x0058fcd8
s32 g_58fcd8;
// GLOBAL: 0x0058fcdc
s32 g_58fcdc;

// GLOBAL: 0x0051b794
s32 g_51b794;

// GLOBAL: 0x00517694
menuPage_t g_menuPage;
// GLOBAL: 0x00519b1c
u8 g_519b1c;
// GLOBAL: 0x00519b1d
u8 g_519b1d;
// GLOBAL: 0x00519b27
u8 g_519b27;
// GLOBAL: 0x00519b28
s8 g_519b28;
// GLOBAL: 0x00519b29
s8 g_519b29;
// GLOBAL: 0x00519b64
s32 g_519b64;
// GLOBAL: 0x00519b78
menuState_t g_menuState;

// FUNCTION: 0x00434240
void sub_434240(void)
{
    s32 j, track, i;

    switch (g_game->gameType)
    {
    case 0:
        i = 0;
        g_game->players[0].character = g_game->unk_2977;
        for (j = 1; j < g_race.carCount; j++)
        {
            do
                track = g_470670[g_game->unk_2974][i++];
            while (sub_409870(0) == track);
            g_game->players[j].character = track;
        }
        break;
    case 1:
        if (g_51b610 != g_race.track)
        {
            g_game->players[0].character = g_game->unk_2977;
            do
            {
                g_470690 = (g_470690 + 1) % 3;
                track = g_470658[g_game->unk_2974][g_470690];
            } while (sub_409870(0) == track);
            g_game->players[1].character = track;
        }
        break;
    case 10:
        g_menuState.course.unk_305 = 6;
        sub_458210(&g_menuState.frontend.unk_cd2, TWEEN_LINEAR, 12, 50, 48, 0, 1);
        sub_458210(&g_menuState.course.unk_304, TWEEN_LINEAR, 50, 0, 0, 0, 0);
        sub_45eed0(g_46da48 + 2, 0);
        break;
    }
}

/* Not matched yet: the loop counter and the two induction pointers are in different registers. */
// FUNCTION: 0x004343a0
void sub_4343a0(void)
{
    race_t *race = &g_race;
    textBox_t *boxes = g_menuState.ladder.unk_328;
    preview_t *previews = g_menuState.frontend.unk_3ac;
    s32 i, n, start, car;
    preview_t *preview;

    sub_43cb00();
    sub_4098f0();
    sub_41b780();
    sub_4085f0();
    race->unk_3d4 = 0;
    race->unk_3d0 = 0x800;
    race->unk_3e4 = race->unk_3d8 = 500;
    race->unk_3dc = 1800;
    race->unk_3e0 = 800;
    sub_41c470();

    for (i = 0; i < race->carCount; i++)
    {
        preview = &previews[i];
        sub_434840(i);
        preview->positionX = 0;
        preview->positionY = 0;
        preview->tileX = 0;
        preview->tileY = 0;
        preview->car = i;
        preview->unk_54 = -1;
        preview->timer = 0;
        preview->ref = &g_menuState.frontend.unk_b88[i];
        g_menuState.frontend.unk_b88[i].x = 0;
        preview->ref->y = 0;
        preview->ref->z = 500;
        preview->ref->angle.vx = -0x200;
        preview->ref->angle.vy = 0;
        preview->ref->angle.vz = 0;
        preview->ref->scaleX = 0xc00;
        preview->ref->scaleY = 0xc00;
        preview->ref->scaleZ = 0xc00;
        if (g_game->gameType == 11 || g_game->gameType == 3 || g_game->gameType == 4)
        {
            sub_434810();
            preview->sprite = &g_menuState.frontend.unk_1b0[sub_409870(0)];
            preview->name = sub_4097e0(0);
            if (g_game->unk_29a3)
            {
                preview->state = 3;
                preview->scale = 0x1000;
            }
            else
            {
                preview->state = 0;
                preview->scale = 0x400;
            }
        }
        else
        {
            preview->scale = 0x400;
            preview->name = sub_4097e0(i);
            preview->state = 0;
            if (g_game->mode == 2)
                preview->sprite = &g_menuState.frontend.unk_1b0[i / 2 + 1];
            else
                preview->sprite = &g_menuState.frontend.unk_1b0[sub_409870(i)];
        }
        preview->unk_86 = 0;
        preview->unk_87 = sub_409b00() % 4 + 4;
        sub_40cd30(&preview->label, &g_51763c, 1, 0, 0, -1, 64, 88);
        sub_40cbe0(&preview->label, 0x80, 0x80, 0x80, 0, 0x1000);
    }

    switch (g_game->gameType)
    {
    case 2:
    case 3:
    case 4:
    case 11:
        sub_40cd30(&g_menuState.frontend.unk_330, &g_517678, 1, 1, 28, 35, 64, 16);
        sub_40cd30(&g_menuState.frontend.unk_30c, &g_51763c, 1, 1, 28, 56, 64, 12);
        sub_40cd30(&g_menuState.frontend.unk_378, &g_51763c, 1, 1, -128, 68, 128, 12);
        sub_40cd30(&g_menuState.frontend.unk_354, &g_517650, 1, 1, -128, 88, 128, 16);
        break;
    case 9:
        sub_40cd30(&boxes[0], &g_51763c, 1, 1, -32, -56, 64, 64);
        g_menuState.frontend.unk_3aa = 0;
        break;
    }

    n = 0;
    if (race->unk_130)
    {
        start = sub_409b00();
        for (i = 0; i < 4; i++)
        {
            car = (i + start) % 8;
            g_game->players[i].character = car;
            g_game->players[i].controller = car;
            g_game->players[i].team = 0;
        }
    }

    if (g_game->gameType == 9)
    {
        race->carCount = g_game->playerCount;
        sub_4043a0();
        sub_414c20();
        race->carCount = 2;
    }
    else
    {
        sub_4043a0();
        sub_414c20();
    }

    for (i = 0; i < race->carCount; i++)
        sub_434770(&g_menuState.frontend.unk_3ac[i], g_game->players[i].team,
                   g_game->players[i].controller);
}

// FUNCTION: 0x00434770
void sub_434770(preview_t *preview, s32 unused1, s32 unused2)
{
    SVECTOR position = {-1000, 0, 500};
    s32 model;

    preview->speed = 0;
    preview->height = 0;
    preview->rise = 0;
    preview->bounce = 0;
    preview->heading = 180;
    model = sub_41c380(preview->car * 2 + 0x80, &position, &preview->ref->angle, 0, 0, 1);
    preview->model = model;
    preview->ref->model = &g_4cdcb0[model];
    g_4cdcb0[preview->model].unk_54 = 300;
}

// FUNCTION: 0x00434810
void sub_434810(void)
{
    g_game->players[0].character = g_game->unk_2988[g_game->unk_29a2];
    g_game->players[0].controller = sub_409870(0);
}

// FUNCTION: 0x00434840
void sub_434840(s32 i)
{
    preview_t *preview = &g_menuState.frontend.unk_3ac[i];
    s16 x, y;

    switch (g_game->mode)
    {
    case 0:
    case 1:
    case 3:
    case 4:
        switch (g_game->gameType)
        {
        case 2:
        case 3:
        case 4:
        case 11:
            x = -96;
            y = -24;
            break;
        case 9:
            if (i == 0)
            {
                x = -96;
                y = -48;
            }
            else
            {
                x = 32;
                y = -48;
            }
            break;
        default:
            if (g_race.carCount <= 4)
            {
                x = sub_434a90(i, g_race.carCount, 64, 10);
                y = sub_434a90(0, 1, 88, 16) + 16;
            }
            else if (i < g_race.carCount / 2)
            {
                x = sub_434a90(i, g_race.carCount / 2, 64, 10);
                y = sub_434a90(0, 2, 88, 16);
            }
            else
            {
                x = sub_434a90(i - g_race.carCount / 2, g_race.carCount - g_race.carCount / 2, 64, 10);
                y = sub_434a90(1, 2, 88, 16);
            }
            break;
        }
        break;
    case 2:
        switch (g_race.carCount)
        {
        case 4:
            x = g_470650[i / 2] + (i & 1) * 65;
            y = -24;
            break;
        case 6:
            if (i < 2)
                x = (g_470650[1] + g_470650[0]) / 2 + (i & 1) * 65;
            else
                x = g_470650[(i + 2) / 2 & 1] + (i & 1) * 65;
            y = g_470654[(i + 2) / 4];
            break;
        case 8:
            x = g_470650[i / 2 & 1] + (i & 1) * 65;
            y = g_470654[i / 4];
            break;
        }
        break;
    }
    preview->x = x + 160;
    preview->y = y + 120;
    if (g_game->gameType == 9)
    {
        preview->width = 64;
        preview->boxHeight = 56;
    }
    else
    {
        preview->width = 64;
        preview->boxHeight = 88;
    }
}

// FUNCTION: 0x00434a90
s32 sub_434a90(s32 index, s32 count, s16 size, s16 gap)
{
    return (size + gap) * index + ((1 - count) * gap - count * size) / 2;
}

// FUNCTION: 0x00434ac0
void sub_434ac0(void)
{
    sub_41c930();
    sub_40cf90();
    sub_43f780();
    sub_4558d0();
    sub_427d00(g_race.track);
    sub_429770();
    g_58fcdc = g_race.unk_3d4;
    g_58fcd8 = g_race.unk_3d0;
    if (g_race.unk_130 == 0 && g_game->gameType == 10 && g_race.unk_dc != 0)
        return;

    memcpy(&g_menuState, g_spritePool, sizeof(g_menuState));
    if (g_game->gameType == 9)
        g_menuState.frontend.unk_cd5 = g_game->playerCount;
    sub_41b780();
    sub_4085f0();
    sub_458410();
    sub_458210(&g_menuState.frontend.unk_cd2, TWEEN_LINEAR, 1, 0, 48, 48, 0);
    if (g_race.unk_130 == 0)
    {
        sub_415630(g_46da48);
        sub_415640();
    }
    sub_414cc0();
    if (g_game->gameType == 8 || g_51b610 != g_race.track)
    {
        sub_4151b0(0);
        sub_435090();
        sub_40cd30(&g_menuState.frontend.unk_d8, &g_51763c, 2, 0, -160, -70, 304, 12);
        sub_40cd30(&g_menuState.frontend.unk_fc, &g_517650, 1, 1, -136, 98, 272, 16);
        sub_40cd30(&g_menuState.frontend.unk_120, &g_51763c, 0, 2, -144, -28, 96, 128);
        sub_40cd30(&g_menuState.frontend.unk_144, &g_51763c, 0, 2, -144, -29, 96, 128);
        sub_40cd30(&g_menuState.frontend.unk_168, &g_51763c, 2, 2, 48, -28, 96, 128);
        sub_40cd30(&g_menuState.frontend.unk_18c, &g_51763c, 2, 2, 48, -29, 96, 128);
    }
    else
    {
        switch (g_game->gameType)
        {
        case 0:
        case 1:
        case 2:
        case 6:
            sub_435090();
            break;
        case 3:
        case 4:
            if (g_game->mode != 0 && g_game->unk_29a3 != 0)
            {
                sub_435090();
                sub_415630(0);
                sub_415640();
                sub_415630(g_46da48);
                sub_415640();
            }
            break;
        }
    }
    g_menuState.frontend.unk_24 = 0;
    g_menuState.frontend.unk_cd8 = 0;
    g_menuState.frontend.unk_cde = 0;
    g_menuState.frontend.unk_cd9 = 1;

    if (g_race.unk_130)
    {
        g_menuState.frontend.unk_cdc = 0;
        sub_458210(&g_menuState.frontend.unk_cd0, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
        sub_458210(&g_menuState.frontend.unk_cd1, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
        sub_4343a0();
        sub_458210(&g_menuState.frontend.unk_cd2, TWEEN_LINEAR, 6, 6, 48, 0, 1);
        sub_4557c0(6, 3);
        g_race.humanCount = 0;
        g_race.unk_e4 = 0;
        g_race.unk_e8 = 0;
        g_race.carCount = 4;
        g_game->unk_6b = 1;
    }
    else
    {
        sub_435870();
        if (g_game->gameType == 8)
        {
            sub_4352e0();
        }
        else if (g_race.unk_e8 != 0 && g_game->unk_29a3 != 0)
        {
            sub_458210(&g_menuState.frontend.unk_cd0, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
            sub_458210(&g_menuState.frontend.unk_cd2, TWEEN_LINEAR, 12, 0, 0, 48, 1);
            sub_4557c0(5, 3);
            sub_4343a0();
            sub_4357e0();
            sub_435030();
        }
        else
        {
            switch (g_game->mode)
            {
            case 0:
                sub_434240();
                break;
            case 3:
                if (g_game->gameType == 9)
                    g_race.humanCount = g_race.carCount = 2;
                break;
            }
            if (g_game->gameType == 10)
            {
                sub_458210(&g_menuState.frontend.unk_cd1, TWEEN_SLOW_OUT, 12, 50, 0, 320, 1);
                sub_458210(&g_menuState.frontend.unk_cd0, TWEEN_SLOW_OUT, 12, 50, 0, 320, 1);
            }
            else
            {
                if (g_51b610 == g_race.track)
                {
                    if (g_game->gameType != 0)
                    {
                        sub_458210(&g_menuState.frontend.unk_cd0, TWEEN_LINEAR, 1, 0, 320, 320, 1);
                        sub_458210(&g_menuState.frontend.unk_cd1, TWEEN_LINEAR, 1, 0, 320, 320, 1);
                        if (g_game->gameType == 1 || g_game->gameType == 2 ||
                            (g_game->gameType == 6 && g_race.carCount <= 4))
                            sub_4557c0(5, 3);
                        else if (sub_434ff0())
                            sub_4557c0(5, 1);
                    }
                }
                else
                {
                    sub_458210(&g_menuState.frontend.unk_cd0, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
                    sub_458210(&g_menuState.frontend.unk_cd1, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
                }
                sub_4343a0();
                sub_415460();
            }
            g_menuState.frontend.unk_cdc = 0;
        }
    }

    if (g_race.unk_130 == 0 && (!sub_434ff0() || g_game->gameType == 10) && sub_433ca0(0) &&
        g_51b610 != g_race.track)
        sub_4557c0(6, 3);
}

// FUNCTION: 0x00434ff0
s32 sub_434ff0(void)
{
    if (g_game->gameType != 0 &&
        (g_game->gameType == 9 || g_game->gameType == 8 || g_game->gameType == 3 ||
         g_game->gameType == 4 || g_game->gameType == 2 || g_game->gameType == 11 || g_race.carCount <= 4))
        return 1;
    return 0;
}

// FUNCTION: 0x00435030
void sub_435030(void)
{
    sub_458210(&g_menuState.frontend.unk_309, TWEEN_LINEAR, 12, 0, 0x1800, 0, 1);
    sub_458210(&g_menuState.frontend.unk_308, TWEEN_SLOW_IN, 12, 0, 150, 0, 1);
    sub_458210(&g_menuState.frontend.unk_3ac[0].slide, TWEEN_SLOW_IN, 12, 0, -320, 0, 1);
    g_menuState.frontend.unk_cdc = 1;
    sub_415440();
}

// FUNCTION: 0x00435090
void sub_435090(void)
{
    if (g_game->gameType == 9)
    {
        g_menuState.frontend.unk_1b0 = &g_levelData.images[g_levelData.groups->first[9]];
    }
    else if (g_race.unk_130 == 0 && g_game->gameType == 10)
    {
        if (g_519b64)
        {
            g_menuState.course.unk_305 = 0;
            g_menuState.course.unk_308 = &g_levelData.images[g_levelData.groups->first[11] + 1];
            g_519b64 = 0;
            g_519b1c = 0;
            g_519b1d = 0;
        }
        else
        {
            g_menuState.frontend.unk_1b0 = &g_levelData.images[g_levelData.groups->first[12]];
            g_menuState.course.unk_305 = 3;
            if (g_51b794)
            {
                g_519b1c |= 1 << g_519b1d;
                g_519b1d++;
            }
        }
    }
    else if (g_game->mode == 2)
    {
        g_menuState.frontend.unk_1b0 = &g_levelData.images[g_levelData.groups->first[10]];
    }
    else
    {
        g_menuState.frontend.unk_1b0 = &g_levelData.images[g_levelData.groups->first[8]];
    }
    if ((g_race.unk_130 != 0 || g_game->gameType != 10) &&
        (g_game->mode != 1 || (g_game->gameType != 4 && g_game->gameType != 3) ||
         !g_game->unk_29a3))
    {
        sub_4351d0();
        sub_435210();
        sub_435290();
        sub_4352d0();
    }
}

// FUNCTION: 0x004351d0
void sub_4351d0(void)
{
    s32 track = g_46c5b0[g_game->unk_72];

    if (track != 16 && track != 17)
        g_519b27 = track / 10;
    else
        g_519b27 = 4;
}

// FUNCTION: 0x00435210
void sub_435210(void)
{
    u8 *dst, *src;
    s32 i;

    g_519b28 = g_4705b8[g_519b27][0];
    g_519b29 = g_4705b8[g_519b27][1];
    g_menuState.frontend.unk_1b4 = &g_levelData.images[g_levelData.groups->first[13] + g_519b27];
    src = g_levelData.epal[g_519b27];
    dst = g_levelData.palette;
    for (i = 0; i < 980; i++)
        *dst++ = *src++;
    if (g_4734c8)
        g_4cd880[g_menuState.frontend.unk_1b4->flags.all & 0xff] = 1;
}

// FUNCTION: 0x00435290
void sub_435290(void)
{
    s32 i;

    g_race.track = g_46c5b0[g_game->unk_72];
    i = sub_404300(0);
    g_menuState.frontend.unk_1b8 = &g_levelData.images[g_levelData.groups->first[14] + i * 2];
    g_menuState.frontend.unk_cd7 = 0;
}

// FUNCTION: 0x004352d0
void sub_4352d0(void)
{
    g_menuState.frontend.unk_cd7 = 1;
}

/* Not matched yet: one 16-bit local is kept on the stack that the original has in a
   register, so the frame is 4 bytes smaller and the loop registers differ */
// STUB: 0x004352e0
void sub_4352e0(void)
{
    s32 i;
    s32 count = 0;
    s16 x0, x1, y, x2;
    s16 y1, y2, y3;

    if (g_game->playerCount > 4)
    {
        if (g_game->unk_29a1 == 0 && g_game->unk_29a2 == 0)
        {
            if (g_game->unk_2990[0] == 0x80)
            {
                g_game->players[0].character = g_game->unk_2990[1];
                sub_415480();
            }
            else if (g_game->unk_2990[1] == 0x80)
            {
                g_game->players[0].character = g_game->unk_2990[0];
                sub_415480();
            }
        }
        y = -32;
        for (i = 0; i < 8; i++)
        {
            sub_40cd30(&g_menuState.ladder.unk_328[i], &g_51763c, 1, 1, -144, y, 64, 12);
            if (g_game->unk_29a1 == 0 && g_game->unk_29a2 == i / 2)
                g_menuState.ladder.unk_544[count++] = &g_menuState.ladder.unk_328[i];
            else if (g_game->unk_29a1 <= 0 && g_game->unk_29a2 <= i / 2)
                sub_40cbe0(&g_menuState.ladder.unk_328[i], 0, 0x80, 0x80, 0, 0x1000);
            else if (g_game->unk_2998[i / 2] == g_game->unk_2990[i])
                sub_40cbe0(&g_menuState.ladder.unk_328[i], 0x80, 0x80, 0, 0, 0x1000);
            else
                sub_40cbe0(&g_menuState.ladder.unk_328[i], 0x80, 0, 0x80, 0, 0x1000);
            y += 16;
        }
        x0 = -72;
        x1 = 8;
        x2 = 72;
        y1 = -24;
        y2 = -8;
    }
    else
    {
        x0 = -108;
        x1 = -28;
        x2 = 36;
        y1 = -24;
        y2 = -8;
    }

    y3 = 24;
    for (i = 0; i < 4; i++)
    {
        sub_40cd30(&g_menuState.ladder.unk_448[i], &g_51763c, 1, 1, x0, y1, 64, 12);
        if (g_game->unk_29a1 == 1 && g_game->unk_29a2 == i / 2)
            g_menuState.ladder.unk_544[count++] = &g_menuState.ladder.unk_448[i];
        else if (g_game->unk_29a1 <= 1 && (g_game->unk_29a1 != 1 || g_game->unk_29a2 <= i / 2))
            sub_40cbe0(&g_menuState.ladder.unk_448[i], 0, 0x80, 0x80, 0, 0x1000);
        else if ((&g_game->unk_299c[0])[i / 2] == g_game->unk_2998[i])
            sub_40cbe0(&g_menuState.ladder.unk_448[i], 0x80, 0x80, 0, 0, 0x1000);
        else
            sub_40cbe0(&g_menuState.ladder.unk_448[i], 0x80, 0, 0x80, 0, 0x1000);
        y1 += 32;
    }
    for (i = 0; i < 2; i++)
    {
        sub_40cd30(&g_menuState.ladder.unk_4d8[i], &g_51763c, 1, 1, x1, y2, 64, 12);
        if (g_game->unk_29a1 == 2 && g_game->unk_29a2 == i / 2)
            g_menuState.ladder.unk_544[count++] = &g_menuState.ladder.unk_4d8[i];
        else if (g_game->unk_29a1 <= 2 && (g_game->unk_29a1 != 2 || g_game->unk_29a2 <= i / 2))
            sub_40cbe0(&g_menuState.ladder.unk_4d8[i], 0, 0x80, 0x80, 0, 0x1000);
        else if ((&g_game->unk_299c[0])[i] == g_game->unk_299e)
            sub_40cbe0(&g_menuState.ladder.unk_4d8[i], 0x80, 0x80, 0, 0, 0x1000);
        else
            sub_40cbe0(&g_menuState.ladder.unk_4d8[i], 0x80, 0, 0x80, 0, 0x1000);
        y2 += 64;
    }
    sub_4323f0(&g_menuState.ladder.unk_54c, &g_51763c, 120, 88, 48, 24);
    sub_40cd30(&g_menuState.ladder.unk_520, &g_517650, 1, 1, x2, y3, 64, 12);
    if (g_game->unk_29a1 < 3)
        sub_40cbe0(&g_menuState.ladder.unk_520, 0, 0x80, 0x80, 0, 0x1000);
    else
        g_menuState.ladder.unk_544[0] = g_menuState.ladder.unk_544[1] = &g_menuState.ladder.unk_520;
    g_race.humanCount = g_race.carCount = 2;

    if ((g_game->playerCount <= 4 && g_game->unk_29a1 == 1 && g_game->unk_29a2 == 0) ||
        (g_game->playerCount > 4 && g_game->unk_29a1 == 0 && g_game->unk_29a2 == 0))
    {
        g_menuState.frontend.unk_cdc = 0;
        sub_458210(&g_menuState.frontend.unk_cd0, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
        sub_458210(&g_menuState.frontend.unk_cd1, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
        sub_415460();
    }
    else
    {
        g_menuState.frontend.unk_cdc = 4;
        sub_458210(&g_menuState.frontend.unk_cd0, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
        sub_458210(&g_menuState.frontend.unk_cd2, TWEEN_LINEAR, 12, 0, 0, 48, 1);
        sub_4557c0(5, 3);
        sub_415630(0);
        sub_415640();
        sub_415630(g_46da48);
        sub_415640();
    }
}

// FUNCTION: 0x004357e0
void sub_4357e0(void)
{
    switch (g_game->gameType)
    {
    case 2:
    case 3:
    case 4:
    case 11:
        g_menuState.frontend.unk_304 = sub_414d90(0);
        g_4cdcb0[g_menuState.frontend.unk_304].pos.vx = 1000;
        g_4cdcb0[g_menuState.frontend.unk_304].unk_54 = 1000;
        break;
    case 9:
        g_menuState.pair.unk_394 = sub_414d90(1);
        g_menuState.pair.unk_398 = sub_414d90(2);
        break;
    }
}

// FUNCTION: 0x00435870
void sub_435870(void)
{
    if (g_race.unk_e8)
    {
        g_race.humanCount = g_race.carCount = 1;
        return;
    }
    switch (g_game->mode)
    {
    case 0:
        g_race.humanCount = 1;
        switch (g_game->gameType)
        {
        case 0:
            g_race.carCount = 5;
            break;
        case 1:
            g_race.carCount = 2;
            break;
        default:
            g_race.carCount = 1;
            break;
        }
        break;
    case 1:
    case 2:
        g_race.carCount = g_race.humanCount = g_game->playerCount;
        break;
    case 3:
        if (g_game->gameType == 8)
            g_race.humanCount = g_race.carCount = 2;
        else
            g_race.humanCount = g_race.carCount = g_game->playerCount;
        break;
    case 4:
        g_race.carCount = g_race.humanCount = g_592af0.playerCount;
        break;
    }
}

/* Draw the cars before a race and run their controls. Returns non-zero when they are all in place. */
// FUNCTION: 0x00435950
s32 sub_435950(void)
{
    s32 i;
    s32 done = 1;
    preview_t *previews = g_menuState.frontend.unk_3ac;

    sub_414c80();
    sub_415230(g_menuState.frontend.unk_d4, sub_458060(g_menuState.frontend.unk_cd2));
    if (g_menuState.frontend.unk_cdc != 0)
    {
        g_menuState.frontend.unk_7ec = (g_menuState.frontend.unk_7ec + 1) % 12;
        if (g_game->mode != 1 || g_race.carCount <= 4)
            g_519b60 = sub_4551e0();
        if (g_menuState.frontend.unk_cdc != 4 && g_menuState.frontend.unk_cdc != 5)
        {
            if (g_menuState.frontend.unk_cdc != 2 && g_menuState.frontend.unk_cdc != 3)
            {
                sub_43c700(0, 0);
                for (i = 0; g_race.carCount > i; i++)
                {
                    preview_t *preview = &previews[i];
                    s16 x;
                    u16 buttons;

                    if (g_menuState.frontend.unk_cdc == 0)
                        x = -320;
                    else
                        x = sub_458060(preview->slide);
                    if (preview->state != 0 && preview->state != 1)
                    {
                        if (g_game->mode == 4 && !g_netActive)
                        {
                            preview->state = g_592630.start.cars[i].state;
                            preview->scale = g_592630.start.cars[i].scale;
                        }
                    }
                    else if (g_game->mode == 4)
                    {
                        if (g_netActive)
                        {
                            if (g_592df8 == i)
                                buttons = sub_451180(0);
                            else
                            {
                                buttons = 0x40;
                                if (g_592a40[i].state < 2)
                                    buttons = g_592a40[i].input.buttons;
                            }
                            sub_435ef0(preview, buttons);
                            sub_435ef0(preview, buttons);
                        }
                        else
                        {
                            preview->tileX = g_592630.start.cars[i].tileX;
                            preview->tileY = g_592630.start.cars[i].tileY;
                            preview->heading = g_592630.start.cars[i].heading;
                            preview->height = g_592630.start.cars[i].height;
                            preview->state = g_592630.start.cars[i].state;
                            preview->scale = g_592630.start.cars[i].scale;
                        }
                    }
                    else if (g_game->gameType == 9)
                    {
                        sub_435ef0(preview, sub_451180(i + g_menuState.frontend.unk_3aa * 2));
                        sub_435ef0(preview, sub_451180(i + g_menuState.frontend.unk_3aa * 2));
                    }
                    else if (i < g_game->playerCount)
                    {
                        buttons = sub_451180(i);
                        if (g_game->mode == 0 && (buttons & 0x40) && preview->state == 0)
                        {
                            s32 j;

                            for (j = 1; g_race.carCount > j; j++)
                                previews[j].unk_87 = 1;
                        }
                        sub_435ef0(preview, buttons);
                        sub_435ef0(preview, buttons);
                    }
                    else
                    {
                        if (preview->unk_87)
                        {
                            if (preview->unk_86)
                                preview->unk_86--;
                            else
                            {
                                s32 action = sub_409b00() % 12;

                                preview->unk_86 = sub_409b00() % 13 + 12;
                                preview->buttons = g_4706a0[action];
                                preview->unk_87--;
                            }
                        }
                        else
                            preview->buttons = 0x40;
                        sub_435ef0(preview, preview->buttons);
                        sub_435ef0(preview, preview->buttons);
                    }

                    preview->drawX = preview->x + x;
                    preview->drawY = preview->y;
                    preview->ref->angle.vz = (preview->heading << 12) / 360 + 0x200;
                    done &= sub_436850(preview);
                    if (g_game->gameType == 9)
                        sub_43c1b0(&g_levelData.images[g_levelData.groups->first[9]], 1,
                                   preview->x + x - 3, preview->y - 3);
                    else if (g_game->mode == 2)
                    {
                        if (!(i & 1))
                            sub_43c1b0(&g_levelData.images[g_levelData.groups->first[10]], 1,
                                       preview->x + x - 3, preview->y - 3);
                    }
                    else
                        sub_43c1b0(&g_levelData.images[g_levelData.groups->first[6]], 1,
                                   preview->x + x - 3, preview->y - 3);
                }
                sub_410bc0();
                sub_43c700(160, 120);
            }
            switch (g_game->gameType)
            {
            case 2:
            {
                s32 record = sub_43cc70();

                sub_4363a0(g_game->unk_29a2, g_game->players[0].unk_4, &record);
                break;
            }
            case 3:
            case 4:
                if (g_game->mode == 0)
                {
                    if (g_game->unk_6b == 1)
                        sub_4363a0(g_game->unk_29a2, g_game->players[0].unk_0,
                                   &g_game->records[g_game->unk_72][0].time);
                    else
                        sub_4363a0(g_game->unk_29a2, g_game->players[0].unk_4,
                                   &g_game->records[g_game->unk_72][1].time);
                }
                else if (g_game->unk_6b == 1)
                    sub_4363a0(g_game->unk_29a2, g_game->players[0].unk_0, &g_game->unk_29a4);
                else
                    sub_4363a0(g_game->unk_29a2, g_game->players[0].unk_4, &g_game->unk_29a4);
                break;
            case 9:
                sub_436670();
                break;
            case 11:
                if (g_game->unk_6b == 1)
                    sub_4363a0(g_game->unk_29a2, g_game->players[0].unk_0,
                               &g_game->records[g_game->unk_72][2].time);
                else
                    sub_4363a0(g_game->unk_29a2, g_game->players[0].unk_4,
                               &g_game->records[g_game->unk_72][3].time);
                break;
            }
        }
        else
            sub_436c50();
    }
    return done;
}

// FUNCTION: 0x00435ef0
void sub_435ef0(preview_t *preview, u16 buttons)
{
    MATRIX matrix;
    VECTOR move;

    if (preview->bounce != 1)
    {
        if (buttons & 0x10)
        {
            preview->speed += 0x40;
            if (preview->speed > 0x600)
                preview->speed = 0x600;
        }
        if ((buttons & 0x80) && preview->bounce == 0)
        {
            preview->rise = 8;
            preview->bounce = 1;
        }
        if (buttons & 0x20)
        {
            preview->speed -= preview->speed < 0 ? 0x20 : 0x80;
            if (preview->speed < -0x300)
                preview->speed = -0x300;
        }
    }
    if (buttons & 1)
        preview->heading -= 5;
    if (buttons & 2)
        preview->heading += 5;
    if ((buttons & 0x40) && preview->state == 0 && g_menuState.frontend.unk_cdc == 8)
    {
        sub_415420();
        if (g_game->gameType == 9)
            sub_436100();
        else
            preview->state = 1;
    }
    if (preview->height == 0)
    {
        if (preview->speed > 0x10)
            preview->speed -= 0x10;
        else if (preview->speed < -0x10)
            preview->speed += 0x10;
        else
            preview->speed = 0;
    }
    if (preview->bounce > 0)
    {
        preview->height += preview->rise;
        preview->rise--;
        if (preview->height <= 0)
        {
            switch (preview->bounce)
            {
            case 1:
                preview->rise = 2;
                preview->bounce++;
                break;
            case 2:
                preview->rise = 1;
                preview->bounce++;
                break;
            case 3:
                preview->rise = 0;
                preview->bounce = 0;
                break;
            }
            preview->height = 0;
        }
    }
    g_4705a8.vz = (preview->heading << 12) / 360;
    g_4705b0.vy = preview->speed;
    RotMatrix(&g_4705a8, &matrix);
    ApplyMatrix(&g_4705b0, &matrix, &move);
    preview->positionX += move.vx;
    preview->positionY += move.vy;
    preview->tileX = ((preview->positionX >> 8) + 32) % 32;
    preview->tileY = ((preview->positionY >> 8) + 32) % 32;
    sub_410ba0(preview->speed * 3000 / 0x600, &g_cars[preview - g_menuState.frontend.unk_3ac]);
}

// FUNCTION: 0x00436100
void sub_436100(void)
{
    s32 i;

    switch (g_game->gameType)
    {
    case 2:
    case 3:
    case 4:
    case 11:
        sub_458210(&g_menuState.frontend.unk_309, TWEEN_LINEAR, 12, 0, 0, 0x1800, 1);
        sub_458210(&g_menuState.frontend.unk_308, TWEEN_SLOW_OUT, 12, 0, 0, 150, 1);
        break;
    case 9:
        sub_458210(&g_menuState.frontend.unk_39c, TWEEN_SLOW_OUT, 12, 0, 0, 0, 1);
        sub_458210(&g_menuState.frontend.unk_39d, TWEEN_SLOW_OUT, 12, 0, 0, 0, 1);
        sub_458210(&g_menuState.frontend.unk_39e, TWEEN_SLOW_OUT, 12, 0, -0x400, -0x400, 1);
        sub_458210(&g_menuState.frontend.unk_39f, TWEEN_SLOW_OUT, 12, 0, -48, -48, 1);
        sub_458210(&g_menuState.frontend.unk_3a0, TWEEN_SLOW_OUT, 12, 0, 0, 200, 1);
        sub_458210(&g_menuState.frontend.unk_3a2, TWEEN_SLOW_OUT, 12, 0, 0, 0, 1);
        sub_458210(&g_menuState.frontend.unk_3a3, TWEEN_SLOW_OUT, 12, 0, 0, 0, 1);
        sub_458210(&g_menuState.frontend.unk_3a4, TWEEN_SLOW_OUT, 12, 0, 0x400, 0x400, 1);
        sub_458210(&g_menuState.frontend.unk_3a5, TWEEN_SLOW_OUT, 12, 0, 48, 48, 1);
        sub_458210(&g_menuState.frontend.unk_3a6, TWEEN_SLOW_OUT, 12, 0, 0, 200, 1);
        sub_458210(&g_menuState.frontend.unk_3a8, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
        sub_458210(&g_menuState.frontend.unk_3a9, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
        break;
    }
    g_menuState.frontend.unk_cdc = 10;
    sub_458210(&g_menuState.frontend.unk_cd0, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
    sub_415460();
    for (i = 0; g_race.carCount > i; i++)
    {
        if (g_game->mode == 2)
            sub_458210(&g_menuState.frontend.unk_3ac[i].slide, TWEEN_SLOW_OUT, 12, (i & 0xfe) * 3,
                       0, -320, 1);
        else
            sub_458210(&g_menuState.frontend.unk_3ac[i].slide, TWEEN_SLOW_OUT, 12, i * 3, 0, -320,
                       1);
    }
    if (g_game->gameType != 9 ||
        (g_menuState.frontend.unk_cd5 >> 1) - g_menuState.frontend.unk_3aa == 1)
    {
        sub_458210(&g_menuState.frontend.unk_cd2, TWEEN_LINEAR, 6, 6, 48, 0, 1);
        if (sub_434ff0())
            sub_4557c0(6, 3);
    }
}
