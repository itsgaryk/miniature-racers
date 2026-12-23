/* particles.h -- falling confetti, drawn over the screen */

#ifndef PARTICLES_H
#define PARTICLES_H

#include "draw2d.h"
#include "freelist.h"
#include "types.h"

/* Positions are in 1/64 pixel. */
typedef struct confetti_s
{
    struct confetti_s *next;        /* 0x0 */
    s16         x;                  /* 0x4 */
    s16         y;                  /* 0x6 */
    s16         vx;                 /* 0x8 */
    s16         vy;                 /* 0xa */
    u8          frame;              /* 0xc */
    u8          shape;              /* 0xd */
    u8          colour;             /* 0xe */
    u8          unk_f;              /* 0xf */
} confetti_t;                       /* 0x10 */

/* A rectangle in the PlayStation's video memory */
typedef struct
{
    s16         x;                  /* 0x0 */
    s16         y;                  /* 0x2 */
    s16         w;                  /* 0x4 */
    s16         h;                  /* 0x6 */
} vramRect_t;                       /* 0x8 */

extern spriteDef_t g_473318;
extern s32 g_4cd980;
extern s16 g_516074;
extern s32 g_516124;
extern s32 g_5171a4;
extern s16 g_517188;
extern vramRect_t g_5191a4;
extern vramRect_t g_5191ac;
extern vramRect_t g_5191b4;
extern vramRect_t g_5191bc;
extern vramRect_t g_5191c4;
extern s32 g_5191d0;
extern vramRect_t g_519b0c;
extern vramRect_t g_519b14;
extern s32 g_519b60;
extern s32 g_519b64;
extern pool_t *g_519b68;
extern u8 g_51b610;
extern s32 g_51b614;
extern s32 g_51b618;
extern s32 g_51b61c;
extern u8 g_51b78f;
extern s32 g_5200c4;

s32 sub_45b6c0(s32 spawn);
void sub_45b790(confetti_t *particle);
void sub_45b890(pool_t *pool);
void sub_45b8b0(void);
void sub_45bb80(void);

#endif
