/* comment.h -- the race commentator: rules that pick the next phrase of the commentary video */

#ifndef COMMENT_H
#define COMMENT_H

#include "race.h"
#include "types.h"
#include "video.h"

extern s16 g_4732b4;                /* number of rules in the firing set */
extern s16 g_4732b8;                /* number of rules waiting to be added */
extern s16 g_4732bc;                /* number of rules waiting to be removed */
extern s16 g_4732c0;                /* frames since the last phrase */
extern u8 g_4732c4;                 /* the last phrase */
extern u8 g_4732c8;
extern u8 g_4732cc;
extern u8 g_4732d0;
extern u8 g_4732d4;
extern u8 g_4732d8;
extern u8 g_4732dc;
extern s32 g_4732e0;
extern phrase_t g_473a50[];
extern phrase_t g_473b58[];
extern phrase_t g_473c60[];
extern phrase_t g_473d68[];
extern phrase_t g_473e70[];
extern s32 g_51b794;
extern s16 g_543a10[];              /* rules waiting to be removed */
extern s16 g_543a50[];              /* rules waiting to be added */
extern s16 g_543a90[];              /* the firing set */
extern s16 g_543acc;                /* handle of a looping sound */
extern u8 g_543ace;                 /* which commentator, 1 to 5 */
extern u8 g_543acf;
extern s32 g_543ad0;                /* length of the last phrase, in the unit of g_4732c0 */
extern phrase_t *g_543ad4;          /* this commentator's phrases */

void sub_458430(s32 phrase);
void sub_458480(u8 commentator);
void sub_4585e0(carReport_t *report);
void sub_458650(s16 rule);
void sub_4586a0(u16 rule);
void sub_458700(void);
u8 sub_458820(s16 rule, carReport_t *report);
void sub_459020(carReport_t *report);
u8 sub_4590a0(s16 rule, carReport_t *report);
void sub_459ad0(carReport_t *report);
u8 sub_459b40(s16 rule, carReport_t *report);
void sub_45a430(carReport_t *report);
u8 sub_45a4a0(s16 rule, carReport_t *report);
void sub_45ac10(carReport_t *report);
u8 sub_45ac80(s16 rule, carReport_t *report);
void sub_45b640(carReport_t *report);

#endif
