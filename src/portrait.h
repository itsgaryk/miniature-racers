#ifndef PORTRAIT_H
#define PORTRAIT_H

#include "types_media.h"

/* One blink/talk cycle of a character portrait. */
typedef struct FaceCycle {
    u16 frames;
    u16 delay;              /* ticks per frame */
    u16 minPause;
    u16 maxPause;
} FaceCycle;

/* Animation of one character's portrait texture. */
typedef struct FaceAnim {
    FaceCycle cycle[2];     /* 0x00 */
    s16 state;              /* 0x10 */
    u16 pad12;
    u16 frame;              /* 0x14 */
    u16 timer;              /* 0x16 */
    s32 sprite;             /* 0x18: index into the sprite table */
    u32 offsets[1];         /* 0x1C: per frame, byte offset of the pixels from this field */
} FaceAnim;

/* A character portrait on screen. Entry 0 is unused. */
typedef struct Face {
    u8 pad0[8];
    s32 visible;            /* 0x08 */
    s32 unkC;               /* 0x0C */
    u8 pad10[8];
    s32 x;                  /* 0x18 */
    s32 y;                  /* 0x1C */
    u8 pad20[0x24];
    struct Image *image;    /* 0x44 */
    u16 baseImage;          /* 0x48 */
    u16 expression;         /* 0x4A */
    s32 mood;               /* 0x4C */
    s32 slide;              /* 0x50: 0 off, 1 in, 2 shown, 3 out */
    s32 slideOffset;        /* 0x54 */
    u16 bobStep;            /* 0x58 */
    u16 activeStep;         /* 0x5A */
} Face;

/* 8-byte entry of the sprite table. */
typedef struct Sprite {
    u32 page;               /* 0x00: low byte is the texture page */
    u8 x;
    u8 y;
    u8 w;
    u8 h;
} Sprite;

typedef struct Image {
    u8 data[8];
} Image;

extern Face g_4d5340[];
extern FaceAnim **g_519238;
extern FaceAnim **g_51923c;
extern FaceAnim *g_594100[];
extern FaceAnim *g_594154[];
extern Image *g_5171a0;
extern u16 g_474d48;
extern u16 g_474d4c;
extern u16 g_474d50;
extern u16 g_474d54;
extern s32 g_4739e0[];
extern Sprite *g_5934e4;
extern u8 *g_5930e4[];
extern u8 g_4cd880[256];    /* texture pages to upload again */
extern s32 g_4734c8;
extern s32 g_50d2a4;
extern s16 g_592e00;
extern u16 g_521132;

u16 sub_445cc0(u8 character);
void sub_443170(s32 page);
int sub_444710(void);
int sub_409b00(void);

void sub_45bee0(u32 *out);
void sub_45bf30(FaceAnim *anim, int frame);
void sub_45bfd0(FaceAnim *anim);
void sub_45c1b0(u8 character);
void sub_45c200(u8 character);
void sub_45c250(u16 current);
void sub_45c300(void);
void sub_45c3b0(void);
void sub_45c520(void);
void sub_45c580(void);
void sub_45c5c0(void);
void sub_45c5f0(void);
void sub_45c610(void);
void sub_45c630(void);
void sub_45c660(u16 face, u16 slot, int active);
void sub_45c720(u16 current);
void sub_45c780(u16 face);
void sub_45c7d0(u16 car);
void sub_45c800(void);

#endif
