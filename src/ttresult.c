/* ttresult.c -- results of time trials and test drives */

#include <stdio.h>
#include <string.h>

#include "car.h"
#include "challenge.h"
#include "course.h"
#include "ctrlsel.h"
#include "draw2d.h"
#include "frontend.h"
#include "game.h"
#include "geometry.h"
#include "hud.h"
#include "loader.h"
#include "menumodel.h"
#include "menustate.h"
#include "music.h"
#include "option.h"
#include "panel.h"
#include "race.h"
#include "racehud.h"
#include "raster.h"
#include "scene.h"
#include "sound.h"
#include "table.h"
#include "text.h"
#include "trackcol.h"
#include "trackobj.h"
#include "ttresult.h"
#include "tween.h"
#include "video.h"
#include "standings.h"

// GLOBAL: 0x00470620
SVECTOR g_470620 = { 0, 0, 683, 0 };
// GLOBAL: 0x00470628
spriteDef_t g_470628 = { 63, 12, { 0, 0, 0 }, 1, 0 };
// GLOBAL: 0x00470638
u16 g_470638 = 0;
// GLOBAL: 0x00473a18
char *g_473a18[4] =
{ "KNOCKOUT QUARTER-FINALS", "KNOCKOUT SEMI-FINALS", "KNOCKOUT FINAL", "KNOCKOUT WINNER" };

// GLOBAL: 0x0058fce0
image_t g_58fce0[8];

// GLOBAL: 0x0047bda4
char *g_47bda4;

// FUNCTION: 0x004363a0
void sub_4363a0(s32 unused, s32 time, s32 *record)
{
    s16 offset;
    SVECTOR angle;
    s16 spin;
    char *name;

    offset = sub_458060(g_menuState.frontend.unk_cd0);
    angle.vx = 0;
    angle.vy = 0;
    angle.vz = 0;
    angle.pad = 0;
    spin = sub_458060(g_menuState.frontend.unk_309);
    angle.vy += spin;
    g_470620.vx = sub_458060(g_menuState.frontend.unk_308) * 4 + 0xc0;
    g_470620.vy = 0x40;
    sub_41c850(g_menuState.frontend.unk_304, &g_470620, &angle);
    SetGeomOffset(0x140, 0xf0);
    sub_41c710(&g_4cdcb0[g_menuState.frontend.unk_304], &g_menuState.common.camera);
    if (g_470620.vx <= 0xc8)
    {
        sub_43c700(0xb0, 0x54);
        sub_43cbf0(*record, g_menuState.frontend.unk_be);
        if (*record == NO_TIME)
        {
            if (sub_414ca0())
                sub_40cda0("NO RECORD TIME", &g_menuState.frontend.unk_30c, 0);
        }
        else
        {
            if (g_game->mode == 0)
            {
                switch (g_game->gameType)
                {
                case 2:
                    name = "TARGET TIME:";
                    break;
                case 11:
                    if (g_game->unk_6b == 1)
                        name = g_game->records[g_game->unk_72][2].name;
                    else
                        name = g_game->records[g_game->unk_72][3].name;
                    break;
                default:
                    if (g_game->unk_6b == 1)
                        name = g_game->records[g_game->unk_72][0].name;
                    else
                        name = g_game->records[g_game->unk_72][1].name;
                    break;
                }
            }
            else
                name = g_47bda4;
            sub_40cda0(name, &g_menuState.frontend.unk_30c, 0);
            if (!g_game->unk_29a3 || *record < time || sub_414ca0())
                sub_40cda0(g_menuState.frontend.unk_be, &g_menuState.frontend.unk_330, 0);
        }
    }
    sub_43c700(0xa0, 0x78);
    sub_40cca0(&g_menuState.frontend.unk_378, -offset, 0);
    sub_40cca0(&g_menuState.frontend.unk_354, 0, offset);
    if (g_game->unk_29a2 > 0 || g_game->unk_29a3)
    {
        if (g_game->unk_29a3)
        {
            if (*record >= time && time < NO_TIME)
            {
                if (sub_414ca0())
                    sub_40cda0("A NEW RECORD!", &g_menuState.frontend.unk_354, 0xfb);
                g_47bda4 = sub_4097e0(0);
                *record = time;
            }
            else
            {
                sub_40cda0("BAD LUCK!", &g_menuState.frontend.unk_354, 0xfb);
                if (sub_414ca0())
                {
                    sub_43cbf0(time, g_menuState.common.text);
                    sub_40cda0(g_menuState.common.text, &g_menuState.frontend.unk_378, 0xfb);
                }
            }
        }
    }
}

