/* ttresult.h -- results of time trials and test drives */

#ifndef TTRESULT_H
#define TTRESULT_H

#include "draw2d.h"
#include "frontend.h"
#include "geometry.h"
#include "text.h"

extern SVECTOR g_470620;
extern spriteDef_t g_470628;
extern u16 g_470638; /* text flash phase */
extern s8 g_473584[];
extern char *g_473a18[];         /* knockout round names */
extern char *g_47bda4;           /* name of the record holder */
extern char g_frontend_519c36[]; /* record time */
extern image_t g_58fce0[];

void sub_4363a0(s32 unused, s32 time, s32 *record);
void sub_436670(void);
s32 sub_436850(preview_t *preview);
void sub_436b30(preview_t *preview);
void sub_436c50(void);
void sub_4372f0(textBox_t *box);
void sub_437d60(void);
s32 sub_437f50(s32 comment);
s32 sub_437340(void);

#endif
