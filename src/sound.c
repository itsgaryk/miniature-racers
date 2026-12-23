/* sound.c -- objects placed in the scene, playing samples, collision maps */

#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "directx.h"
#include "music.h"
#include "sound.h"

// GLOBAL: 0x0046de40
s16 g_46de40[12] = { 0 };
// GLOBAL: 0x0046ded8
sampleInfo_t g_46ded8[110] =
{
    { 0, 54, 75 },
    { 1, 54, 75 },
    { 2, 54, 75 },
    { 3, 54, 75 },
    { 4, 54, 75 },
    { 5, 54, 75 },
    { 6, 54, 75 },
    { 7, 54, 75 },
    { 8, 48, 59 },
    { 9, 54, 0 },
    { 10, 54, 75 },
    { 11, 54, 75 },
    { 12, 54, 75 },
    { 13, 54, 75 },
    { 14, 54, 75 },
    { 15, 54, 75 },
    { 16, 54, 75 },
    { 17, 54, 59 },
    { 18, 54, 75 },
    { 19, 54, 75 },
    { 20, 54, 59 },
    { 21, 54, 59 },
    { 22, 54, 59 },
    { 23, 54, 59 },
    { 24, 54, 75 },
    { 25, 54, 75 },
    { 26, 54, 75 },
    { 27, 54, 75 },
    { 28, 54, 75 },
    { 29, 54, 75 },
    { 30, 54, 75 },
    { 31, 54, 75 },
    { 32, 54, 75 },
    { 33, 54, 75 },
    { 34, 54, 75 },
    { 35, 54, 75 },
    { 36, 54, 75 },
    { 37, 54, 75 },
    { 38, 54, 75 },
    { 39, 54, 75 },
    { 40, 54, 75 },
    { 41, 54, 75 },
    { 42, 54, 35 },
    { 43, 54, 75 },
    { 44, 54, 75 },
    { 45, 54, 75 },
    { 46, 54, 47 },
    { 47, 54, 75 },
    { 48, 54, 75 },
    { 49, 54, 75 },
    { 50, 54, 70 },
    { 51, 54, 70 },
    { 52, 54, 70 },
    { 53, 54, 70 },
    { 54, 54, 70 },
    { 55, 54, 75 },
    { 56, 54, 75 },
    { 57, 54, 75 },
    { 58, 54, 75 },
    { 59, 54, 75 },
    { 60, 54, 113 },
    { 61, 54, 113 },
    { 62, 54, 113 },
    { 63, 54, 75 },
    { 64, 54, 75 },
    { 65, 54, 75 },
    { 66, 54, 75 },
    { 67, 54, 75 },
    { 68, 54, 75 },
    { 69, 54, 75 },
    { 70, 54, 59 },
    { 71, 54, 59 },
    { 72, 54, 59 },
    { 73, 54, 59 },
    { 74, 54, 59 },
    { 75, 54, 59 },
    { 76, 54, 59 },
    { 77, 54, 59 },
    { 78, 54, 59 },
    { 79, 54, 59 },
    { 80, 54, 59 },
    { 81, 54, 59 },
    { 82, 54, 59 },
    { 83, 54, 59 },
    { 84, 54, 59 },
    { 85, 54, 59 },
    { 86, 54, 59 },
    { 87, 54, 59 },
    { 88, 54, 59 },
    { 89, 54, 59 },
    { 90, 54, 59 },
    { 91, 54, 75 },
    { 92, 54, 75 },
    { 93, 54, 75 },
    { 94, 54, 75 },
    { 95, 54, 75 },
    { 96, 54, 75 },
    { 97, 54, 75 },
    { 98, 54, 75 },
    { 99, 54, 75 },
    { 100, 58, 75 },
    { 101, 58, 75 },
    { 102, 54, 75 },
    { 103, 54, 75 },
    { 104, 54, 35 },
    { 105, 54, 35 },
    { 106, 54, 35 },
    { 107, 54, 35 },
    { 108, 54, 35 },
    { 109, 54, 35 }
};
// GLOBAL: 0x0046e170
uiSampleInfo_t g_46e170[12] =
{
    { 13, 55, 59 },
    { 14, 55, 59 },
    { 15, 55, 59 },
    { 16, 55, 0 },
    { 16, 49, 0 },
    { 17, 55, 59 },
    { 18, 55, 59 },
    { 20, 55, 59 },
    { 19, 55, 59 },
    { 52, 55, 47 },
    { 53, 55, 47 },
    { 21, 55, 127 }
};

