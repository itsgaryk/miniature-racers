/* chalresult.h -- the challenge screens after a race */

#ifndef CHALRESULT_H
#define CHALRESULT_H

#include "credits.h"
#include "draw2d.h"
#include "geometry.h"
#include "text.h"

typedef struct lightSetup_t
{
    s16 x;
    s16 y;
    u8 r;
    u8 g;
    u8 b;
} lightSetup_t; /* 0x8 */

typedef union
{
    image_t     *image;
    char        *text;              /* the credits */
} screenItem_t;                     /* 0x4 */

typedef struct modelSlot_t
{
    s32 model;
    s32 unk_4;
} modelSlot_t; /* 0x8 */

extern lightSetup_t g_46dad0[3];
extern u8 g_46db38[];
extern u8 g_51b610;
extern s32 g_592e1c;

void sub_417fe0(s32 screen, s16 x, s16 y);
void sub_418270(s32 screen, s16 x, s16 y);
void sub_418580(void);
void sub_418680(s32 screen, s16 x);

#endif
