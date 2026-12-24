/* trackobj.c -- winner's cup, fireworks, name entry, keyboard and controllers, track objects */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "trackobj.h"
#include "caranim.h"
#include "shot.h"
#include "tween.h"
#include "vehicle.h"
#include "carupdate.h"
#include "character.h"
#include "cheat.h"
#include "directx.h"
#include "draw2d.h"
#include "gamemath.h"
#include "gametype.h"
#include "modesel.h"
#include "netgame.h"
#include "nethost.h"
#include "netname.h"
#include "option.h"
#include "playercount.h"
#include "raster.h"
#include "records.h"
#include "results.h"
#include "scene.h"
#include "sound.h"
#include "tourney.h"
#include "trackcol.h"
#include "trackmap.h"
#include "video.h"
#include "ctrlsel.h"

// GLOBAL: 0x00472288
s16 g_472288 = 0;
// GLOBAL: 0x0047228c
s16 g_47228c = 0;
// GLOBAL: 0x00472290
u8 g_472290 = 1;
// GLOBAL: 0x00472294
s16 g_472294 = -1;
// GLOBAL: 0x00472298
s16 g_472298 = -1;
// GLOBAL: 0x0047229c
s16 g_47229c = 0;
// GLOBAL: 0x004722a0
u8 g_4722a0[4] = { 100, 100, 100, 0 };
// GLOBAL: 0x004722a8
u8 g_4722a8 = 100;
// GLOBAL: 0x004722ac
u8 g_4722ac = 6;
// GLOBAL: 0x004722b4
s16 g_4722b4 = 35;
// GLOBAL: 0x004722b8
screen_t g_4722b8[15] =
{
    { sub_45f700, 0, sub_45fbc0 },
    { sub_409c00, 0, sub_409d80 },
    { sub_4547b0, 0, sub_454a70 },
    { sub_433080, 0, sub_4333f0 },
    { sub_451430, 0, sub_451900 },
    { sub_42c070, 0, sub_42c230 },
    { sub_460e20, 0, sub_460f30 },
    { sub_432cf0, 0, sub_432e90 },
    { sub_43f050, 0, sub_43f320 },
    { sub_44ffe0, 0, sub_44fff0 },
    { sub_44a800, 0, sub_44a930 },
    { sub_43be70, 0, sub_43bfa0 },
    { sub_457170, 0, sub_4572a0 },
    { sub_45d090, 0, sub_45d210 },
    { sub_41d690, 0, sub_41d750 }
};
// GLOBAL: 0x00472370
screenEntry_t g_472370[24] =
{
    { sub_461360, 3 },
    { sub_461380, 0 },
    { sub_4613b0, 2 },
    { sub_4613e0, 2 },
    { sub_461410, 7 },
    { sub_461450, 7 },
    { sub_461490, 7 },
    { sub_4614d0, 12 },
    { sub_461570, 11 },
    { sub_461590, 8 },
    { sub_461550, 2 },
    { sub_461530, 2 },
    { sub_4614e0, 2 },
    { sub_4615b0, 2 },
    { sub_4615f0, 2 },
    { sub_4616a0, 0 },
    { sub_461630, 0 },
    { sub_461670, 5 },
    { sub_461680, 5 },
    { sub_4616e0, 13 },
    { sub_461730, 14 },
    { sub_461350, 10 },
    { sub_461750, 7 },
    { sub_461750, 8 }
};
// GLOBAL: 0x00472430
u16 g_472430 = 0;
// GLOBAL: 0x00472434
s32 g_472434 = 1;
// GLOBAL: 0x00472a38
s32 g_472a38[28] =
{
     0,  0,  1,  2,  3,  6,  7,  8,  9, 12, 13,  9, 11, 10, 14, 15,
    19, 16, 17, 18, 22, 23, 20, 21,  5,  0,  4, 24
};
// GLOBAL: 0x00472aa8
s32 g_472aa8[28] = { 0, 2, 3, 4, 5, 6, 7, 8, 9, 12, 13, 9, 11, 10, 14, 15, 19, 16, 17, 18, 0, 1 };
// GLOBAL: 0x00472b18
s32 g_472b18[28] =
{
    20, 20, 20, 16, 16, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20
};
// GLOBAL: 0x00472b88
u8 g_472b88[48] =
{
    191, 192, 217,  32, 197, 196, 179, 195, 218, 193, 180,  35,  94,  60,  62, 126,
     33,  91, 220,  93, 222, 221, 123, 223, 125, 213, 203, 184, 198, 206, 181, 212,
    202, 190, 201, 205, 187, 186, 200, 188,  64, 216, 215
};
// GLOBAL: 0x00472bb8
s16 g_472bb8[3][14] =
{
    { 58, 30, 45, 46, 0, 0, 0, 0, 0, 199, 210, 81, 80, 0 },
    { 45, 46, 200, 208, 58, 42, 30, 86 },
    { 80, 81, 200, 208, 210, 211, 199, 207 }
};
// GLOBAL: 0x00472c10
controls_t g_472c10[17] = { { 0 } };
// GLOBAL: 0x00473050
s32 g_473050 = 0;
// GLOBAL: 0x00473054
s32 g_473054 = 0;
// GLOBAL: 0x00473058
spriteDef_t g_473058 = { 160, 40, { 1, 1, 1 }, 0, 0 };
// GLOBAL: 0x004739b8
s16 g_4739b8[8] = { 15, 4, 0, 0, 7, 11, 0, 0 };
// GLOBAL: 0x00474168
u8 g_474168[32] =
{
     9,  9,  9,  6,  6,  6, 10,  0,  9, 12, 12, 10, 10, 10, 10, 10,
     0, 10, 10,  0, 15,  0,  0,  0, 10,  6, 10, 10, 10, 10,  0,  0
};

