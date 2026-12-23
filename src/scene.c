/* scene.c -- the shadows of the objects on a track */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "scene.h"
#include "comm.h"
#include "hud.h"
#include "loader.h"
#include "netlobby.h"
#include "object.h"
#include "option.h"

// GLOBAL: 0x0046c2e8
s32 g_46c2e8[4] = { 0x60000000, 0x60000000, 0x60000000, 0x60000000 };
// GLOBAL: 0x0046c5b0
u8 g_46c5b0[TRACK_COUNT] =
{
     1, 11, 21, 31, 51, 61, 71,  2, 12, 22, 32, 52, 62, 72,  3, 13,
    23, 33, 53, 63, 73,  4, 14, 24, 34, 54, 64, 74,  5, 15, 25, 35,
    55, 65, 75,  6, 16, 36, 56, 76,  7, 17, 37
};
// GLOBAL: 0x004734d0
s32 g_4734d0 = 0;
// GLOBAL: 0x004734f0
s32 g_4734f0 = 1;
// GLOBAL: 0x0047b5f0
SVECTOR g_47b5f0 = { 0, 0, 0, 0 };
// GLOBAL: 0x0047b5f8
MATRIX g_47b5f8 = { { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } }, { 0, 0, 0 } };

// GLOBAL: 0x0058f868
s32 g_58f868;

/* The radius of the vertices that sub_404bb0 has seen. A flat model's origin is not always in its
   middle, so its radius is made larger. The name is a guess: this is code inlined twice. */
static __inline s32 ModelRadius(void)
{
    if (g_race.unk_410)
    {
        return g_race.unk_414 * ONE / g_race.unk_410 < 2900 ? g_race.unk_410 * 4700 / ONE
                                                             : g_race.unk_410;
    }
    return g_race.unk_410;
}

/* Measure the models of the objects and place the shadows of those that cast one. The shadow
   models are used from the last to the first, in the order of the list of objects. */
// FUNCTION: 0x00404880
void sub_404880(void)
{
    SVECTOR light = {0, ONE, 0, 0}, rotation;
    s32 slopeX;
    s32 slopeY;
    s32 turned[3];
    MATRIX heightMatrix;
    MATRIX directionMatrix;
    MATRIX matrix;
    char text[100];
    object_t *object;
    s32 height;
    s32 shadow;
    s32 i;

    shadow = g_levelData.shadowCount - 1;
    rotation.vx = 0x800 - g_race.unk_3d4;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &heightMatrix);
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = g_race.unk_3d0;
    RotMatrix(&rotation, &directionMatrix);
    MulMatrix0(&directionMatrix, &heightMatrix, &matrix);
    ApplyMatrix(&light, &matrix, (VECTOR *)turned);
    light.vx = turned[0];
    light.vy = turned[1];
    light.vz = turned[2];
    slopeX = (light.vx << 16) / light.vz;
    slopeY = (light.vy << 16) / light.vz;
    for (object = g_race.objects; object; object = object->next)
    {
        if (g_levelData.models[object->model])
        {
            g_race.unk_410 = 0;
            g_race.unk_414 = 0;
            for (i = 0; i < g_levelData.models[object->model]->vertexCount; i++)
            {
                sub_404bb0(&g_levelData.models[object->model]->vertices[i]);
            }
            object->radius = ModelRadius();
            if (object->castsShadow)
            {
                if (shadow < 0)
                {
                    break;
                }
                if (g_levelData.shadows[shadow].model)
                {
                    sprintf(text, "%d   %d,%d,%d\n", object->model, object->position.vx,
                            object->position.vy, object->position.vz);
                    height = object->position.vz - object->sheet->position.vz;
                    memcpy(&g_levelData.shadows[shadow].position, &object->position, sizeof(SVECTOR));
                    if (height != 0)
                    {
                        g_levelData.shadows[shadow].position.vz = object->sheet->position.vz;
                        g_levelData.shadows[shadow].position.vx -= (height * slopeX) >> 16;
                        g_levelData.shadows[shadow].position.vy -= (height * slopeY) >> 16;
                    }
                    if (g_levelData.number == 35 && shadow == 21)
                    {
                        g_levelData.shadows[shadow].depthBias = object->depthBias + 60;
                    }
                    else
                    {
                        g_levelData.shadows[shadow].depthBias = object->depthBias + 50;
                    }
                    if (g_levelData.number == 62 && g_levelData.shadows[shadow].position.vz == 1500)
                    {
                        object->depthBias = 50;
                        g_levelData.shadows[shadow].depthBias = 50;
                    }
                    g_race.unk_410 = 0;
                    g_race.unk_414 = 0;
                    for (i = 0; i < g_levelData.shadows[shadow].model->vertexCount; i++)
                    {
                        sub_404bb0(&g_levelData.shadows[shadow].model->vertices[i]);
                    }
                    g_levelData.shadows[shadow].radius = ModelRadius();
                    if (g_levelData.number == 3 && object->model == 21)
                    {
                        g_levelData.shadows[shadow].depthBias = 50;
                    }
                    shadow--;
                }
            }
        }
    }
}

