/* Textured quads taken from a pool of 300. */
#include <stdlib.h>
#include "netmenus.h"

typedef struct QuadPoint {
    u16 index;
    s16 field_2;
    int u;
    int v;
} QuadPoint; /* 0xC */

typedef struct Quad {
    s16 field_0;
    s16 field_2;
    s16 field_4;
    s16 field_6;
    int u0;
    int v0;
    u16 index1;
    s16 field_12;
    int u1;
    int v1;
    u16 index2;
    s16 field_1E;
    int u2;
    int v2;
    u16 index3;
    s16 field_2A;
    int u3;
    int v3;
    u16 index4;
    s16 field_36;
    int u4;
    int v4;
    u8 field_40[0x18];
    s16 posX;                 /* 0x58 */
    s16 posY;
    s16 posZ;
    s16 field_5E;
    s16 rotX;                 /* 0x60 */
    s16 rotY;
    s16 rotZ;
    s16 field_66;
    s16 width;                /* 0x68 */
    s16 height;
    s16 field_6C;
    s16 field_6E;
    s16 corner[4][4];         /* 0x70 */
    struct Quad *next;        /* 0x90 */
    s16 field_94;
    s16 field_96;
    u8 field_98[0x24];
} Quad; /* 0xBC */

typedef struct Image {
    int texture;
    u8 x;
    u8 y;
    u8 width;
    u8 height;
} Image; /* 0x8 */

extern Quad g_4F7310[300];
extern Quad *g_50DB6C;        /* free quads */
extern Quad *g_50DB70;        /* quads in use */
extern int g_50DB74;          /* number free */
extern Image *g_5934E4;

void sub_408E40(Quad *quad, int arg);

/* NONMATCHING: the zero for the last two stores is in ecx, not eax (6 lines) */
void sub_4085F0(void)
{
    int i;

    for (i = 0; i < 299; i++)
        g_4F7310[i].next = &g_4F7310[i + 1];
    g_4F7310[299].next = 0;
    g_50DB6C = g_4F7310;
    g_50DB70 = 0;
    g_50DB74 = 300;
}

Quad *sub_408630(s16 image, int *pos, s16 *rot, s16 width, s16 height, int arg, s16 a, s16 b, int unused)
{
    Image *img = &g_5934E4[abs(image)];
    Quad *q = g_50DB6C;

    if (q) {
        g_50DB6C = q->next;
        q->next = g_50DB70;
        g_50DB70 = q;
        g_50DB74--;
        if (image < 0) {
            q->u0 = img->x << 16;
            q->v0 = (img->height + img->y - 1) << 16;
            q->u1 = (img->width + img->x - 1) << 16;
            q->v1 = (img->height + img->y - 1) << 16;
            q->u2 = (img->width + img->x - 1) << 16;
            q->v2 = img->y << 16;
            q->u3 = img->x << 16;
            q->v3 = img->y << 16;
            q->u4 = img->x << 16;
            q->v4 = (img->height + img->y - 1) << 16;
        } else {
            q->u0 = img->x << 16;
            q->v0 = img->y << 16;
            q->u1 = (img->width + img->x - 1) << 16;
            q->v1 = img->y << 16;
            q->u2 = (img->width + img->x - 1) << 16;
            q->v2 = (img->height + img->y - 1) << 16;
            q->u3 = img->x << 16;
            q->v3 = (img->height + img->y - 1) << 16;
            q->u4 = img->x << 16;
            q->v4 = img->y << 16;
        }
        q->field_2 = 4;
        q->field_6 = img->texture;
        q->field_4 = 0;
        q->index1 = 1;
        q->index2 = 2;
        q->index3 = 3;
        q->index4 = 0;
        q->width = width;
        q->height = height;
        width /= 2;
        height /= 2;
        q->corner[0][0] = -width;
        q->corner[0][1] = -height;
        q->corner[0][2] = 0;
        q->corner[1][0] = width;
        q->corner[1][1] = -height;
        q->corner[1][2] = 0;
        q->corner[2][0] = width;
        q->corner[2][1] = height;
        q->corner[2][2] = 0;
        q->corner[3][0] = -width;
        q->corner[3][1] = height;
        q->corner[3][2] = 0;
        q->posX = pos[0];
        q->posY = pos[1];
        q->posZ = pos[2];
        q->rotX = rot[0];
        q->rotY = rot[1];
        q->rotZ = rot[2];
        q->field_6C = a;
        q->field_6E = b;
        q->field_94 = 0;
        q->field_96 = 0;
        sub_408E40(q, arg);
    }
    return q;
}
