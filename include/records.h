/* records.h -- choosing which player records to see */

#ifndef RECORDS_H
#define RECORDS_H

#include "menu.h"

extern char *g_474230[]; /* game mode names */
extern textBox_t g_records_5176b8;
extern panel_t g_records_5176dc[6];
extern panel_t g_records_51785c;
extern char g_records_51789c[];
extern u8 g_records_517964;  /* state */
extern s32 g_records_517968; /* cursor */
extern u8 g_records_51796c;  /* panel tween */
extern u8 g_records_51796d;  /* slide tween */

void sub_460e20(void);
s32 sub_460f30(void);
s32 sub_461200(void);

#endif