// GLOBAL: 0x0047b810
MATRIX g_47b810;
// GLOBAL: 0x0047b830
MATRIX g_47b830;
// GLOBAL: 0x0047b890
SVECTOR g_47b890;
// GLOBAL: 0x004cdcb0
worldObject_t g_4cdcb0[100];
// GLOBAL: 0x004d1e00
collisionLine_t *g_4d1e00[1600];
// GLOBAL: 0x00504f80
object_t g_objectPool[MAX_OBJECTS];
// GLOBAL: 0x0050ca30
collisionMap_t g_50ca30[MAX_COLLISION_MAPS];
// GLOBAL: 0x0053b610
collisionLine_t g_53b610[3000];
// GLOBAL: 0x00542b40
u8 g_542b40[1600];

// GLOBAL: 0x0047b850
MATRIX g_47b850;

// FUNCTION: 0x0041c470
void sub_41c470(void)
{
    SVECTOR rot;
    VECTOR dir;
    SVECTOR forward;
    MATRIX m;

    forward.vx = 0;
    forward.vy = 0x1000;
    forward.vz = 0;
    forward.pad = 0;

    rot.vx = -g_race.unk_3d4;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    RotMatrixZ(g_race.unk_3d0, &m);
    SetTransMatrix(&g_4734f8);
    SetRotMatrix(&m);
    sub_4491c0(&forward, &g_5445a0, &dir);
    sub_41c630(&g_race.unk_2f8, g_46de40);
    g_race.unk_2f8.m[0][0] = dir.vx;
    g_race.unk_2f8.m[0][1] = dir.vy;
    g_race.unk_2f8.m[0][2] = dir.vz;

    rot.vx = -g_race.unk_3dc;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    RotMatrixZ(g_race.unk_3d8, &m);
    SetTransMatrix(&g_4734f8);
    SetRotMatrix(&m);
    sub_4491c0(&forward, &g_5445a0, &dir);
    g_race.unk_2f8.m[1][0] = dir.vx;
    g_race.unk_2f8.m[1][1] = dir.vy;
    g_race.unk_2f8.m[1][2] = dir.vz;

    rot.vx = -g_race.unk_3e4;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    RotMatrixZ(g_race.unk_3e0, &m);
    SetTransMatrix(&g_4734f8);
    SetRotMatrix(&m);
    sub_4491c0(&forward, &g_5445a0, &dir);
    g_race.unk_2f8.m[2][0] = dir.vx;
    g_race.unk_2f8.m[2][1] = dir.vy;
    g_race.unk_2f8.m[2][2] = dir.vz;

    sub_41c630(&g_race.unk_2b8, g_race.unk_3e8[0]);
    sub_41c630(&g_race.unk_2d8, g_46de40);
}

// FUNCTION: 0x0041c630
void sub_41c630(MATRIX *m, s16 *src)
{
    s32 col;
    s32 row;

    for (col = 0; col < 3; col++)
    {
        for (row = 0; row < 3; row++)
        {
            m->m[row][col] = *src++;
        }
    }
    m->t[2] = m->t[1] = m->t[0] = 0;
}

// FUNCTION: 0x0041c670
void sub_41c670(s32 object, s16 value)
{
    g_4cdcb0[object].unk_58 = value;
}