// GLOBAL: 0x004cd220
s16 g_4cd220;
// GLOBAL: 0x004cd224
s16 g_4cd224;
// GLOBAL: 0x004cd228
s16 g_4cd228;
// GLOBAL: 0x004cd258
u16 g_4cd258;
// GLOBAL: 0x004cd25c
u16 g_4cd25c;
// GLOBAL: 0x004cd260
char g_4cd260[40];
// GLOBAL: 0x004cd288
textBox_t g_4cd288;
// GLOBAL: 0x004cd2ac
u16 g_4cd2ac;
// GLOBAL: 0x004cd2b0
u16 g_4cd2b0;
// GLOBAL: 0x005171a4
s32 g_5171a4;
// GLOBAL: 0x005171a8
s32 g_5171a8;
// GLOBAL: 0x005171ac
s32 g_5171ac;
// GLOBAL: 0x005200b4
u16 g_5200b4[8];
// GLOBAL: 0x005200c4
s32 g_5200c4;
// GLOBAL: 0x005443f0
u8 g_5443f0[256];
// GLOBAL: 0x005444f0
char g_5444f0[64];
// GLOBAL: 0x00544530
joystickState_t g_544530;
// GLOBAL: 0x00544574
char *g_544574;
// GLOBAL: 0x00544578
u8 g_544578;
// GLOBAL: 0x00544580
u8 g_544580[8];

// GLOBAL: 0x00519240
nameDecor_t *g_519240;
// GLOBAL: 0x00519244
u16 g_519244;

// FUNCTION: 0x0044f0a0
void sub_44f0a0(effect_t *cup)
{
    SVECTOR offset;
    VECTOR pos;

    g_472288 += cup->u.cup.speed;
    if (g_472288 > ONE)
    {
        g_472288 -= ONE;
    }
    offset.vx = Sin(g_472288) * 3;
    offset.vy = Cos(g_472288) * 2;
    offset.vz = 0;
    SetRotMatrix(&cup->u.cup.matrix);
    SetTransMatrix(&g_4734f8);
    sub_4491c0(&offset, &g_5445a0, &pos);
    cup->u.cup.unk_74 = (pos.vx + 150) >> 7;
    cup->u.cup.unk_76 = (s16)pos.vy >> 6;
    cup->world.vz = (cup->z + pos.vy + pos.vx) >> 9;
    cup->u.cup.lid->position.vz = cup->world.vz;
}

// FUNCTION: 0x0044f160
effect_t *sub_44f160(object_t *object, object_t *object2, s16 speed, s32 unk_4)
{
    effect_t *cup;
    SVECTOR rot;

    if (object != NULL)
    {
        cup = sub_44b880();
        if (cup != NULL)
        {
            cup->u.cup.lid = object;
            cup->u.cup.cup = object2;
            cup->u.cup.speed = speed;
            cup->u.cup.unk_74 = 0;
            cup->u.cup.unk_76 = 0;
            cup->u.cup.unk_78 = 0;
            rot.vx = object->rotation.vx;
            rot.vy = object->rotation.vy;
            rot.vz = object->rotation.vz;
            RotMatrix(&rot, &cup->u.cup.matrix);
            cup->world.vx = object->position.vx;
            cup->world.vy = object->position.vy;
            cup->world.vz = object->position.vz;
            cup->x = object->position.vx << 8;
            cup->y = object->position.vy << 8;
            cup->z = object->position.vz << 8;
            cup->u.cup.timer = -36;
            cup->type = 0x13;
        }
    }
    return cup;     /* BUG: not set when there is no object */
}

// FUNCTION: 0x0044f220
void sub_44f220(s16 visible)
{
    if (visible)
    {
        g_51604c->unk_6c = 0;
        g_516050->unk_6c = 0;
        return;
    }
    g_51604c->unk_6c = 1;
    g_516050->unk_6c = 1;
    g_51604c->rotation.vz += 0x2a8;
    g_516050->rotation.vz += 0x2a8;
    g_51604c->rotation.vz &= ONE - 1;
    g_516050->rotation.vz &= ONE - 1;
}

// FUNCTION: 0x0044f280
void sub_44f280(effect_t *cup)
{
    SVECTOR offset;
    VECTOR pos;
    SVECTOR rot;

    if (cup->u.cup.timer < -35)
    {
        return;
    }
    if (cup->u.cup.timer == -35)
    {
        sub_41d350(g_4cd220, 0);
        g_472290 = 1;
        g_47228c = 0;
        cup->u.cup.timer = -36;
        return;
    }
    if (g_47229c != 0)
    {
        sub_44f220(0);
    }
    if (cup->u.cup.timer == 300)
    {
        sub_429990(0);
        g_4cd220 = sub_41d140(0, 0x3d, 0, -5, 0x80, 0);
        g_472294 = -1;
        g_472298 = -1;
    }
    if (cup->u.cup.timer == 195)
    {
        sub_429990(1);
        sub_41d350(g_4cd220, 0);
        g_4cd224 = sub_41d140(0, 0x3e, 0, 0, 0x80, 0);
    }
    if (cup->u.cup.timer == 160)
    {
        sub_41d350(g_4cd224, 0);
        sub_41d070(0x10, 0, -12, 0x80, 0);
        g_47229c = 1;
    }
    if (cup->u.cup.timer > 150)
    {
        cup->u.cup.timer--;
    }
    else
    {
        offset.vx = Sin(g_47228c);
        offset.vy = Cos(g_47228c);
        offset.vz = 0;
        SetRotMatrix(&cup->u.cup.matrix);
        SetTransMatrix(&g_4734f8);
        sub_4491c0(&offset, &g_5445a0, &pos);
        if (g_47228c < -32000)
        {
            g_47228c = -32001;
            cup->u.cup.unk_74 = 0;
            cup->u.cup.timer--;
            cup->u.cup.unk_76 = 0;
        }
        else
        {
            g_47228c += g_47228c / 64 - cup->u.cup.speed;
            cup->u.cup.unk_76 = cup->u.cup.unk_74 = pos.vx >> 11;
        }
        /* BUG: this stores 16 bits of a 32-bit member, so the upper half keeps its old value.
           sub_44f0a0 stores all of it. */
        cup->u.cup.lid->position.vz = *(s16 *)&cup->world.vz =
            ((cup->z >> 8) - abs(Sin(g_47228c))) >> 8;
    }
    if (g_47228c < -5000 && g_472290 != 0)
    {
        offset.vx = 230;
        offset.vy = 10;
        offset.vz = -470;
        SetRotMatrix(&cup->u.cup.matrix);
        SetTransMatrix(&g_4734f8);
        sub_4491c0(&offset, &g_5445a0, &pos);
        pos.vx += cup->u.cup.lid->position.vx;
        pos.vy += cup->u.cup.lid->position.vy;
        pos.vz += cup->u.cup.lid->position.vz;
        sub_44f6b0(&pos, &cup->u.cup.lid->rotation);
        g_472294 = sub_41d140(0, 0x26, 0, 12, 0x7f, 0);
        g_472290 = 0;
    }
    else if (g_47228c < -8000 && g_472298 == -1)
    {
        g_472298 = sub_41d140(0, 0x26, 0, 12, 0x7f, 0);
    }
    if (cup->u.cup.timer == 149)
    {
        rot.vx = cup->u.cup.cup->rotation.vx;
        rot.vy = cup->u.cup.cup->rotation.vy;
        rot.vz = cup->u.cup.cup->rotation.vz;
        RotMatrix(&rot, &cup->u.cup.matrix);
        offset.vx = 230;
        offset.vy = 10;
        offset.vz = -470;
        SetRotMatrix(&cup->u.cup.matrix);
        SetTransMatrix(&g_4734f8);
        sub_4491c0(&offset, &g_5445a0, &pos);
        pos.vx += cup->u.cup.cup->position.vx;
        pos.vy += cup->u.cup.cup->position.vy;
        pos.vz += cup->u.cup.cup->position.vz;
        sub_44f6b0(&pos, &cup->u.cup.cup->rotation);
    }
    if (cup->u.cup.timer == 105)
    {
        g_47229c = 0;
        sub_44f220(1);
        sub_429990(2);
        g_4cd224 = sub_41d140(0, 0x3e, 0, 0, 0x80, 0);
        sub_41d350(g_472294, 0);
        sub_41d350(g_472298, 0);
    }
    if (cup->u.cup.timer == 70)
    {
        sub_41d350(g_4cd224, 0);
        sub_429990(3);
        rot.vx = cup->u.cup.lid->rotation.vx;
        rot.vy = cup->u.cup.lid->rotation.vy;
        rot.vz = cup->u.cup.lid->rotation.vz;
        RotMatrix(&rot, &cup->u.cup.matrix);
        g_4cd220 = sub_41d140(0, 0x3d, 0, -5, 0x80, 0);
    }
}

