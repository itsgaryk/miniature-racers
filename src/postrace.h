/* postrace.h -- setting up the screens after a race */

#ifndef POSTRACE_H
#define POSTRACE_H

#include "netgame.h"

/* A pair of objects on a results screen */
typedef struct
{
    s32         object;             /* 0x0 index into g_4cdcf8 */
    s32         unk_4;              /* 0x4 */
} objectSlot_t;                     /* 0x8 */

extern s16 g_46da50[8];
extern s16 g_46da60[8];
extern s16 g_46da70[8][3];
extern s16 g_46daa0[8][3];
extern u8 g_517650[];
extern texRect_t *g_51a1c8;
extern u8 g_51a1ce;
extern objectSlot_t g_51a1d0[2];
extern s16 g_51a1e0;
extern s8 g_51a210;
extern u8 g_51a234[];
extern s32 g_51a29c[4];
extern s32 g_51a2ac;
extern s32 g_51a2b0;
extern texRect_t *g_51b5dc;
extern u8 g_51b60b;
extern s32 g_592e1c;

/* Functions of other units */
void sub_4085f0(void);
s8 sub_409870(s32 player);
s32 sub_409b00(void);
void sub_40cd30(u8 *a1, u8 *a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
void sub_414c20(void);
void sub_415a60(s32 a1);
void sub_41b780(void);
void sub_43caa0(void);

s16 sub_4166d0(s16 *out);
void sub_417100(s32 set);
void sub_417190(void);
texRect_t *sub_417220(void);
void sub_417240(void);

#endif
