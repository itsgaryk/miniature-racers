/* squarefx.c -- textured squares that fade out */

#include <stdlib.h>
#include <string.h>

#include "draw2d.h"
#include "directx.h"
#include "race.h"
#include "scene.h"
#include "squarefx.h"

// GLOBAL: 0x00470af8
SVECTOR g_470af8 = { 0, 0, 0, 0 };

// GLOBAL: 0x004d3720
placedQuad_t g_4d3720[MAX_SQUARES];
// GLOBAL: 0x00516870
placedQuad_t *g_516870;
// GLOBAL: 0x00516874
placedQuad_t *g_516874;
// GLOBAL: 0x0058f86c
s32 g_58f86c;
// GLOBAL: 0x0058f870
shadow_t g_58f870;

// FUNCTION: 0x0043f780
void sub_43f780(void)
{
    placedQuad_t *squares = g_4d3720;
    s32 i;

    for (i = 0; i < MAX_SQUARES; i++)
    {
        squares[i].next = &squares[i + 1];
        squares[i].unk_1 = 0x3e;
        squares[i].unk_0 = 1;
    }
    g_4d3720[MAX_SQUARES - 1].next = 0;
    g_516870 = 0;
    g_516874 = g_4d3720;
    g_58f86c = 0;
    memset(&g_58f870, 0, sizeof(g_58f870));
    g_58f870.depthBias = 50;
    g_58f870.radius = 200;
    g_58f870.model = 0;
}

// FUNCTION: 0x0043f800
placedQuad_t *sub_43f800(void)
{
    placedQuad_t *square = g_516874;

    if (!square)
        exit(1);
    g_516874 = square->next;
    square->next = g_516870;
    g_516870 = square;
    return square;
}

// FUNCTION: 0x0043f830
void sub_43f830(SVECTOR *pos, sheet_t *sheet, u16 unused)
{
    placedQuad_t *square = sub_43f800();

    square->position.vx = pos->vx;
    square->position.vy = pos->vy;
    square->position.vz = pos->vz;
    square->texture = g_levelData.marks->unk_28 + g_58f86c + 3;
    square->unk_0 = 1;
    square->sheet = sheet;
    square->depthBias = -30;
    g_58f86c += 2;
    if (g_58f86c == 8)
        g_58f86c = 0;
}

// FUNCTION: 0x0043f8a0
void sub_43f8a0(void)
{
    placedQuad_t *square;

    for (square = g_516870; square; square = square->next)
        sub_43f8c0(square);
}

// FUNCTION: 0x0043f8c0
void sub_43f8c0(placedQuad_t *square)
{
    SVECTOR unused = {0, 0, 0}; /* the original keeps its 8 bytes of stack */
    image_t *image = &g_levelData.images[square->texture];

    square->poly.corners[0].u = image->u << 16;
    square->poly.corners[0].v = image->v << 16;
    square->poly.corners[1].u = (image->size.w + image->u - 1) << 16;
    square->poly.corners[1].v = image->v << 16;
    square->poly.corners[2].u = (image->size.w + image->u - 1) << 16;
    square->poly.corners[2].v = (image->size.h + image->v - 1) << 16;
    square->poly.corners[3].u = image->u << 16;
    square->poly.corners[3].v = (image->size.h + image->v - 1) << 16;
    square->poly.corners[4].u = image->u << 16;
    square->poly.corners[4].v = image->v << 16;
    if (g_4734c8)
    {
        square->poly.corners[0].u += 0x8000;
        square->poly.corners[0].v += 0x8000;
        square->poly.corners[4].u += 0x8000;
        square->poly.corners[4].v += 0x8000;
        square->poly.corners[1].u -= 0x8000;
        square->poly.corners[1].v += 0x8000;
        square->poly.corners[2].u -= 0x8000;
        square->poly.corners[2].v -= 0x8000;
        square->poly.corners[3].u += 0x8000;
        square->poly.corners[3].v -= 0x8000;
    }
    square->poly.cornerCount = 4;
    square->poly.corners[0].texture = image->flags.all;
    square->poly.corners[0].vertex = 0;
    square->poly.corners[1].vertex = 1;
    square->poly.corners[2].vertex = 2;
    square->poly.corners[3].vertex = 3;
    square->poly.corners[4].vertex = 0;
    square->vertices[0].vx = -75;
    square->vertices[0].vy = -75;
    square->vertices[0].vz = 0;
    square->vertices[1].vx = 75;
    square->vertices[1].vy = -75;
    square->vertices[1].vz = 0;
    square->vertices[2].vx = 75;
    square->vertices[2].vy = 75;
    square->vertices[2].vz = 0;
    square->vertices[3].vx = -75;
    square->vertices[3].vy = 75;
    square->vertices[3].vz = 0;
}

// FUNCTION: 0x0043fa70
void sub_43fa70(MATRIX *matrix)
{
    placedQuad_t *square = g_516870;
    shadow_t *shadow = &g_58f870;
    SVECTOR pos;
    MATRIX local;
    s32 depth;

    g_58f870.model = (model_t *)g_levelData.pshd;
    for (; square; square = square->next)
    {
        pos.vx = matrix->t[0] + square->position.vx;
        pos.vy = square->position.vy + matrix->t[1];
        pos.vz = square->position.vz + matrix->t[2];
        SetTransMatrix(&g_4734f8);
        SetRotMatrix(matrix);
        sub_4491c0(&pos, &g_5445a0, (VECTOR *)local.t);
        SetTransMatrix(&local);
        SetRotMatrix(&g_4734f8);
        depth = sub_449410(&g_470af8, &g_5445a0, 150);
        if (depth >= 32 && depth <= g_race.unk_218 / 4)
        {
            sub_40b0a0(square);
            if (g_4734d0)
            {
                *(DVECTOR *)&shadow->position = *(DVECTOR *)&square->position;
                shadow->position.vz = 0;
                sub_404cb0(shadow, matrix);
            }
        }
    }
}