// FUNCTION: 0x0044f6b0
effect_t *sub_44f6b0(VECTOR *pos, SVECTOR *rot)
{
    effect_t *puff;
    SVECTOR angle;

    if (g_race.freeSpriteCount > 0)
    {
        puff = sub_44b880();
        if (puff != NULL)
        {
            puff->type = 0x19;
            angle.vx = Sin(rot->vz) / 4;
            angle.vy = -(Cos(rot->vz) / 4);
            angle.vz = rot->vz + 0x400;
            g_4cd228 = g_levelData.marks->unk_4 + 0x23;
            puff->u.puff.sprite = sub_408630(g_4cd228, pos, &angle, 220, 220, g_4722a0, 0, 1, 4);
            if (puff->u.puff.sprite != NULL)
            {
                puff->u.puff.sprite->unk_96 = -150;
            }
            puff->u.puff.life = 60;
            puff->u.puff.unk_4e = 0;
            puff->u.puff.unk_50 = 50;
        }
    }
    return puff;    /* BUG: not set when g_race.freeSpriteCount is 0 */
}

// FUNCTION: 0x0044f790
void sub_44f790(effect_t *puff)
{
    color_t color;

    if (g_4722a8 < 210)
    {
        g_4722a8 += g_4722ac;
        color.r = g_4722a8;
        color.g = g_4722a8;
        color.b = g_4722a8;
        sub_408e40(puff->u.puff.sprite, &color);
    }
    else
    {
        g_4722a8 = 150;
        puff->u.puff.life = 10;
        g_4722ac = 6;
    }
    if (puff->u.puff.life == 10)
    {
        sub_408cd0(puff->u.puff.sprite, g_levelData.marks->unk_4 + 0x24);
    }
    if (puff->u.puff.life-- < 1)
    {
        g_4722ac = 6;
        g_4722a8 = 10;
        sub_44b8d0(puff);
    }
}

// FUNCTION: 0x0044f830
void sub_44f830(effect_t *firework)
{
    SVECTOR rot;
    s32 dx, dy, dz;

    firework->u.firework.point++;
    if (firework->u.firework.lastPoint < firework->u.firework.point)
    {
        firework->u.firework.point = firework->u.firework.firstPoint;
    }
    dy = g_515c68[firework->u.firework.point].vy - firework->u.firework.sprite->position.vy;
    dx = g_515c68[firework->u.firework.point].vx - firework->u.firework.sprite->position.vx;
    dz = g_515c68[firework->u.firework.point].vz - firework->u.firework.sprite->position.vz;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = ArcTan(-dy, dx);
    RotMatrix(&rot, &firework->u.firework.matrix);
    firework->velocity.vx = dx * 2;
    firework->u.firework.angle = 0;
    firework->velocity.vy = dy * 2;
    firework->velocity.vz = dz * 2;
    firework->x = firework->u.firework.sprite->position.vx << 8;
    firework->y = firework->u.firework.sprite->position.vy << 8;
    firework->z = firework->u.firework.sprite->position.vz << 8;
    firework->world.vx = firework->x / 256;
    firework->world.vy = firework->y / 256;
    firework->world.vz = firework->z / 256;
    firework->unk_30 = 0;
    firework->u.firework.life = 0x80;
}

// FUNCTION: 0x0044f940
effect_t *sub_44f940(u16 first, u16 last, s16 timer)
{
    effect_t *firework;
    SVECTOR rot = {0, 0, 0};
    VECTOR pos = {0, 0, 0};
    u8 color[4] = {100, 100, 100};
    s16 image;

    image = g_levelData.marks->unk_4 + 0x23;
    pos.vx = g_515c68[first].vx;
    pos.vy = g_515c68[first].vy;
    pos.vz = g_515c68[first].vz;
    if ((firework = sub_44b880()) != NULL)
    {
        firework->u.firework.firstPoint = first;
        firework->u.firework.point = first;
        firework->u.firework.lastPoint = last;
        firework->u.firework.timer = timer;
        firework->u.firework.sprite = sub_408630(image, &pos, &rot, 150, 150, color, 1, 1, 0);
        firework->type = 0x15;
        sub_44f830(firework);
    }
    return firework;
}