// FUNCTION: 0x0041c690
void sub_41c690(MATRIX *view)
{
    s32 i;

    for (i = g_race.unk_29c; i >= 0; i = g_4cdcb0[i].next)
    {
        if (g_4cdcb0[i].owner != NULL)
        {
            if (g_4cdcb0[i].unk_58 != 0 && (g_4cdcb0[i].owner->unk_b0 != 0 || g_race.unk_118 == 0))
            {
                sub_41c710(&g_4cdcb0[i], view);
            }
        }
        else if (g_4cdcb0[i].unk_58 != 0)
        {
            sub_41c710(&g_4cdcb0[i], view);
        }
    }
    sub_41b8b0();
}

// FUNCTION: 0x0041c710
void sub_41c710(worldObject_t *object, MATRIX *view)
{
    SVECTOR pos;

    MulMatrix0(view, &object->local, &object->world);
    SetTransMatrix(view);
    SetRotMatrix(&g_4734f8);
    if (object->unk_60 != 0)
    {
        sub_4491c0(&object->pos, &g_5445a0, (VECTOR *)object->world.t);
    }
    else
    {
        object->pos.vz += g_race.shake.offset.vz;
        sub_4491c0(&object->pos, &g_5445a0, (VECTOR *)object->world.t);
        object->pos.vz -= g_race.shake.offset.vz;
    }
    SetTransMatrix(&g_4734f8);
    SetRotMatrix(view);
    pos.vx = object->world.t[0];
    pos.vy = object->world.t[1];
    pos.vz = object->world.t[2];
    sub_4491c0(&pos, &g_5445a0, (VECTOR *)object->world.t);
    PushMatrix();
    if (g_4734c8 != 0)
    {
        sub_41bce0(object->model, object->colours, &object->world, 1);
    }
    SetRotMatrix(&object->world);
    SetTransMatrix(&object->world);
    sub_40adb0(g_levelData.models[object->model], object->unk_54, object->colours);
    PopMatrix();
}

// FUNCTION: 0x0041c800
void sub_41c800(void)
{
    s32 i;

    for (i = g_race.unk_29c; i >= 0; i = g_4cdcb0[i].next)
    {
        if (g_4cdcb0[i].colours != NULL)
        {
            free(g_4cdcb0[i].colours);
        }
        g_4cdcb0[i].colours = NULL;
    }
    sub_41b8b0();
}

// FUNCTION: 0x0041c850
void sub_41c850(s32 index, SVECTOR *pos, SVECTOR *rot)
{
    worldObject_t *object = &g_4cdcb0[index];

    object->rot.vx = rot->vx;
    object->rot.vy = rot->vy;
    object->rot.vz = rot->vz;
    RotMatrix(&object->rot, &object->local);
    object->pos.vx = pos->vx;
    object->pos.vy = pos->vy;
    object->pos.vz = pos->vz;
}

// FUNCTION: 0x0041c8b0
void sub_41c8b0(s32 index, SVECTOR *rot)
{
    worldObject_t *object = &g_4cdcb0[index];
    MATRIX m;

    RotMatrix(rot, &m);
    MulMatrix(&object->local, &m);
}

// FUNCTION: 0x0041c8f0
void sub_41c8f0(s32 object, MATRIX *m)
{
    MulMatrix(&g_4cdcb0[object].local, m);
}

// FUNCTION: 0x0041c910
void sub_41c910(s32 object, sheet_t *owner)
{
    g_4cdcb0[object].owner = owner;
}

// FUNCTION: 0x0041c930
void sub_41c930(void)
{
    s32 i;

    for (i = 0; i < MAX_OBJECTS; i++)
    {
        g_objectPool[i].next = &g_objectPool[i + 1];
        g_objectPool[i].unk_14 = -1;
        g_objectPool[i].castsShadow = 0;
        g_objectPool[i].radius = 300;
    }
    g_race.unk_2ac = g_race.objects = g_objectPool[MAX_OBJECTS - 1].next = NULL;
    g_race.freeObjects = g_objectPool;
}

// FUNCTION: 0x0041c980
object_t *sub_41c980(void)
{
    object_t *object = g_race.freeObjects;

    if (object == NULL)
    {
        exit(1);
    }
    g_race.freeObjects = object->next;
    object->next = g_race.objects;
    g_race.objects = object;
    return object;
}

