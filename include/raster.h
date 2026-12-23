/* raster.h -- the software renderer: polygons become edges, edges become spans, spans are drawn */

#ifndef RASTER_H
#define RASTER_H

#include "draw2d.h"
#include "geometry.h"
#include "sheet.h"
#include "sprite.h"

#define MAX_LINES               500
#define MAX_FACES               10000
#define MAX_EDGES               10000
#define MAX_SPANS               30000   /* opaque ones, followed by the visible masked ones */
#define MAX_MASKED_SPANS        15000
#define MAX_MODEL_VERTICES      512
#define MAX_CLIP_VERTICES       8

/* Flags in corners[0].texture. The low byte is a texture page or a colour. */
#define POLY_TEXTURED           0x8000
#define POLY_MASKED             0x4000  /* texel 0 is transparent */
#define POLY_DARKEN             0x2000  /* darken what is behind it; only for images */
#define POLY_SHADED             0x0400  /* one colour per corner */

/* What sub_40a340 returns if a polygon is visible: this and the screen sides it crosses */
#define CLIP_VISIBLE            0x8000
#define CLIP_RIGHT              1
#define CLIP_LEFT               2

typedef struct
{
    screenPoint_t pos;              /* 0x0 */
    s32         z;                  /* 0x4 */
} screenVertex_t;                   /* 0x8 */

/* A primitive of an OBJT chunk. Those with fewer corners are shorter, so step by size. sprite_t
   starts the same way. */
typedef struct
{
    u16         size;               /* 0x00 in bytes */
    u16         cornerCount;        /* 0x02 */
    corner_t    corners[7];         /* 0x04 the last one used repeats the first */
} poly_t;                           /* 0x58 */

/* A textured square placed in the scene; squarefx.c keeps a list of them */
typedef struct placedQuad_s
{
    u8          unk_0;              /* 0x00 */
    u8          unk_1;              /* 0x01 */
    u16         texture;            /* 0x02 index into g_5934e4 */
    SVECTOR     position;           /* 0x04 */
    struct placedQuad_s *next;      /* 0x0c */
    sheet_t     *sheet;             /* 0x10 the one it lies on */
    s16         depthBias;          /* 0x14 in units of 4 */
    SVECTOR     vertices[4];        /* 0x16 */
    u8          unk_36[2];          /* 0x36 */
    poly_t      poly;               /* 0x38 */
} placedQuad_t;

typedef struct
{
    s32         vertexCount;        /* 0x00 */
    s32         polygonCount;       /* 0x04 */
    s32         unk_8;              /* 0x08 */
    s32         unk_c;              /* 0x0c */
    SVECTOR     *vertices;          /* 0x10 */
    poly_t      *polygons;          /* 0x14 */
    void        *unk_18;            /* 0x18 offset in the file, like the two above */
    void        *unk_1c;            /* 0x1c the same */
} model_t;

/* A polygon being drawn. While its left edge has been passed and its right edge has not, it is
   also in the list of faces that cover the current pixel, nearest first, that starts at
   g_8b6bb0. */
typedef struct face_s
{
    struct face_s *next;            /* 0x00 */
    struct face_s *prev;            /* 0x04 */
    s32         flags;              /* 0x08 corners[0].texture */
    s32         spanX;              /* 0x0c where its visible span started */
    u32         depth;              /* 0x10 */
    s32         layer;              /* 0x14 high byte of flags */
    s32         open;               /* 0x18 edges entered minus edges left */
    struct edge_s *left;            /* 0x1c */
    struct edge_s *right;           /* 0x20 */
    u8          *texture;           /* 0x24 */
} face_t;                           /* 0x28 */

typedef struct
{
    s32         unk_0;              /* 0x00 */
    s32         u;                  /* 0x04 16.16 */
    s32         du;                 /* 0x08 per line */
    s32         v;                  /* 0x0c */
    s32         dv;                 /* 0x10 */
    face_t      *face;              /* 0x14 */
} edgeSide_t;                       /* 0x18 */

typedef struct edge_s
{
    s32         x;                  /* 0x00 16.16 */
    s32         dx;                 /* 0x04 per line */
    edgeSide_t  enter;              /* 0x08 the face to the right of the edge */
    edgeSide_t  leave;              /* 0x20 the face to the left of the edge */
    struct edge_s *next;            /* 0x38 sorted by x */
    struct edge_s *prev;            /* 0x3c */
    struct edge_s *nextEnding;      /* 0x40 another edge that ends on the same line */
} edge_t;                           /* 0x44 */

#define SPAN_END                -1      /* x after the last span */
#define SPAN_NEXT_LINE          0xffff  /* flags after the last span of a line */

typedef struct
{
    s32         x;                  /* 0x00 */
    s32         line;               /* 0x04 */
    s32         depth;              /* 0x08 */
    s32         length;             /* 0x0c */
    u16         flags;              /* 0x10 corners[0].texture */
    u8          *texture;           /* 0x14 */
    s32         skipLeft;           /* 0x18 hidden pixels of the polygon to the left */
    s32         skipRight;          /* 0x1c and to the right */
    s32         u0;                 /* 0x20 16.16, at the left edge of the polygon */
    s32         v0;                 /* 0x24 */
    s32         u1;                 /* 0x28 at the right edge */
    s32         v1;                 /* 0x2c */
} span_t;                           /* 0x30 */