// FUNCTION: 0x0044fa30
void sub_44fa30(effect_t *firework)
{
    SVECTOR offset;
    VECTOR pos;
    s16 life;

    life = firework->u.firework.life;
    offset.vx = Sin(firework->u.firework.angle) << 2;
    offset.vy = Cos(firework->u.firework.angle) * 2;
    offset.vz = 0;
    SetRotMatrix(&firework->u.firework.matrix);
    SetTransMatrix(&g_4734f8);
    sub_4491c0(&offset, &g_5445a0, &pos);
    firework->u.firework.angle += 0x40;
    if (firework->u.firework.angle > ONE)
    {
        firework->u.firework.angle %= ONE;
    }
    if (life % 5 == 0)
    {
        sub_408cd0(firework->u.firework.sprite, g_levelData.marks->unk_4 + g_4722b4);
        g_4722b4++;
        if (g_4722b4 > 50)
        {
            g_4722b4 = 35;
        }
    }
    if (life > 64)
    {
        firework->x += firework->velocity.vx;
        firework->y += firework->velocity.vy;
        firework->z += firework->velocity.vz;
        firework->world.vx = (pos.vx + firework->x) / 256;
        firework->world.vy = (pos.vy + firework->y) / 256;
        firework->world.vz = (pos.vx + firework->z) / 256;    /* BUG: pos.vz */
        firework->u.firework.sprite->position.vx = firework->world.vx;
        firework->u.firework.sprite->position.vy = firework->world.vy;
        firework->u.firework.sprite->position.vz = firework->world.vz;
    }
    if (life < 65)
    {
        firework->world.vx = (firework->x + pos.vx) / 256;
        firework->world.vy = (firework->y + pos.vy) / 256;
        firework->world.vz = (firework->z + pos.vx) / 256;    /* BUG: pos.vz */
        firework->u.firework.sprite->position.vx = firework->world.vx;
        firework->u.firework.sprite->position.vy = firework->world.vy;
        firework->u.firework.sprite->position.vz = firework->world.vz;
    }
    if (firework->u.firework.timer == life)
    {
        sub_44f830(firework);
    }
    if (firework->u.firework.timer < life)
    {
        firework->u.firework.life--;
    }
}

// FUNCTION: 0x0044fc10
void sub_44fc10(effect_t *caster, groundHit_t *ground)
{
    SVECTOR v;
    VECTOR pos;
    sheet_t *sheet;
    s32 height;

    if (caster->shadow != NULL)
    {
        if (caster->unk_30 == 0)
        {
            sheet = ground->sheet;
            height = caster->world.vz - ground->z;
            v.vx = ground->x + sheet->unk_90 * height / ONE;
            v.vy = ground->y + sheet->unk_94 * height / ONE;
            v.vz = ground->unk_8;
            if (height < -20 && v.vx > 0 && v.vy > 0 && sheet->corners[1].vx > v.vx
                && sheet->corners[2].vy > v.vy)
            {
                SetTransMatrix(&sheet->matrix);
                SetRotMatrix(&sheet->matrix);
                sub_4491c0(&v, &g_5445a0, &pos);
                caster->shadow->position.vx = pos.vx;
                caster->shadow->position.vy = pos.vy;
                caster->shadow->position.vz = pos.vz;
                if (sheet->uneven != 0)
                {
                    caster->shadow->rotation.vy = ground->slopeY;
                    caster->shadow->rotation.vx = ground->slopeX;
                }
                else
                {
                    caster->shadow->rotation.vy = -sheet->rotation.vy;
                    caster->shadow->rotation.vx = -sheet->rotation.vx;
                }
                caster->shadow->visible = 1;
            }
            else
            {
                caster->shadow->visible = 0;
            }
        }
        else
        {
            caster->shadow->visible = 0;
        }
    }
}

// FUNCTION: 0x0044fd70
void sub_44fd70(textBox_t *item, s32 selected)
{
    u16 shade;

    if (selected)
    {
        g_472430 = (g_472430 + 4) % 96;
        if (g_472430 > 48)
        {
            shade = 176 - g_472430;
        }
        else
        {
            shade = g_472430 + 80;
        }
        sub_40cbe0(item, shade, shade, shade, item->unk_18, item->scale);
    }
    else
    {
        sub_40cbe0(item, 0x40, 0x40, 0x40, item->unk_18, item->scale);
    }
}

// FUNCTION: 0x0044fde0
void sub_44fde0(s32 screen)
{
    sub_458410();
    if (g_4722b8[screen].unk_00 != NULL)
    {
        ((void (*)(s32, s32))g_4722b8[screen].unk_00)(0, 0);
    }
}

// FUNCTION: 0x0044fe00
void sub_44fe00(u8 key)
{
    u16 entry;
    s32 i;

    entry = sub_445cc0(key);
    g_51919c = 2;
    g_race.unk_194 = 0;
    if (key != 'T')
    {
        g_race.unk_194 = 1;
    }
    g_race.unk_190 = sub_448c40();
    g_472434 = 1;
    g_544578 = g_game->playerCount;
    for (i = 0; i < 8; i++)
    {
        g_544580[i] = g_game->players[i].controller;
    }
    if ((entry >= 1 && entry <= 21) || key == 'V' || key == 'W' || key == 'X')
    {
        entry--;
        g_517690 = g_472370[entry].next;
        if (g_472370[entry].enter != NULL)
        {
            g_472370[entry].enter();
        }
        if (g_517690 != 15)
        {
            sub_458410();
            sub_44fde0(g_517690);
        }
    }
}

// FUNCTION: 0x0044fed0
s32 sub_44fed0(void)
{
    s32 result;

    result = g_4722b8[g_517690].run();
    sub_451190();
    return result;
}

// FUNCTION: 0x0044fef0
void sub_44fef0(u8 key)
{
    s32 i;

    sub_458410();
    g_52008c = 0;
    g_51919c = 2;
    g_5200c4 = 1;
    if (g_5191cc != 0)
    {
        g_game->playerCount = g_544578;
        for (i = 0; i < 8; i++)
        {
            sub_422710(i, g_544580[i]);
        }
        return;
    }
    if (key != 'A' && key != 'R' && key != 'S')
    {
        g_race.carCount = g_game->playerCount;
        sub_4098f0();
        for (i = 0; i < 8; i++)
        {
            sub_422710(i, g_game->players[i].controller);
            g_game->unk_c1[i] = g_game->players[i].controller;
        }
    }
}