// FUNCTION: 0x0041c9b0
void sub_41c9b0(object_t *object)
{
    object_t *prev;

    prev = g_race.objects;
    if (object == prev)
    {
        g_race.objects = object->next;
    }
    else
    {
        while (prev->next != object)
        {
            prev = prev->next;
        }
        prev->next = object->next;
    }
    if (object->unk_78 != NULL)
    {
        free(object->unk_78);
        object->unk_78 = NULL;
    }
    object->next = g_race.freeObjects;
    g_race.freeObjects = object;
}

// FUNCTION: 0x0041ca10
void sub_41ca10(void)
{
    object_t *object;
    sheet_t *sheet;

    for (object = g_race.objects; object->model != 30; object = object->next)
        ;
    for (sheet = g_race.sheets; sheet->id != 220; sheet = sheet->next)
        ;
    object->sheet = sheet;
}

// FUNCTION: 0x0041ca60
void sub_41ca60(object_t *object)
{
    model_t *model = g_levelData.models[object->model];
    poly_t *poly;
    s32 count;
    s32 i;

    if (model != NULL)
    {
        if (object->unk_78 != NULL)
        {
            free(object->unk_78);
            object->unk_78 = NULL;
        }
        poly = model->polygons;
        count = 0;
        for (i = 0; i < model->polygonCount; i++)
        {
            count += poly->cornerCount;
            if (poly->corners[0].texture & POLY_TEXTURED)
            {
                count += poly->cornerCount;
            }
            poly = (poly_t *)((u8 *)poly + poly->size);
        }
        object->unk_78 = malloc(count * sizeof(u32));
        memset(object->unk_78, 0, count * sizeof(u32));
        if (g_4734c8 != 0)
        {
            sub_41bce0(object->model, object->unk_78, &object->unk_44, 0);
        }
    }
}

// FUNCTION: 0x0041cb00
object_t *sub_41cb00(s32 model, SVECTOR *rot, SVECTOR *pos, sheet_t *sheet)
{
    SVECTOR angle;
    s32 scale;
    s32 depthBias;
    object_t *object;
    VECTOR inverse;

    object = sub_41c980();
    object->rotation.vx = rot->vx;
    object->rotation.vy = rot->vy;
    object->rotation.vz = rot->vz;
    object->position.vx = pos->vx;
    object->position.vy = pos->vy;
    object->position.vz = pos->vz;
    object->model = model;
    if (g_50ca30[model].counts != NULL)
    {
        scale = g_50ca30[model].scale;
    }
    else
    {
        scale = 0x1000;
    }
    scale = scale * 4300 / 4096;
    object->unk_1c = scale;
    angle.vx = 0;
    angle.vy = 0;
    angle.vz = -object->rotation.vz;
    RotMatrix(&angle, &object->unk_24);
    inverse.vz = inverse.vy = inverse.vx = 0x1000000 / scale;
    ScaleMatrix(&object->unk_24, &inverse);
    angle.vx = 0;
    angle.vy = 0;
    angle.vz = object->rotation.vz;
    RotMatrix(&angle, &object->unk_44);
    g_50ca30[model].drawnScale = scale;
    depthBias = sheet->depthBias;
    if (sheet->unk_c0 != 0)
    {
        depthBias -= 30;
    }
    object->depthBias = depthBias;
    object->sheet = sheet;
    object->unk_6c = 1;
    object->unk_78 = NULL;
    if (g_4734c8 != 0)
    {
        sub_41ca60(object);
    }
    return object;
}

// FUNCTION: 0x0041cc40
void sub_41cc40(object_t *object, SVECTOR *pos, SVECTOR *rot)
{
    SVECTOR angle;

    object->position.vx = pos->vx;
    object->position.vy = pos->vy;
    object->position.vz = pos->vz;
    object->rotation.vx = rot->vx;
    object->rotation.vy = rot->vy;
    object->rotation.vz = rot->vz;
    angle.vx = 0;
    angle.vy = 0;
    angle.vz = object->rotation.vz;
    RotMatrix(&angle, &object->unk_44);
    if (g_4734c8 != 0)
    {
        sub_41bce0(object->model, object->unk_78, &object->unk_44, 0);
    }
}