extern s32 g_46cd60;                    /* time spent drawing spans */
extern s32 g_46cd64;                    /* time spent making spans */
extern s32 g_46cd68;                    /* time spent on everything else */
extern s32 g_46cd6c;                    /* spans drawn */
extern s32 g_46cd70;                    /* edges inserted */
extern s32 g_depthBias;                 // 0x0046cd74 a third of what is added to a face's depth
extern edge_t g_46cd78;                 /* the end of every edge list */
extern s32 g_46cdbc;                    /* screen width */
extern s32 g_46cdc0;                    /* screen height */
extern screenVertex_t g_46cdc8[4];      /* corners of the whole screen */
extern s32 g_46cdf0;                    /* not 0: draw spans of colour 0 */
extern s32 g_46cdf8[4];                 /* a colour for each corner */
extern s32 g_47b618;                    /* du, then its whole part; these are for sub_40bb70 */
extern s32 g_47b61c;                    /* u */
extern s32 g_47b620;                    /* v */
extern s32 g_47b624;                    /* loop count */
extern s32 g_47b628;                    /* pixels left */
extern s32 g_47b62c;                    /* dv, then its whole part */
extern s32 g_47b630;                    /* fraction of du */
extern s32 g_47b634;                    /* fraction of dv */
extern s32 g_590e24;                    /* background colour */
extern face_t *g_594d4c;                /* next free face */
extern span_t *g_594d50;                /* where the masked spans go in g_59e330 */
extern edge_t g_594d60[MAX_LINES];      /* edges that start on each line */
extern edge_t g_59d230;                 /* left side of the screen */
extern u8 *g_59d274;                    /* frame buffer */
extern edge_t *g_59d280[MAX_LINES];     /* edges that end on each line */
extern span_t *g_59da50[MAX_LINES];     /* first span of each line */
extern s32 g_59e220;                    /* number of masked spans */
extern u8 g_59e230[256];                /* each colour darkened to 3/5 */
extern span_t g_59e330[MAX_SPANS];
extern span_t g_6fdc30[MAX_MASKED_SPANS];
extern s32 g_7ad8b0;                    /* next free clip vertex in g_7ad8c0 */
extern screenVertex_t g_7ad8c0[MAX_MODEL_VERTICES + MAX_CLIP_VERTICES];
extern edge_t *g_7ae900[MAX_LINES];     /* like g_59d280 for masked faces */
extern face_t g_7af0d0[MAX_FACES];
extern s32 g_810b50;
extern edge_t g_810b60[MAX_EDGES];
extern s32 g_8b6ba0;                    /* number of masked faces */
extern span_t *g_8b6ba4;                /* next free span */
extern face_t g_8b6bb0;                 /* the background */
extern edge_t *g_8b6bd8;                /* next free edge */
extern u32 g_8b6bdc;                    /* time when the current stage started */
extern edge_t g_8b6be0;                 /* right side of the screen */
extern s32 g_8b6c24;                    /* bytes per line of the frame buffer */
extern edge_t g_8b6c30[MAX_LINES];      /* like g_594d60 for masked faces */

void sub_409f90(poly_t *poly, s32 corner);
void sub_40a250(poly_t *poly);
s32 sub_40a340(poly_t *poly);
void sub_40a6d0(poly_t *in, poly_t *out);
void sub_40a9c0(poly_t *in, poly_t *out);
void sub_40acd0(poly_t *poly);
void sub_40ad00(poly_t *poly);
void sub_40adb0(model_t *model, s32 depth, s32 *colours);
void sub_40ae80(model_t *model, s32 depth, s32 *colours);
void sub_40af40(void);
void sub_40afa0(sprite_t *sprite);
void sub_40b0a0(placedQuad_t *quad);
void sub_40b140(image_t *image, s16 x, s16 y, s32 scale);
void sub_40b2b0(void);
void sub_40b2f0(void);
void sub_40b7c0(void);
void sub_40bb70(u8 *dst, span_t *span);
void sub_40bdb0(u8 *dst, span_t *span);
void sub_40bf60(u8 *dst, span_t *span);
void sub_40bfe0(u8 *frame, s32 pitch);
void sub_40c110(image_t *image, s16 x, s16 y, s32 depth);
void sub_40c4e0(image_t *image, s16 x, s16 y, s32 depth);
void sub_40c750(void);
s32 sub_40c8d0(u8 r, u8 g, u8 b);
void sub_40c960(void);
void sub_40c9c0(s32 width, s32 height);
void sub_40c9f0(void);
void sub_40ca10(u8 *frame, s32 pitch);
void sub_40ca80(u8 *frame, s32 pitch);
s32 sub_40cb20(u8 *frame, s32 pitch);

#endif