// FUNCTION: 0x0044ffb0
void sub_44ffb0(void)
{
    sub_41d3b0(7, 0);
    g_5191cc = 1;
}

// FUNCTION: 0x0044ffd0
void sub_44ffd0(void)
{
    g_5191cc = 0;
}

// FUNCTION: 0x0044ffe0
void sub_44ffe0(void)
{
}

// FUNCTION: 0x0044fff0
s32 sub_44fff0(void)
{
    return 0;
}

// FUNCTION: 0x00450000
void sub_450000(void)
{
    g_5171a0 = g_levelData.images;
    g_5171a0[96].flags.all |= 0x1000;
}

// FUNCTION: 0x00450020
void sub_450020(void)
{
    s32 current;
    s32 row;
    s32 col;
    s32 i;
    u8 c;
    u16 letter;

    current = (u16)sub_445cc0('a');
    g_519214 = g_levelData.camp;
    sub_450000();
    sub_45c800();
    sub_422700();
    for (row = 0; row < 51; row++)
    {
        for (col = 0; col < 30; col++)
        {
            c = g_472438[row * MAP_COLUMNS + col];
            if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
            {
                letter = sub_445cc0(c);
                g_4d5340[letter].mapX = col * 0x5000 - 0x4afff;
                g_4d5340[letter].mapY = row * 0x5000 - 0x7d000;
                g_4d5340[letter].mood = 0;
                g_4d5340[letter].expression = 0;
                g_4d5340[letter].bobStep = 0;
                g_4d5340[letter].slide = 0;
                g_4d5340[letter].visible = 0;
                g_4d5340[letter].unk_c = 0;
                if (c >= 'A' && c <= 'Z')
                {
                    g_4d5340[letter].isLetter = 1;
                }
                else
                {
                    g_4d5340[letter].isLetter = 0;
                }
                g_4d5340[letter].unk_14 = 1;
                if (c == 'a')
                {
                    g_4d5340[letter].image = g_5171a0 + 12;
                }
            }
        }
    }
    for (i = 0; i < 28; i++)
    {
        g_4d5340[i].unk_38 = g_5171a0 + 19 + g_472a38[i];
        g_4d5340[i].unk_3c = g_5171a0 + 44;
        g_4d5340[i].unk_24 = 0;
        g_4d5340[i].y = 60;
        g_4d5340[i].x = 90;
        g_4d5340[i].unk_20 = g_472b18[i];
        if (g_4d5340[i].isLetter)
        {
            g_4d5340[i].image = g_5171a0;
            g_4d5340[i].unk_40 = g_5171a0 + 76 + g_472aa8[i];
            g_4d5340[i].baseImage = 0;
        }
        else
        {
            if (current == i)
            {
                g_4d5340[i].image = g_5171a0 + 12;
                g_4d5340[i].baseImage = 12;
            }
            else
            {
                g_4d5340[i].image = g_5171a0 + 6;
                g_4d5340[i].baseImage = 6;
            }
            g_4d5340[i].unk_40 = NULL;
        }
    }
    g_519244 = *g_levelData.bobj;
    g_519240 = (nameDecor_t *)(g_levelData.bobj + 1);
}

/* Only the address the cursor loop counts from differs. */
// FUNCTION: 0x00450230
void sub_450230(void)
{
    s32 i;
    u16 kind;
    image_t *sheet;

    sub_433a10(&g_5171a8, &g_5171ac);
    for (i = 27; i > 0; i--)
    {
        if (g_4d5340[i].visible != 0)
        {
            sub_450a30(g_4d5340[i].unk_38, (g_5171a8 >> 8) - (g_4d5340[i].mapX >> 8),
                       (g_5171ac >> 8) - (g_4d5340[i].mapY >> 8), 0, g_4d5340[i].x, 0x46,
                       g_4d5340[i].activeStep);
        }
        if (g_4d5340[i].unk_c != 0)
        {
            sub_450990(g_4d5340[i].unk_3c, (g_5171a8 >> 8) - (g_4d5340[i].mapX >> 8),
                       (g_5171ac >> 8) - (g_4d5340[i].mapY >> 8), 0, g_4d5340[i].y, 0x47);
        }
        if (g_4d5340[i].isLetter != 0)
        {
            sub_450990(g_4d5340[i].unk_40, (g_5171a8 >> 8) - (g_4d5340[i].mapX >> 8),
                       (g_5171ac >> 8) - (g_4d5340[i].mapY >> 8), 0, g_4d5340[i].unk_20, 0x48);
        }
        if (g_4d5340[i].unk_14 != 0)
        {
            if (i < 22)
            {
                sub_450990(&g_5171a0[g_4d5340[i].expression],
                           (g_5171a8 >> 8) - (g_4d5340[i].mapX >> 8),
                           (g_5171ac >> 8) - (g_4d5340[i].mapY >> 8),
                           (g_5171a0[g_4d5340[i].expression].size.w >> 1)
                               - (g_5171a0[18].size.w >> 1)
                               + g_4739b8[g_4d5340[i].expression],
                           g_5171a0[18].size.h
                               - g_5171a0[g_4d5340[i].expression].size.h - 57, 0x49);
                sub_450990(&g_5171a0[18], (g_5171a8 >> 8) - (g_4d5340[i].mapX >> 8),
                           (g_5171ac >> 8) - (g_4d5340[i].mapY >> 8), 0, -20, 0x49);
            }
            else
            {
                sub_450990(g_4d5340[i].image, (g_5171a8 >> 8) - (g_4d5340[i].mapX >> 8),
                           (g_5171ac >> 8) - (g_4d5340[i].mapY >> 8), 0, -20, 0x49);
            }
        }
    }
    for (i = 0; i < g_519244; i++)
    {
        sheet = g_5171a0 + 97;
        kind = g_519240[i].sprite;
        if (kind & 0x8000)
        {
            sub_450990(&sheet[kind & 0x7fff], (g_5171a8 >> 8) - (g_519240[i].x >> 8),
                       (g_5171ac >> 8) - (g_519240[i].y >> 8), 0, g_519240[i].unk_0c, 0x46);
        }
        else
        {
            sub_450990(&sheet[kind], (g_5171a8 >> 8) - (g_519240[i].x >> 8),
                       (g_5171ac >> 8) - (g_519240[i].y >> 8), 0, g_519240[i].unk_0c, 0x46);
        }
    }
    for (i = g_game->playerCount - 1; i >= 0; i--)
    {
        sub_450990(g_4d12a0[i].sprite, g_4d12a0[i].unk_1a - (g_4d12a0[i].x >> 8) + (g_5171a8 >> 8),
                   g_4d12a0[i].unk_1c - (g_4d12a0[i].y >> 8)
                       + (g_5171ac >> 8), 0, g_4d12a0[i].unk_18 - 16,
                   0x51);
    }
    for (i = 0; i < 64; i++)
    {
        if (g_4d1500[i].sprite != 0xff)
        {
            sheet = &g_5171a0[60 + g_4d1500[i].sprite];
            sub_450990(sheet, (g_5171a8 >> 8) - (g_4d1500[i].x >> 8),
                       (g_5171ac >> 8) - (g_4d1500[i].y >> 8), g_4d1500[i].unk_8,
                           g_4d1500[i].unk_c, 0x50);
        }
    }
    sub_4505a0(g_5171a8, g_5171ac);
    g_5171a0[96].flags.all |= 0x100;
    sub_43c1b0(&g_5171a0[96], 2, 0x1a4, 0x20);
}

