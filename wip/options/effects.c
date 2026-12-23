/* A pool of textured squares that follow an object. */
#include <stdlib.h>
#include <string.h>
#include "options.h"

#define EFFECT_COUNT 50

typedef struct Vec2s {
    s16 x;
    s16 y;
} Vec2s;

typedef struct TextureRect {
    int page;
    u8 u;
    u8 v;
    u8 width;
    u8 height;
} TextureRect; /* 0x8 */

typedef struct EffectPoint {
    s16 index;
    s16 page;
    int u;
    int v;
} EffectPoint; /* 0xC */

typedef struct Effect {
    u8 field_0;
    u8 field_1;
    u16 texture;
    Vec2s pos;
    s16 z;
    struct Effect *next;
    int field_10;
    s16 field_14;
    s16 corner[4][4];
    s16 field_36[2];
    s16 count;
    EffectPoint point[5];
    u8 field_78[0x18];
} Effect; /* 0x90 */

typedef struct EffectState {
    Vec2s pos;
    s16 z;
    int field_8;
    int field_C;
    int field_10;
} EffectState; /* 0x14 */

extern Effect g_4D3720[EFFECT_COUNT];
extern Effect *g_516870;   /* in use */
extern Effect *g_516874;   /* free */
extern int g_58F86C;
extern EffectState g_58F870;
extern TextureRect *g_5934E4;
extern int g_4734C8;
extern int g_4734D0;
extern int g_50D3DC;
extern int g_594D48;
extern Matrix g_4734F8;
extern u8 g_470AF8[];
extern u8 g_5445A0[];

void sub_404CB0(EffectState *state, Matrix *matrix);
void sub_40B0A0(Effect *effect);
void sub_448FA0(Matrix *matrix);
void sub_448FE0(Matrix *matrix);
void sub_4491C0(Vec3s *in, u8 *flags, int *out);
int sub_449410(u8 *in, u8 *flags, int scale);

void sub_43F8C0(Effect *effect);

/* NONMATCHING: the two registers holding zero and &g_58F870 are swapped */
void sub_43F780(void)
{
    int i;

    for (i = 0; i < EFFECT_COUNT; i++) {
        g_4D3720[i].next = &g_4D3720[i + 1];
        g_4D3720[i].field_1 = 0x3E;
        g_4D3720[i].field_0 = 1;
    }
    g_4D3720[EFFECT_COUNT - 1].next = 0;
    g_516870 = 0;
    g_516874 = g_4D3720;
    g_58F86C = 0;
    memset(&g_58F870, 0, sizeof(g_58F870));
    g_58F870.field_10 = 50;
    g_58F870.field_C = 200;
    g_58F870.field_8 = 0;
}

Effect *sub_43F800(void)
{
    Effect *effect = g_516874;

    if (!effect)
        exit(1);
    g_516874 = effect->next;
    effect->next = g_516870;
    g_516870 = effect;
    return effect;
}

void sub_43F830(Vec3s *pos, int field_10, int unused)
{
    Effect *effect = sub_43F800();

    effect->pos.x = pos->x;
    effect->pos.y = pos->y;
    effect->z = pos->z;
    effect->texture = g_5940F8->field_28 + g_58F86C + 3;
    effect->field_0 = 1;
    effect->field_10 = field_10;
    effect->field_14 = -30;
    g_58F86C += 2;
    if (g_58F86C == 8)
        g_58F86C = 0;
}

void sub_43F8A0(void)
{
    Effect *effect;

    for (effect = g_516870; effect; effect = effect->next)
        sub_43F8C0(effect);
}

/* NONMATCHING: frame is 8 bytes larger in the original and the adds are scheduled differently */
void sub_43F8C0(Effect *effect)
{
    TextureRect *rect = &g_5934E4[effect->texture];

    effect->point[0].u = rect->u << 16;
    effect->point[0].v = rect->v << 16;
    effect->point[1].u = (rect->width + rect->u - 1) << 16;
    effect->point[1].v = rect->v << 16;
    effect->point[2].u = (rect->width + rect->u - 1) << 16;
    effect->point[2].v = (rect->height + rect->v - 1) << 16;
    effect->point[3].u = rect->u << 16;
    effect->point[3].v = (rect->height + rect->v - 1) << 16;
    effect->point[4].u = rect->u << 16;
    effect->point[4].v = rect->v << 16;
    if (g_4734C8) {
        effect->point[0].u += 0x8000;
        effect->point[0].v += 0x8000;
        effect->point[1].u -= 0x8000;
        effect->point[1].v += 0x8000;
        effect->point[2].u -= 0x8000;
        effect->point[2].v -= 0x8000;
        effect->point[3].u += 0x8000;
        effect->point[3].v -= 0x8000;
        effect->point[4].u += 0x8000;
        effect->point[4].v += 0x8000;
    }
    effect->count = 4;
    effect->point[0].page = rect->page;
    effect->point[0].index = 0;
    effect->point[1].index = 1;
    effect->point[2].index = 2;
    effect->point[3].index = 3;
    effect->point[4].index = 0;
    effect->corner[0][0] = -75;
    effect->corner[0][1] = -75;
    effect->corner[0][2] = 0;
    effect->corner[1][0] = 75;
    effect->corner[1][1] = -75;
    effect->corner[1][2] = 0;
    effect->corner[2][0] = 75;
    effect->corner[2][1] = 75;
    effect->corner[2][2] = 0;
    effect->corner[3][0] = -75;
    effect->corner[3][1] = 75;
    effect->corner[3][2] = 0;
}

/* NONMATCHING: esi and edi are swapped between matrix and effect */
void sub_43FA70(Matrix *matrix)
{
    Effect *effect;
    Vec3s pos;
    Matrix local;
    int depth;

    g_58F870.field_8 = g_594D48;
    for (effect = g_516870; effect; effect = effect->next) {
        pos.x = matrix->t[0] + effect->pos.x;
        pos.y = effect->pos.y + matrix->t[1];
        pos.z = effect->z + matrix->t[2];
        sub_448FE0(&g_4734F8);
        sub_448FA0(matrix);
        sub_4491C0(&pos, g_5445A0, local.t);
        sub_448FE0(&local);
        sub_448FA0(&g_4734F8);
        depth = sub_449410(g_470AF8, g_5445A0, 150);
        if (depth >= 32 && depth <= g_50D3DC / 4) {
            sub_40B0A0(effect);
            if (g_4734D0) {
                g_58F870.pos = effect->pos;
                g_58F870.z = 0;
                sub_404CB0(&g_58F870, matrix);
            }
        }
    }
}