/* Take a vertex into account in g_race.unk_410 and g_race.unk_414. */
// FUNCTION: 0x00404bb0
void sub_404bb0(SVECTOR *v)
{
    s32 distance;

    distance = sub_40dfe0(v->vx, v->vy, v->vz);
    if (distance > g_race.unk_410)
    {
        g_race.unk_410 = distance;
        g_race.unk_414 = abs(v->vz);
    }
}

/* Draw the shadows that are in view. m is the camera: its rotation and minus its position. */
/* NOT MATCHING: the original tests the model with a load where ours compares it in memory, and
   sets the loop pointer one call later. Everything else is the same. */
// STUB: 0x00404bf0
void sub_404bf0(MATRIX *m)
{
    shadow_t *shadow;
    s32 depth;
    s32 i;

    if (g_4734d0)
    {
        g_47b5f0.vx = m->t[0];
        g_47b5f0.vy = m->t[1];
        g_47b5f0.vz = m->t[2];
        SetTransMatrix(&g_4734f8);
        SetRotMatrix(m);
        sub_4491c0(&g_47b5f0, &g_5445a0, (VECTOR *)g_47b5f8.t);
        for (i = 0; i < MAX_SHADOWS; i++)
        {
            SetTransMatrix(&g_47b5f8);
            if (g_levelData.shadows[i].model)
            {
                shadow = &g_levelData.shadows[i];
                depth = sub_449410(&shadow->position, &g_5445a0, shadow->radius);
                if (depth >= 64 && depth <= g_race.unk_218 / 4)
                {
                    PushMatrix();
                    sub_404cb0(shadow, m);
                    PopMatrix();
                }
            }
        }
    }
}

/* Draw a shadow. */
// FUNCTION: 0x00404cb0
void sub_404cb0(shadow_t *shadow, MATRIX *m)
{
    SVECTOR position;
    MATRIX matrix;

    position.vx = shadow->position.vx + m->t[0];
    position.vy = shadow->position.vy + m->t[1];
    position.vz = shadow->position.vz + m->t[2];
    SetRotMatrix(m);
    SetTransMatrix(&g_4734f8);
    sub_4491c0(&position, &g_5445a0, (VECTOR *)matrix.t);
    SetTransMatrix(&matrix);
    sub_40ae80(shadow->model, shadow->depthBias, g_46c2e8);
}

/* Find a track in g_46c5b0. Returns 0 if it is not there. */
// FUNCTION: 0x00404d20
s32 sub_404d20(s32 track)
{
    s32 i;

    for (i = 0; i < TRACK_COUNT; i++)
    {
        if (g_46c5b0[i] == track)
        {
            return i;
        }
    }
    return 0;
}

/* Leave a network game. */
// FUNCTION: 0x00404d40
void sub_404d40(s32 toMenu)
{
    s32 i;

    if (g_game->mode == 4)
    {
        sub_422e50();
        if (toMenu)
        {
            g_race.unk_10c = 1;
            g_race.unk_dc = 1;
            for (i = 0; i < g_game->unk_9c; i++)
            {
                sub_409340(&g_game->characters[i]);
            }
            g_game->unk_9c = 0;
            g_4734f0 = 1;
        }
        else if (g_4734f0 == 4)
        {
            g_race.unk_10c = 1;
            g_race.unk_110 = 1;
            g_471de0 = 0;
        }
        else
        {
            memcpy(g_levelData.palette, g_levelData.epal[9], 0x3d4);
            g_58f868 = 1;
            g_471ddc = 5;
            sub_404e50(1);
            g_race.unk_dc = 0;
        }
    }
    else
    {
        g_race.unk_10c = 1;
        g_race.unk_110 = 1;
        g_471de0 = 0;
        g_race.unk_dc = 1;
    }
}