/* Not matched yet: the original keeps the second object index in ebx (register use only). */
// STUB: 0x00436670
void sub_436670(void)
{
    s32 x = sub_458060(g_menuState.frontend.unk_3a8);
    s32 y = sub_458060(g_menuState.frontend.unk_3a9);
    SVECTOR angle = {0};
    SVECTOR pos = {0, 0, 600};

    sub_40cca0(&g_menuState.frontend.unk_d8, y, 0);
    sub_40cda0(sub_4097e0(g_menuState.frontend.unk_3aa * 2), &g_menuState.frontend.unk_d8, 0xfb);
    if (g_menuState.frontend.unk_cdc == 8 && sub_414ca0())
        sub_40cda0("PRESS\nFIRE", &g_menuState.ladder.unk_328[0], 0xfb);
    SetGeomOffset(g_4734d8 / 2, g_4734dc / 2);
    angle.vx = sub_458060(g_menuState.frontend.unk_39c);
    angle.vy = sub_458060(g_menuState.frontend.unk_39d);
    angle.vz = sub_458060(g_menuState.frontend.unk_39e);
    pos.vx = sub_458060(g_menuState.frontend.unk_39f) << 2;
    pos.vy = sub_458060(g_menuState.frontend.unk_3a0) * 4 + 40;
    sub_41c850(g_menuState.pair.unk_394, &pos, &angle);
    sub_41c710(&g_4cdcb0[g_menuState.pair.unk_394], &g_menuState.common.camera);
    angle.vx = sub_458060(g_menuState.frontend.unk_3a2);
    angle.vy = sub_458060(g_menuState.frontend.unk_3a3);
    angle.vz = sub_458060(g_menuState.frontend.unk_3a4);
    pos.vx = sub_458060(g_menuState.frontend.unk_3a5) << 2;
    pos.vy = sub_458060(g_menuState.frontend.unk_3a6) * 4 + 40;
    sub_41c850(g_menuState.pair.unk_398, &pos, &angle);
    sub_41c710(&g_4cdcb0[g_menuState.pair.unk_398], &g_menuState.common.camera);
}

// FUNCTION: 0x00436850
s32 sub_436850(preview_t *preview)
{
    s32 shrunk = (0x1000 - preview->scale) * 4 / 3;
    s16 shiftX = shrunk * 5 / 4096;
    s16 shiftY = shrunk * 15 / 4096;
    s32 shown = preview < &g_menuState.frontend.unk_3ac[g_race.humanCount];
    s32 done = 0;
    SVECTOR pos = {0, 0, 0, 0};
    previewModel_t *body;

    if (g_game->gameType != 9)
    {
        sub_43c3b0(&g_470628, 1, preview->drawX, preview->drawY);
        sub_40b140(preview->sprite, preview->drawX + shiftX, preview->drawY + shiftY - 2,
                   preview->scale);
        if (g_game->mode == 2)
        {
            sprintf(g_menuState.common.text, "PLAYER %d",
                    ((preview - g_menuState.frontend.unk_3ac) & 1) + 1);
            preview->label.offsetX = preview->drawX;
            preview->label.offsetY = preview->drawY;
            sub_40cda0(g_menuState.common.text, &preview->label, 0);
        }
        else
        {
            preview->label.offsetX = preview->drawX;
            preview->label.offsetY = preview->drawY;
            sub_40cda0(preview->name, &preview->label, 0);
        }
    }
    switch (preview->state)
    {
    case 0:
    case 1:
    case 2:
        switch (preview->state)
        {
        case 0:
            if (shown && sub_414ca0() && g_game->gameType != 9 &&
                ((g_game->gameType != 11 && g_game->gameType != 3 && g_game->gameType != 4 &&
                  g_game->gameType != 9) ||
                 !g_game->unk_29a3))
            {
                g_levelData.images[g_levelData.groups->first[6] + 1].flags.all |= 0x100;
                sub_43c1b0(&g_levelData.images[g_levelData.groups->first[6] + 1], 1, preview->drawX * 2 + 12,
                           preview->drawY * 2 + 160);
            }
            break;
        case 1:
            if (g_game->mode != 4 || g_netActive)
                preview->scale += 0x100;
            if (preview->scale == 0x1000)
            {
                preview->state = 2;
                preview->timer = 2;
            }
            break;
        case 2:
            if (--preview->timer == 0)
                preview->state = 3;
            break;
        }
        sub_436b30(preview);
        body = preview->ref;
        pos.vx = body->x;
        pos.vy = body->y - preview->height;
        pos.vz = body->z;
        if (g_game->gameType == 9)
            SetGeomOffset(preview->drawX * 2 + 64, preview->drawY * 2 + 72);
        else
            SetGeomOffset(preview->drawX * 2 + 64, preview->drawY * 2 + 128);
        sub_41c850(preview->model, &pos, &preview->ref->angle);
        sub_41c710(preview->ref->model, &g_menuState.common.camera);
        break;
    case 3:
        done = 1;
        break;
    }
    return done;
}