// FUNCTION: 0x004505a0
void sub_4505a0(s32 cameraX, s32 cameraY)
{
    s32 i, j;
    s32 sx, sy;
    s32 startCol, startRow, startY;
    s32 col, screenX, screenY;
    s32 x, y;
    image_t *tile;
    s16 volume;

    x = (cameraX >> 8) + 0x190000;
    y = (cameraY >> 8) + 0x190000;
    g_5171a4 = 100000;
    screenX = y % 80 - x % 80 + 280;
    screenY = startY = sy = (-0x190000 - y % 80 - x % 80) / 2 + 0xc80c8;
    col = startCol = i = x / 80 - 0x5000;
    startRow = j = y / 80 - 0x5000;
    sx = screenX;
    while (sx > -80)
    {
        for (; sy > -80; sy -= 80, i--, j--)
        {
            tile = sub_450810(i, j);
            tile->flags.all |= 0x8000;
            sub_43c1b0(tile, 100, sx, sy);
        }
        i = startCol + 1;
        j = startRow + 1;
        sy = startY + 80;
        for (; sy < 480; sy += 80, i++, j++)
        {
            tile = sub_450810(i, j);
            tile->flags.all |= 0x8000;
            sub_43c1b0(tile, 100, sx, sy);
        }
        i = --startCol;
        j = startRow;
        sy = startY -= 40;
        sx -= 80;
    }
    sy = screenY + 40;
    startY = screenY;
    startY += 40;
    i = col;
    i++;
    startCol = i;
    sx = screenX + 80;
    startRow = j;
    while (sx < 640)
    {
        for (; sy > -80; sy -= 80, j--, i--)
        {
            tile = sub_450810(i, j);
            tile->flags.all |= 0x8000;
            sub_43c1b0(tile, 100, sx, sy);
        }
        i = startCol + 1;
        j = startRow + 1;
        sy = startY + 80;
        for (; sy < 480; sy += 80, i++, j++)
        {
            tile = sub_450810(i, j);
            tile->flags.all |= 0x8000;
            sub_43c1b0(tile, 100, sx, sy);
        }
        i = ++startCol;
        j = startRow;
        sy = startY += 40;
        sx += 80;
    }
    if (g_5171a4 > 400)
    {
        volume = 0;
    }
    else
    {
        volume = -(g_5171a4 * 80) / 400 + 80;
    }
    sub_41d3a0(3, volume);
    sub_41d3a0(4, volume);
}

/* The last return but one loads g_5171a0 into eax here, into ecx in the original. The other
   differences follow from that: its instruction is one byte longer and moves the switch table. */
// FUNCTION: 0x00450810
image_t *sub_450810(s32 col, s32 row)
{
    u8 *map = g_472438;
    s32 u, v;
    u16 i;
    u8 c;
    s32 tile;
    s32 distance;

    u = col * 80 - (g_5171a8 >> 8);
    v = row * 80 - (g_5171ac >> 8);
    col += 15;
    row += 25;
    if (col >= 0 && col < 30 && row >= 0 && row < 51)
    {
        c = map[row * MAP_COLUMNS + col];
    }
    else
    {
        c = ' ';
    }
    switch (c)
    {
    case '*':
    case '0': case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8': case '9':
    case 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G':
    case 'H': case 'I': case 'J': case 'K': case 'L': case 'M': case 'N':
    case 'O': case 'P': case 'Q': case 'R': case 'S': case 'T': case 'U':
    case 'V': case 'W': case 'X': case 'Y': case 'Z':
    case 'b': case 'c': case 'd': case 'e': case 'f':
        return &g_5171a0[166];
    case 'a':
        return &g_5171a0[165];
    }
    for (i = 0; g_472b88[i] != 0; i++)
    {
        if (g_472b88[i] == c)
        {
            tile = i + 160;
            if (tile >= 185 && tile <= 193)
            {
                distance = SquareRoot12(u * u + v * v);
                if (distance < g_5171a4)
                {
                    g_5171a4 = distance;
                }
            }
            return &g_5171a0[tile];
        }
    }
    return &g_5171a0[163];
}

// FUNCTION: 0x00450990
void sub_450990(image_t *sprite, s32 u, s32 v, s32 dx, s32 dy, u16 z)
{
    s32 bottom, x, top;

    if (sprite != NULL && u < 640 && u >= -640 && v < 480 && v >= -480)
    {
        bottom = 0xc80f0 - (0x190000 + v + u) / 2 - dy;
        v -= sprite->size.w >> 1;
        v -= u;
        x = v + dx + 320;
        top = bottom - sprite->size.h;
        if (top < 480 && bottom >= 0)
        {
            sprite->flags.all |= 0x8000;
            sub_43c1b0(sprite, z, x, top);
        }
    }
}

// FUNCTION: 0x00450a30
void sub_450a30(image_t *sprite, s32 u, s32 v, s32 dx, s32 dy, u16 z, u16 unk)
{
    s32 x, bottom, top;

    if (sprite != NULL && u < 640 && u >= -640 && v < 480 && v >= -480)
    {
        bottom = 0xc80f0 - (0x190000 + v + u) / 2 - dy;
        x = v - (sprite->size.w >> 1) - u + dx + 320;
        top = bottom - sprite->size.h;
        if (top < 480 && bottom >= 0)
        {
            sprite->flags.all |= 0x8000;
            sub_43c240(z, x, top, unk);
            sub_43c1b0(sprite, z, x, top);
        }
    }
}

