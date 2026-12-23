/* postrace.h -- setting up the screens after a race */

#ifndef POSTRACE_H
#define POSTRACE_H

#include "netgame.h"
#include "text.h"
#include "table.h"
#include "menu.h"
#include "menumodel.h"
#include "option.h"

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
extern image_t *g_51a1c8;
extern u8 g_51a1ce;
extern objectSlot_t g_51a1d0[2];
extern s16 g_51a1e0;
extern s8 g_51a210;
extern textBox_t g_51a234;
extern s32 g_51a29c[4];
extern s32 g_51a2ac;
extern s32 g_51a2b0;
extern image_t *g_51b5dc;
extern u8 g_51b60b;
extern s32 g_592e1c;

/* Functions of other units */
void sub_4085f0(void);
void sub_414c20(void);
void sub_415a60(s32 a1);
void sub_41b780(void);

s16 sub_4166d0(s16 *out);
void sub_417100(s32 set);
void sub_417190(void);
image_t *sub_417220(void);
void sub_417240(void);

#endif