/* Draw the scrolling background behind a preview. */
// FUNCTION: 0x00436b30
void sub_436b30(preview_t *preview)
{
    SVECTOR light = {-512, 0, 512};
    image_t *sprite = &g_58fce0[preview->car];
    SVECTOR point;
    MATRIX m;
    VECTOR out;

    point.vy = preview->tileY;
    point.vx = preview->tileX;
    point.vz = 0;

    RotMatrix(&light, &m);
    ApplyMatrix(&point, &m, &out);
    if (g_46c5b0[g_game->unk_72] == 16 || g_46c5b0[g_game->unk_72] == 17)
        memcpy(sprite, &g_levelData.images[1083], sizeof(image_t));
    else
        memcpy(sprite, &g_levelData.images[1084], sizeof(image_t));
    if (g_game->gameType == 9)
    {
        sprite->size.w = 65;
        sprite->size.h = 57;
    }
    else
    {
        sprite->size.w = 65;
        sprite->size.h = 89;
    }
    if (out.vx < 0)
        sprite->u -= out.vx % 48;
    else
        sprite->u += 48 - out.vx % 48;
    sprite->v += 31 - (out.vy & 31);
    sub_43c1b0(sprite, 0xfd, preview->drawX, preview->drawY);
}

/* The knockout table: names in boxes joined by lines, one column per round. */
// STUB: 0x00436c50
void sub_436c50(void)
{
    textBox_t *finals = g_menuState.ladder.unk_4d8;
    textBox_t *semis = g_menuState.ladder.unk_448;
    textBox_t *quarters = g_menuState.ladder.unk_328;
    char *text = g_menuState.common.text;
    s16 offset;
    s32 i;
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;
    s16 middle;

    offset = sub_458060(g_menuState.frontend.unk_cd0);
    sub_4372f0(g_menuState.ladder.unk_544[0]);
    sub_4372f0(g_menuState.ladder.unk_544[1]);
    if (g_game->playerCount > 4)
    {
        for (i = 0; i < 8; i++)
        {
            s32 car = g_game->unk_2990[i];

            if (car != 0x80)
            {
                sub_40cca0(&quarters[i], 0, offset);
                if (g_game->unk_29a1 != 0 || g_game->unk_29a2 != i / 2 || sub_414ca0())
                    sub_40cda0(g_game->characters[car].name, &quarters[i], 0xfb);
            }
        }
        for (i = 0; i < 8; i += 2)
        {
            left = quarters[0].x + quarters[0].width / 2;
            right = semis[0].x + semis[0].width / 2;
            top = quarters[i].y + quarters[i].height / 2 + offset;
            bottom = quarters[i + 1].y + quarters[i + 1].height / 2 + offset;
            middle = (bottom + top) / 2;

            if (g_game->unk_2990[i] != 0x80)
            {
                sub_43c470(0x4c, 0xfc, left, top, right - left, 1);
                sub_43c470(0x4c, 0xfc, right, top, 1, middle - top);
            }
            if (g_game->unk_2990[i + 1] != 0x80)
            {
                sub_43c470(0x4c, 0xfc, right, middle, 1, bottom - middle + 1);
                sub_43c470(0x4c, 0xfc, left, bottom, right - left, 1);
            }
        }
    }
    for (i = 0; i < 4; i++)
    {
        u8 car = g_game->unk_2998[i];

        if (car != 0x80)
        {
            sub_40cca0(&semis[i], 0, offset);
            if (g_game->unk_29a1 != 1 || g_game->unk_29a2 != i / 2 || sub_414ca0())
                sub_40cda0(car == 0xff ? "????????" : g_game->characters[car].name, &semis[i], 0xfb);
        }
    }
    for (i = 0; i < 2; i++)
    {
        u8 car = (&g_game->unk_299c[0])[i];

        sub_40cca0(&finals[i], 0, offset);
        if (g_game->unk_29a1 != 2 || g_game->unk_29a2 != i / 2 || sub_414ca0())
            sub_40cda0(car == 0xff ? "????????" : g_game->characters[car].name, &finals[i], 0xfb);
        left = semis[0].x + semis[0].width / 2;
        right = finals[0].x + finals[0].width / 2;
        top = semis[i * 2].y + semis[i * 2].height / 2 + offset;
        bottom = semis[i * 2 + 1].y + semis[i * 2 + 1].height / 2 + offset;
        middle = (bottom + top) / 2;
        if (g_game->unk_2998[i * 2] != 0x80)
        {
            sub_43c470(0x4c, 0xfc, left, top, right - left, 1);
            sub_43c470(0x4c, 0xfc, right, top, 1, middle - top);
        }
        if (g_game->unk_2998[i * 2 + 1] != 0x80)
        {
            sub_43c470(0x4c, 0xfc, right, middle, 1, bottom - middle + 1);
            sub_43c470(0x4c, 0xfc, left, bottom, right - left, 1);
        }
    }
    {
        u8 car = g_game->unk_299e;

        sub_40cca0(&g_menuState.ladder.unk_520, 0, offset);
        if (g_game->unk_29a1 != 3 || sub_414ca0())
            sub_40cda0(car == 0xff ? "????????" : g_game->characters[car].name,
                       &g_menuState.ladder.unk_520,
                       0xfb);
        left = finals[0].x + finals[0].width / 2;
        right = g_menuState.ladder.unk_520.x + g_menuState.ladder.unk_520.width / 2;
        top = finals[0].y + finals[0].height / 2 + offset;
        bottom = finals[1].y + finals[1].height / 2 + offset;
        middle = (bottom + top) / 2;
        if (g_game->unk_299c[0] != 0x80)
        {
            sub_43c470(0x4c, 0xfc, left, top, right - left, 1);
            sub_43c470(0x4c, 0xfc, right, top, 1, middle - top);
        }
        if (g_game->unk_299c[1] != 0x80)
        {
            sub_43c470(0x4c, 0xfc, right, middle, 1, bottom - middle + 1);
            sub_43c470(0x4c, 0xfc, left, bottom, right - left, 1);
        }
    }
    if (g_game->unk_29a1 < 2)
        sprintf(text, "%s\nMATCH %d", g_473a18[g_game->unk_29a1], g_game->unk_29a2 + 1);
    else
        strcpy(text, g_473a18[g_game->unk_29a1]);
    sub_40cca0(&g_menuState.frontend.unk_d8, offset, 0);
    sub_40cda0(text, &g_menuState.frontend.unk_d8, 0xfb);
    sub_4328f0(&g_menuState.ladder.unk_54c, 1, 0x1800);
    sub_4323c0(&g_menuState.ladder.unk_54c, 0, offset);
    sub_432560("OK", &g_menuState.ladder.unk_54c, 0xfd);
}