// FUNCTION: 0x00450af0
void sub_450af0(void)
{
    s32 rowY, found, col, y;
    s32 startX, startY, endY;
    s32 row, tile;

    found = 0;
    row = 0;
    for (rowY = -0x7d000; row < 51 && !found; rowY += 0x5000, row++)
    {
        for (col = 0; col < 30 && !found; col++)
        {
            if (g_472438[row * MAP_COLUMNS + col] == '*')
            {
                startX = -0x7d000;
                startY = -0x4b000;
                endY = 0x4b000;
                found = 1;
                y = rowY;
            }
        }
    }
    sub_433a70(--col, tile = row - 1);
    sub_433a90(startX, y, startY, endY);
    sub_4223f0(col, g_game->unk_74 != 0 ? tile : row + 2);
    sub_424660(g_5171a0, 0xcb, 0);
}

// FUNCTION: 0x00450bc0
u8 *sub_450bc0(void)
{
    return g_5443f0;
}

// FUNCTION: 0x00450bd0
joystickState_t *sub_450bd0(void)
{
    return &g_544530;
}

// FUNCTION: 0x00450be0
controls_t *sub_450be0(void)
{
    return g_472c10;
}

// FUNCTION: 0x00450bf0
void sub_450bf0(char c)
{
    if (g_473050 != 0 && g_473054 != 0)
    {
        if (c == '\b')
        {
            if (g_544574 > g_5444f0)
            {
                g_544574--;
            }
            *g_544574 = 0;
        }
        else if (g_544574 - g_5444f0 < 50 && sub_40cb40(&g_51763c, g_5444f0) <= 340)
        {
            if (c >= 'a' && c <= 'z')
            {
                c -= 'a' - 'A';
            }
            if (c >= ' ' && c <= 127 && c != '(' && c != ')' && g_474168[c] != 0)
            {
                *g_544574 = c;
                g_544574++;
                *g_544574 = 0;
            }
        }
    }
}

// FUNCTION: 0x00450ca0
void sub_450ca0(char c)
{
    if (g_473050 != 0 && c == '\r')
    {
        g_473054++;
    }
}

// FUNCTION: 0x00450cc0
void sub_450cc0(void)
{
    g_544574 = g_5444f0;
    g_5444f0[0] = 0;
}

// FUNCTION: 0x00450ce0
void sub_450ce0(void)
{
    g_5200c4 = 1;
    g_473050 = 0;
    g_473054 = 0;
    sub_450cc0();
    sub_40cd30(&g_4cd288, &g_517650, 1, 1, -160, -20, 320, 40);
}

// FUNCTION: 0x00450d20
s32 sub_450d20(s32 player)
{
    s32 keys;
    s32 i;

    keys = 0;
    if (player == -1)
    {
        for (i = 0; i < 14; i++)
        {
            if (g_5443f0[g_472bb8[0][i]] & 0x80)
            {
                keys |= 1 << i;
            }
        }
    }
    else
    {
        for (i = 0; i < 14; i++)
        {
            if (g_5443f0[g_472bb8[player + 1][i]] & 0x80)
            {
                keys |= 1 << i;
            }
        }
        if (player == 1)
        {
            keys |= 0x8000;
        }
    }
    if (g_4734f0 == 1 || g_4734f0 == 3)
    {
        if (g_5443f0[0xcb] & 0x80)
        {
            keys |= 1;
        }
        if (g_5443f0[0xcd] & 0x80)
        {
            keys |= 2;
        }
        if (g_5443f0[1] & 0x80)
        {
            keys |= 0x80;
        }
        if (g_5443f0[0x1c] & 0x80)
        {
            keys |= 0x100;
        }
    }
    else if (g_5443f0[1] & 0x80)
    {
        sub_404d40(0);
    }
    if (g_473050 != 0)
    {
        if (g_473054 == 2)
        {
            if (g_544574 != g_5444f0)
            {
                keys |= 0x2000;
            }
            keys |= 0x4000;
            g_473054 = 0;
            g_473050 = 0;
        }
        if (sub_40cb40(&g_51763c, g_5444f0) > 340 || g_544574 - g_5444f0 >= 50)
        {
            keys |= 0x2000;
        }
    }
    return keys;
}

// FUNCTION: 0x00450e60
s32 sub_450e60(s32 pad)
{
    s32 keys;
    s32 buttons;
    s32 i;

    keys = 0;
    buttons = g_544530.state[pad - 1];
    if (buttons == -1)
    {
        return -1;
    }
    if (buttons & 0x80000000)
    {
        keys = 0x8000;
    }
    for (i = 0; i < 14; i++)
    {
        if (g_472c10[pad][i] & buttons)
        {
            keys |= 1 << i;
        }
    }
    return keys;
}

// FUNCTION: 0x00450eb0
u16 sub_450eb0(void)
{
    u16 keys;
    s32 i;

    keys = 0;
    for (i = 0; i < 18; i++)
    {
        keys |= g_520090[i];
    }
    return keys & 0x7fff;
}

// FUNCTION: 0x00450ed0
s32 sub_450ed0(s32 buttons)
{
    s32 count;
    s32 pads;
    s32 i;

    count = 0;
    pads = 0;
    if (buttons)
    {
        for (i = 0; i < 18; i++)
        {
            if (g_game->controllers[i] >= 0)
            {
                if (g_4cd25c & (1 << i))
                {
                    count++;
                }
                pads++;
            }
        }
        if (pads == 0)
        {
            return g_4cd2ac;
        }
    }
    else
    {
        for (i = 0; i < 18; i++)
        {
            if (g_game->controllers[i] >= 0)
            {
                if (g_4cd258 & (1 << i))
                {
                    count++;
                }
                pads++;
            }
        }
        if (pads == 0)
        {
            return g_4cd2b0;
        }
    }
    return count;
}

// FUNCTION: 0x00450f60
void sub_450f60(u8 *map)
{
    memset(map, 0xff, 18);
    g_5200c4 = 1;
}