// FUNCTION: 0x0041ccc0
void sub_41ccc0(void)
{
    if (g_race.unk_15c != 0)
    {
        g_race.shake.pos.vz = Sin(g_race.shake.time << 5) - 32000;
    }
    else
    {
        g_race.shake.pos.vz += g_race.shake.speed;
        if (g_race.shake.pos.vz > 0)
        {
            g_race.shake.pos.vz = -g_race.shake.pos.vz;
            g_race.shake.speed = -(g_race.shake.speed / 2);
            if (g_race.shake.speed > -256)
            {
                g_race.shake.active = 0;
                g_race.shake.offset.vx = 0;
                g_race.shake.offset.vy = 0;
                g_race.shake.offset.vz = 0;
                return;
            }
        }
    }
    g_race.shake.offset.vx = g_race.shake.dirX * g_race.shake.pos.vz / 0x100000;
    g_race.shake.offset.vy = g_race.shake.dirY * g_race.shake.pos.vz / 0x100000;
    g_race.shake.offset.vz = g_race.shake.pos.vz / 256;
    g_race.shake.speed += 220;
    g_race.shake.time++;
}

// FUNCTION: 0x0041cdc0
void sub_41cdc0(s32 strength)
{
    g_race.shake.active = 1;
    g_race.shake.pos.vz = 0;
    g_race.shake.pos.vx = 0;
    g_race.shake.pos.vy = 0;
    g_race.shake.offset.vx = 0;
    g_race.shake.offset.vy = 0;
    g_race.shake.offset.vz = 0;
    g_race.shake.speed = -strength;
    g_race.shake.time = 0;
}

// FUNCTION: 0x0041ce00
void sub_41ce00(void)
{
    s32 y;
    s32 x;
    s32 slope;

    slope = Tan(0x400 - g_race.unk_3d4);
    x = Sin(g_race.unk_3d0) * slope;
    y = Cos(g_race.unk_3d0);
    g_race.shake.dirX = -(x / 4096);
    g_race.shake.dirY = slope * y / 4096;
    g_race.shake.active = 0;
}

// FUNCTION: 0x0041ce70
void sub_41ce70(MATRIX *view)
{
    object_t *object;
    s32 depth;

    g_47b890.vx = view->t[0];
    g_47b890.vy = view->t[1];
    g_47b890.vz = view->t[2];
    SetTransMatrix(&g_4734f8);
    SetRotMatrix(view);
    sub_4491c0(&g_47b890, &g_5445a0, (VECTOR *)g_47b850.t);
    SetTransMatrix(&g_47b850);
    for (object = g_race.objects; object != NULL; object = object->next)
    {
        if (object->unk_6c != 0)
        {
            depth = sub_449410(&object->position, &g_5445a0, object->radius);
            if (depth >= 0x40 && depth <= g_race.unk_218 / 4)
            {
                PushMatrix();
                sub_41cf20(object, view);
                PopMatrix();
            }
        }
    }
}

// FUNCTION: 0x0041cf20
void sub_41cf20(object_t *object, MATRIX *view)
{
    SVECTOR pos;

    if (g_levelData.models[object->model] != NULL)
    {
        RotMatrix(&object->rotation, &g_47b830);
        MulMatrix0(view, &g_47b830, &g_47b810);
        SetTransMatrix(view);
        SetRotMatrix(&g_4734f8);
        object->position.vz += g_race.shake.offset.vz;
        sub_4491c0(&object->position, &g_5445a0, (VECTOR *)g_47b810.t);
        object->position.vz -= g_race.shake.offset.vz;
        SetTransMatrix(&g_4734f8);
        SetRotMatrix(view);
        pos.vx = g_47b810.t[0];
        pos.vy = g_47b810.t[1];
        pos.vz = g_47b810.t[2];
        sub_4491c0(&pos, &g_5445a0, (VECTOR *)g_47b810.t);
        PushMatrix();
        SetRotMatrix(&g_47b810);
        SetTransMatrix(&g_47b810);
        sub_40adb0(g_levelData.models[object->model], object->depthBias, object->unk_78);
        PopMatrix();
    }
}