/* Make a heading pulse. */
// FUNCTION: 0x004372f0
void sub_4372f0(textBox_t *box)
{
    u8 shade;

    g_470638 = (g_470638 + 1) % 80;
    shade = g_470638 <= 40 ? g_470638 + 80 : 160 - g_470638;
    /* The last member of TextBox is 16 bits wide here; frontend.h has it as int. */
    sub_40cbe0(box, shade, shade, shade, box->unk_18, *(s16 *)&box->scale);
}

/* One frame of the screen before a race. Returns 1 when the race should start. */
// FUNCTION: 0x00437340
s32 sub_437340(void)
{
    s32 i;
    s32 ready = sub_435950();

    switch (g_menuState.frontend.unk_cdc)
    {
    case 0:
        if (g_race.unk_130)
        {
            if (sub_437f60())
                g_menuState.frontend.unk_cdc = 11;
            break;
        }
        if (sub_433ca0(0) && !sub_437f60())
            break;
        sub_4357e0();
        memcpy(g_levelData.palette, g_levelData.epal[9], 0x3d4);
        g_58f868 = 1;
        for (i = 6; i < 21; i++)
            g_4cd880[i] = 1;
        switch (g_game->gameType)
        {
        case 2:
        case 3:
        case 4:
        case 11:
            sub_435030();
            break;
        case 8:
            sub_4352e0();
            g_menuState.frontend.unk_cdc = 4;
            break;
        case 9:
            sub_437d60();
            break;
        case 10:
            g_menuState.frontend.unk_cdc = 11;
            break;
        default:
            g_menuState.frontend.unk_cdc = 1;
            for (i = 0; g_race.carCount > i; i++)
            {
                if (g_game->mode == 2)
                    sub_458210(&g_menuState.frontend.unk_3ac[i].slide, TWEEN_SLOW_IN, 12,
                               (g_race.carCount - (i & 0xfe) - 1) * 3, -320, 0, 1);
                else
                    sub_458210(&g_menuState.frontend.unk_3ac[i].slide, TWEEN_SLOW_IN, 12,
                               (g_race.carCount - i - 1) * 3, -320, 0, 1);
            }
            break;
        }
        if (g_game->gameType != 10)
        {
            sub_458210(&g_menuState.frontend.unk_cd0, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
            if (!g_race.unk_e8)
                sub_415440();
            g_menuState.common.unk_20 = 0;
        }
        break;
    case 1:
        if (!sub_458010(g_menuState.frontend.unk_3ac[0].slide))
        {
            g_menuState.frontend.unk_7ec = 0;
            if ((g_game->gameType == 11 || g_game->gameType == 3 || g_game->gameType == 4) &&
                g_game->unk_29a3)
                g_menuState.frontend.unk_cdc = 6;
            else
                g_menuState.frontend.unk_cdc = 8;
        }
        break;
    case 2:
        if (!sub_458010(g_menuState.frontend.unk_39c))
        {
            g_menuState.frontend.unk_cdc = 3;
            sub_458210(&g_menuState.frontend.unk_39c, TWEEN_SLOW_IN, 8, 0, 0, 0, 1);
            sub_458210(&g_menuState.frontend.unk_39d, TWEEN_SLOW_IN, 8, 0, 0, 0, 1);
            sub_458210(&g_menuState.frontend.unk_39e, TWEEN_SLOW_IN, 8, 0, 0, -0x400, 1);
            sub_458210(&g_menuState.frontend.unk_39f, TWEEN_SLOW_IN, 8, 0, 0, -48, 1);
            sub_458210(&g_menuState.frontend.unk_3a0, TWEEN_SLOW_IN, 8, 0, 0, 0, 1);
            sub_458210(&g_menuState.frontend.unk_3a2, TWEEN_SLOW_IN, 8, 0, 0, 0, 1);
            sub_458210(&g_menuState.frontend.unk_3a3, TWEEN_SLOW_IN, 8, 0, 0, 0, 1);
            sub_458210(&g_menuState.frontend.unk_3a4, TWEEN_SLOW_IN, 8, 0, 0, 0x400, 1);
            sub_458210(&g_menuState.frontend.unk_3a5, TWEEN_SLOW_IN, 8, 0, 0, 48, 1);
            sub_458210(&g_menuState.frontend.unk_3a6, TWEEN_SLOW_IN, 8, 0, 0, 0, 1);
        }
        break;
    case 3:
        if (!sub_458010(g_menuState.frontend.unk_39c))
        {
            g_menuState.frontend.unk_cdc = 1;
            sub_458210(&g_menuState.frontend.unk_3a8, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
            for (i = 0; g_race.carCount > i; i++)
                sub_458210(&g_menuState.frontend.unk_3ac[i].slide, TWEEN_SLOW_IN, 12,
                           (g_race.carCount - i - 1) * 3, -320, 0, 1);
        }
        break;
    case 4:
        if ((sub_450eb0() & 0x140) && !sub_458010(g_menuState.frontend.unk_cd0))
        {
            g_menuState.frontend.unk_cdc = 5;
            sub_458210(&g_menuState.frontend.unk_cd0, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_415460();
        }
        break;
    case 5:
        if (!sub_458010(g_menuState.frontend.unk_cd0) && g_519b60)
        {
            if (g_game->unk_29a1 == 3)
            {
                memcpy(g_levelData.palette, g_levelData.epal[9], 0x3d4);
                g_58f868 = 1;
                for (i = 6; i < 21; i++)
                    g_4cd880[i] = 1;
                return 1;
            }
            switch (g_game->unk_29a1)
            {
            case 0:
                g_game->players[0].character = g_game->unk_2990[g_game->unk_29a2 * 2];
                g_game->players[1].character = g_game->unk_2990[g_game->unk_29a2 * 2 + 1];
                break;
            case 1:
                g_game->players[0].character = g_game->unk_2998[g_game->unk_29a2 * 2];
                g_game->players[1].character = g_game->unk_2998[g_game->unk_29a2 * 2 + 1];
                break;
            case 2:
                g_game->players[0].character = g_game->unk_299c[0];
                g_game->players[1].character = g_game->unk_299c[1];
                break;
            }
            sub_450f60(g_game->controllers);
            g_game->controllers[g_game->unk_299f] = 0;
            g_game->controllers[g_game->unk_29a0] = 1;
            g_menuState.frontend.unk_cdc = 1;
            sub_458210(&g_menuState.frontend.unk_cd0, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
            sub_415440();
            for (i = 0; g_race.carCount > i; i++)
                sub_458210(&g_menuState.frontend.unk_3ac[i].slide, TWEEN_SLOW_IN, 12,
                           (g_race.carCount - i - 1) * 3, -320, 0, 1);
            sub_4343a0();
            memcpy(g_levelData.palette, g_levelData.epal[9], 0x3d4);
            g_58f868 = 1;
            for (i = 6; i < 21; i++)
                g_4cd880[i] = 1;
        }
        break;
    case 6:
        if (sub_450eb0())
        {
            if (g_game->playerCount - g_game->unk_29a2 == 1)
            {
                g_menuState.frontend.unk_cdc = 10;
                g_menuState.frontend.unk_cd9 = 0;
                sub_458210(&g_menuState.frontend.unk_309, TWEEN_LINEAR, 12, 0, 0, 0x1800, 1);
                sub_458210(&g_menuState.frontend.unk_308, TWEEN_SLOW_OUT, 12, 0, 0, 150, 1);
            }
            else
                g_menuState.frontend.unk_cdc = 7;
            sub_458210(&g_menuState.frontend.unk_cd0, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_458210(&g_menuState.frontend.unk_3ac[0].slide, TWEEN_SLOW_OUT, 12, 0, 0, -320, 1);
            sub_415420();
            sub_415460();
        }
        break;
    case 7:
        if (!sub_458010(g_menuState.frontend.unk_3ac[0].slide))
        {
            sub_458210(&g_menuState.frontend.unk_3ac[0].slide, TWEEN_SLOW_IN, 12, 0, -320, 0, 1);
            g_menuState.frontend.unk_cdc = 8;
            g_menuState.frontend.unk_3ac[0].state = 0;
            g_game->unk_29a3 = 0;
            g_game->unk_29a2++;
            g_game->players[g_game->playerCount - g_game->unk_29a2] = g_game->players[0];
            sub_41b800(g_menuState.frontend.unk_3ac[0].model);
            sub_41b8b0();
            sub_434810();
            sub_4043a0();
            sub_414c20();
            sub_434770(&g_menuState.frontend.unk_3ac[0], g_game->players[0].team,
                       g_game->players[0].controller);
            sub_415440();
            g_menuState.frontend.unk_3ac[0].name = sub_4097e0(0);
            g_menuState.frontend.unk_3ac[0].sprite = &g_menuState.frontend.unk_1b0[sub_409870(0)];
            g_menuState.frontend.unk_3ac[0].scale = 0x400;
        }
        break;
    case 8:
        if (ready)
        {
            if (!g_race.unk_134 && g_game->mode != 4)
            {
                s32 character;

                g_menuState.frontend.unk_cdc = 9;
                g_menuState.frontend.unk_cda = 125;
                do
                {
                    g_menuState.frontend.unk_cd6 = sub_409b00() % g_race.carCount;
                    character = sub_409870(g_menuState.frontend.unk_cd6);
                } while (!g_race.unk_e8 && (g_race.track == 16 || g_race.track == 17) &&
                         character == 1);
                sub_437f50(character);
            }
            else
            {
                g_menuState.frontend.unk_cdc = 9;
                g_menuState.frontend.unk_cda = 50;
            }
        }
        break;
    case 9:
        if (sub_45ccc0() && sub_45ccd0())
            g_menuState.frontend.unk_3ac[g_menuState.frontend.unk_cd6].sprite =
                &g_levelData.images[g_levelData.groups->first[23]];
        if (g_menuState.frontend.unk_cda > 0)
        {
            if (g_menuState.frontend.unk_cda == 50)
                sub_45eed0(g_46da48 + 2, 0);
            g_menuState.frontend.unk_cda--;
        }
        else if (!sub_45ccc0())
            sub_436100();
        break;
    case 10:
        if (!sub_458010(g_menuState.frontend.unk_3ac[g_race.carCount - 1].slide))
            g_menuState.frontend.unk_cdc = 11;
        break;
    }

    sub_451190();
    if (!g_race.unk_130 && g_menuState.frontend.unk_cdc == 11 && g_game->gameType == 9)
    {
        if (g_menuState.frontend.unk_cd5 / 2 > g_menuState.frontend.unk_3aa + 1)
        {
            g_menuState.frontend.unk_3aa++;
            sub_437d60();
            g_menuState.frontend.unk_3ac[0].ref->model->model =
                g_menuState.frontend.unk_3aa * 4 + 0x80;
            g_menuState.frontend.unk_3ac[1].ref->model->model =
                g_menuState.frontend.unk_3aa * 4 + 0x82;
        }
        else
        {
            g_game->playerCount = g_menuState.frontend.unk_cd5;
            sub_450f60(g_game->controllers);
            for (i = 0; i < (s8)(g_game->playerCount / 2); i++)
                g_game->controllers[g_game->unk_2988[i]] = i;
        }
    }
    if (g_menuState.frontend.unk_cdc == 11 && g_519b60)
        return 1;
    return 0;
}

/* Start the next knockout match. */
// FUNCTION: 0x00437d60
void sub_437d60(void)
{
    s32 match = g_menuState.frontend.unk_3aa;

    g_menuState.frontend.unk_cdc = 2;
    g_game->playerCount = 2;
    sub_458210(&g_menuState.frontend.unk_39c, 2, 12, 0, 0, 0x1000, 1);
    sub_458210(&g_menuState.frontend.unk_39d, 2, 12, 0, 0, 0, 1);
    sub_458210(&g_menuState.frontend.unk_39e, 2, 12, 0, 0, 0, 1);
    sub_458210(&g_menuState.frontend.unk_39f, 2, 12, 0, 0, 0, 1);
    sub_458210(&g_menuState.frontend.unk_3a0, 2, 12, 0, 100, 0, 1);
    sub_458210(&g_menuState.frontend.unk_3a2, 2, 12, 0, 0, 0x1000, 1);
    sub_458210(&g_menuState.frontend.unk_3a3, 2, 12, 0, 0, 0, 1);
    sub_458210(&g_menuState.frontend.unk_3a4, 2, 12, 0, 0, 0, 1);
    sub_458210(&g_menuState.frontend.unk_3a5, 2, 12, 0, 0, 0, 1);
    sub_458210(&g_menuState.frontend.unk_3a6, 2, 12, 0, 100, 0, 1);
    sub_458210(&g_menuState.frontend.unk_3a9, 2, 12, 0, 0x140, 0, 1);
    sub_458210(&g_menuState.frontend.unk_3a8, 0, 1, 0, 0x140, 0x140, 0);
    sub_41b800(g_menuState.frontend.unk_3ac[0].model);
    sub_41b800(g_menuState.frontend.unk_3ac[1].model);
    sub_41b8b0();
    g_cars[0].unk_164 = g_473584[match];
    g_cars[0].team = 0;
    g_cars[1].team = 1;
    g_cars[1].unk_164 = g_cars[0].unk_164;
    sub_434770(&g_menuState.frontend.unk_3ac[0], 0, g_cars[0].unk_164);
    sub_434770(&g_menuState.frontend.unk_3ac[1], 1, g_473584[match]);
    sub_450f60(g_game->controllers);
    g_game->controllers[g_game->unk_2988[match]] = match;
}

// FUNCTION: 0x00437f50
s32 sub_437f50(s32 comment)
{
    sub_45ce60(comment + 10);
    return 1;
}