// FUNCTION: 0x00450f80
s32 sub_450f80(u16 mask)
{
    s32 i;

    for (i = 0; i < 18; i++)
    {
        if (g_520090[i] & mask)
        {
            return i;
        }
    }
    return -1;
}

// FUNCTION: 0x00450fa0
u16 sub_450fa0(u8 *map)
{
    u16 keys;
    s32 i;

    keys = 0;
    for (i = 0; i < 18; i++)
    {
        if (map[i] == 0xff)
        {
            keys |= g_520090[i];
        }
    }
    return keys & 0x7fff;
}

// FUNCTION: 0x00450fd0
void sub_450fd0(s32 split)
{
    s32 i;
    s32 keys;

    g_4cd258 = 0;
    g_4cd2b0 = 0;
    g_4cd2ac = 0;
    if (split)
    {
        for (i = 0; i < 8; i++)
        {
            if (i == 0)
            {
                keys = sub_450d20(-1);
            }
            else
            {
                keys = sub_450e60(i);
            }
            if (keys != -1)
            {
                sub_451060(split, i, keys, 1);
            }
            else
            {
                sub_451060(split, i, 0, 0);
            }
        }
    }
    else
    {
        for (i = 0; i < 8; i++)
        {
            if (i < 2)
            {
                keys = sub_450d20(i);
            }
            else
            {
                keys = sub_450e60(i - 1);
            }
            if (keys != -1)
            {
                sub_451060(split, i, keys, 1);
            }
            else
            {
                sub_451060(split, i, 0, 0);
            }
        }
    }
}

// FUNCTION: 0x00451060
void sub_451060(s32 split, s32 slot, u16 keys, s32 connected)
{
    s8 controller;
    s32 drivingSlot, buttonsSlot;
    u16 driving;
    u16 buttons;
    u16 bit;

    if (!g_5200c4 && (keys & 0x7fff))
    {
        keys = (keys & 0x8000) | g_5200c8;
    }
    controller = g_game->controllers[slot];
    if (controller >= 0 && controller < 8)
    {
        if (split)
        {
            drivingSlot = controller * 2;
            buttonsSlot = drivingSlot + 1;
            driving = 0;
            buttons = 0;
            if (keys & 4)
            {
                driving = 1;
            }
            if (keys & 8)
            {
                driving |= 2;
            }
            if (keys & 2)
            {
                driving |= 0x40;
            }
            if (keys & 1)
            {
                driving |= 0x20;
            }
            else
            {
                driving |= 0x10;
            }
            if (keys & 0x1000)
            {
                buttons = 1;
            }
            if (keys & 0x800)
            {
                buttons |= 2;
            }
            if (keys & 0x200)
            {
                buttons |= 0x40;
            }
            if (keys & 0x400)
            {
                buttons |= 0x20;
            }
            else
            {
                buttons |= 0x10;
            }
            g_5200b4[drivingSlot] = driving;
            g_5200b4[buttonsSlot] = buttons;
        }
        else
        {
            g_5200b4[controller] = keys;
        }
    }
    else if (split && (keys & 0x202))
    {
        keys |= 0x40;
    }
    g_520090[slot] = keys;
    if (connected)
    {
        bit = 1 << slot;
        g_4cd258 |= bit;
        g_4cd2b0++;
        if (!(keys & 0x8000))
        {
            g_4cd25c |= bit;
            g_4cd2ac++;
        }
    }
}

// FUNCTION: 0x00451180
u16 sub_451180(s32 index)
{
    return g_5200b4[index];
}

// FUNCTION: 0x00451190
void sub_451190(void)
{
    u8 needed;
    u8 connected;

    needed = sub_450ed0(g_game->gameType == 9);
    connected = sub_409b40();
    if (g_472434 == 0)
    {
        g_5200c4 = 0;
        sub_40cda0("NO DONGLE DETECTED", &g_4cd288, 0);
        sub_43c3b0(&g_473058, 0, -160, -20);
        sub_43c3b0(&g_473058, 0, 0, -20);
        return;
    }
    if (connected > needed)
    {
        g_5200c4 = 0;
        sprintf(g_4cd260, "%d CONTROLLERS ARE REQUIRED", connected);
        sub_40cda0(g_4cd260, &g_4cd288, 0);
        sub_43c3b0(&g_473058, 0, -160, -20);
        sub_43c3b0(&g_473058, 0, 0, -20);
        return;
    }
    if (g_race.unk_190 == 0 && g_race.unk_194 != 0)
    {
        g_5200c4 = 0;
        sub_40cda0("NO CD PRESENT", &g_4cd288, 0);
        sub_43c3b0(&g_473058, 0, -160, -20);
        sub_43c3b0(&g_473058, 0, 0, -20);
        return;
    }
    g_5200c4 = 1;
}

// FUNCTION: 0x004512c0
s32 sub_4512c0(void)
{
    s32 i;

    for (i = 0; i < 256; i++)
    {
        if (g_5443f0[i] & 0x80)
        {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x004512f0
void sub_4512f0(menuModel_t *object)
{
    MATRIX m;
    model_t *model;
    poly_t *part;
    s32 vertices;
    s32 i;

    RotMatrix(&object->angle, &m);
    ScaleMatrix(&m, &object->scale);
    TransMatrix(&m, &object->pos);
    if (g_4734c8 != 0)
    {
        if (object->colours == NULL)
        {
            model = g_levelData.models[object->model];
            if (model == NULL)
            {
                return;
            }
            vertices = 0;
            sub_404610(object->model);
            part = model->polygons;
            for (i = 0; i < model->polygonCount; i++)
            {
                vertices += part->cornerCount;
                if (part->corners[0].texture & 0x8000)
                {
                    vertices += part->cornerCount;
                }
                part = (poly_t *)((u8 *)part + part->size);
            }
            object->colours = malloc(vertices * 4);
            memset(object->colours, 0, vertices * 4);
        }
        sub_41bce0(object->model, object->colours, &m, 1);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        sub_442a50();
        sub_40adb0(g_levelData.models[object->model], 0, object->colours);
        sub_442aa0();
    }
    else
    {
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        if (object->pos.vz < 2000)
        {
            sub_40adb0(g_levelData.models[object->model], 0, NULL);
        }
        else
        {
            sub_40adb0(g_levelData.models[object->model + 1], 0, NULL);
        }
    }
}