// FUNCTION: 0x0041d010
void sub_41d010(void)
{
    object_t *object;

    for (object = g_race.objects; object != NULL; object = object->next)
    {
        if (object->unk_78 != NULL)
        {
            free(object->unk_78);
        }
        object->unk_78 = NULL;
    }
}

// FUNCTION: 0x0041d040
void sub_41d040(void)
{
}

// FUNCTION: 0x0041d050
s32 sub_41d050(s32 dx, s32 dy, s32 dz)
{
    return dx * dx + dy * dy + dz * dz;
}

// FUNCTION: 0x0041d070
void sub_41d070(s16 sample, s32 handle, s16 pitch, s16 volume, VECTOR *pos)
{
    s32 level;
    s32 distance;
    s16 base;
    s32 tone;

    tone = pitch + g_46ded8[sample].pitch;
    if (sample != -1)
    {
        if (volume > 127)
        {
            volume = 127;
        }
        base = g_46ded8[sample].volume * volume / 128;
        if (pos == NULL)
        {
            level = base;
        }
        else
        {
            distance = sub_41d050((pos->vx + g_race.camera.view.vx) >> 6, (pos->vy + g_race.camera.view.vy) >> 6,
                                  (pos->vz + g_race.camera.view.vz) >> 6);
            level = base * 350 / (distance + 1);
            if (level > base)
            {
                level = base;
            }
        }
        if (level > 1)
        {
            sub_444320(sample, handle, tone, level, 0);
        }
    }
}

// FUNCTION: 0x0041d140
s16 sub_41d140(s16 looped, s16 sample, s32 handle, s16 pitch, s16 volume, VECTOR *pos)
{
    s32 distance;
    s32 level;

    if (volume > 127)
    {
        volume = 127;
    }
    if (sample != -1)
    {
        if (pos == NULL)
        {
            level = volume;
        }
        else
        {
            distance = sub_41d050((pos->vx + g_race.camera.view.vx) >> 6, (pos->vy + g_race.camera.view.vy) >> 6,
                                  (pos->vz + g_race.camera.view.vz) >> 6);
            level = volume * 350 / (distance + 1);
            if (level > volume)
            {
                level = volume;
            }
        }
        sub_444320(sample, handle, looped ? pitch + 42 : g_46ded8[sample].pitch + pitch, level,
                   (looped ? 2 : 0) | 1);
        if (looped)
        {
            return (handle + 100) * 5 + sample;
        }
        return sample;
    }
    /* BUG: no value is returned for sample -1. */
}

// FUNCTION: 0x0041d230
void sub_41d230(s16 sample, s32 handle, s16 pitch)
{
    if (sample != -1)
    {
        sub_4444f0(sample, handle, pitch);
    }
}

// FUNCTION: 0x0041d250
void sub_41d250(s16 sample, s32 handle, VECTOR *pos, s16 volume)
{
    s32 distance;
    s32 level;

    if (sample != -1)
    {
        if (pos == NULL)
        {
            level = volume;
        }
        else
        {
            distance = sub_41d050((pos->vx + g_race.camera.view.vx) >> 6, (pos->vy + g_race.camera.view.vy) >> 6,
                                  (pos->vz + g_race.camera.view.vz) >> 6);
            level = volume * 350 / (distance + 1);
            if (level > volume)
            {
                level = volume;
            }
        }
        sub_444490(sample, handle, level);
    }
}

