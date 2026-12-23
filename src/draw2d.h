/* 2D draw list: sprites queued into depth buckets, then drawn in order. */
#ifndef DRAW2D_H
#define DRAW2D_H

#define DEPTH_MAX 0x100

#define SPRITE_DOUBLE    0x0100   /* camera offset is applied twice */
#define SPRITE_FLAG_1000 0x1000   /* selects the alternative blitter */
#define SPRITE_FLAG_8000 0x8000   /* copied out by sub_43c780 */

typedef struct Sprite {
    unsigned int flags;
    unsigned char unk_4;
    unsigned char unk_5;
    unsigned char w;
    unsigned char h;
} Sprite;                       /* 8 bytes */

typedef struct Prim {
    Sprite *spr;
    int x;
    int y;
    struct Prim *next;
} Prim;                         /* 16 bytes */

/* Template for a one-off sprite, see sub_43c3b0. */
typedef struct SpriteDef {
    int w;
    int h;
    unsigned char unk_8;
    unsigned char unk_9;
    unsigned char unk_a;
    unsigned char unk_b;        /* non-zero: flags are replaced by 0x2400 */
    unsigned int flags;
} SpriteDef;

typedef struct Unk5940fc {
    unsigned char pad_0[0x3c];
    int unk_3c;                 /* first sprite of the panel drawn by sub_43c240 */
} Unk5940fc;

extern int g_51b86c;            /* draw offset x */
extern int g_51b870;            /* draw offset y */
extern int g_51b874;            /* draw order / depth scale selector */
extern int g_520080;            /* non-zero: always use sub_40c110 */
extern int g_470a08;            /* depth bucket splitting the two passes */
extern SpriteDef g_470a10;
extern int g_470a20[];
extern Sprite g_4d1a00[];       /* pool of one-off sprites */
extern Prim g_4f3210[];         /* pool of list entries */
extern Prim *g_51fc78;          /* next free list entry */
extern Sprite *g_52007c;        /* next free one-off sprite */
extern Prim *g_543570[DEPTH_MAX + 1];
extern Sprite *g_5934e4;
extern Unk5940fc *g_5940fc;

void sub_40c110(Sprite *spr, int x, int y, int z);
void sub_40c4e0(Sprite *spr, int x, int y, int z);
void sub_443cf0(Sprite *spr, int x, int y, int alt, int z, int *colours);
void sub_448f80(int x, int y);
void sub_448f90(int distance);
int sub_429550(int angle);
int sub_4295b0(int angle);

void sub_43c1b0(Sprite *spr, int depth, int x, int y);
void sub_43c240(int depth, int x, int y, int frame);
void sub_43c3b0(SpriteDef *def, int depth, int x, int y);
void sub_43c470(unsigned int flags, int depth, int x, int y, int w, int h);
void sub_43c520(int first_pass);
void sub_43c6d0(void);
void sub_43c700(int x, int y);
void sub_43c710(int degrees, int width, int height);
void sub_43c780(Prim *out);
void sub_43c7e0(Prim *p);

#endif