// FUNCTION: 0x0041d2d0
void sub_41d2d0(VECTOR *pos, s16 volume, s16 minimum)
{
    s32 distance;
    s32 level;

    if (pos == NULL)
    {
        distance = 0;
    }
    else
    {
        distance = sub_41d050((pos->vx + g_race.camera.view.vx) >> 6, (pos->vy + g_race.camera.view.vy) >> 6,
                              (pos->vz + g_race.camera.view.vz) >> 6);
    }
    level = volume * 1750 / (distance + 1);
    if (level > volume)
    {
        level = volume;
    }
    if (level < minimum)
    {
        level = minimum;
    }
    sub_45f300(level);
}

// FUNCTION: 0x0041d350
void sub_41d350(s16 sample, s32 handle)
{
    sub_444450(sample, handle);
}

// FUNCTION: 0x0041d360
void sub_41d360(s32 left, s32 right)
{
}

// FUNCTION: 0x0041d370
void sub_41d370(s32 arg1)
{
}

// FUNCTION: 0x0041d380
void sub_41d380(s32 arg1)
{
}

// FUNCTION: 0x0041d390
void sub_41d390(void)
{
}

// FUNCTION: 0x0041d3a0
void sub_41d3a0(s32 channel, s16 volume)
{
}

// FUNCTION: 0x0041d3b0
void sub_41d3b0(s16 sample, s32 handle)
{
    sub_444320(g_46e170[sample].id, handle, g_46e170[sample].pitch,
               g_46e170[sample].volume - 10, 0);
}

// FUNCTION: 0x0041d3f0
void sub_41d3f0(void)
{
    s32 i;

    for (i = 0; i < MAX_COLLISION_MAPS; i++)
    {
        g_50ca30[i].counts = NULL;
    }
    g_race.collision.cells = g_race.collision.lines = g_race.collision.maps = 0;
    while (g_levelData.collision[g_race.collision.maps] != NULL)
    {
        sub_41d4b0(g_levelData.collision[g_race.collision.maps], &g_50ca30[g_race.collision.maps]);
        g_race.collision.maps++;
    }
    if (g_levelData.number == 15)
    {
        g_50ca30[10].counts = NULL;
    }
    if (g_levelData.number == 11)
    {
        g_50ca30[10].counts = NULL;
    }
}

// FUNCTION: 0x0041d480
s32 sub_41d480(u8 *data, u16 size)
{
    s32 value = 0;
    s32 i;

    for (i = 0; i < size; i++)
    {
        value += *data++ << ((size - i - 1) * 8);
    }
    return value;
}

// FUNCTION: 0x0041d4b0
void sub_41d4b0(u8 *data, collisionMap_t *map)
{
    s32 width;
    s32 height;
    s32 cells;
    s32 x;
    s32 y;
    s32 n;
    collisionLine_t *line;

    width = sub_41d480(data++, 1);
    height = sub_41d480(data++, 1);
    map->width = width;
    map->height = height;
    map->counts = &g_542b40[g_race.collision.cells];
    map->cells = &g_4d1e00[g_race.collision.cells];
    cells = width * height;
    g_race.collision.cells += cells;
    if (g_race.collision.cells > MAX_COLLISION_CELLS)
    {
        exit(1);
    }
    map->centreX = sub_41d480(data, 2);
    map->centreY = sub_41d480(data + 2, 2);
    map->scale = sub_41d480(data + 4, 2) << 2;
    data += 6 + cells * 2;
    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            map->counts[y * width + x] = sub_41d480(data++, 1);
            n = map->counts[y * width + x];
            map->cells[y * width + x] = &g_53b610[g_race.collision.lines];
            for (; n > 0; n--)
            {
                if (g_race.collision.lines >= MAX_COLLISION_LINES)
                {
                    exit(1);
                }
                line = &g_53b610[g_race.collision.lines];
                line->bounds = *(bounds_t *)data;
                line->kind = data[4];
                data += 5;
                line->slope = sub_41d480(data, 2);
                line->angle = sub_41d480(data + 2, 2);
                data += 4;
                g_race.collision.lines++;
            }
        }
    }
}
