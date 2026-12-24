/* stats.h -- the statistics screen */

#ifndef STATS_H
#define STATS_H

#include "car.h"
#include "game.h"
#include "menu.h"

typedef struct trackInfo_t
{
    char *name;
    s32 buttons;                    /* for the title bar */
    s32 unk_8[3];
} trackInfo_t; /* 0x14 */

extern trackInfo_t g_46c5e0[];
extern u8 g_520084;    /* which table is shown */

void sub_42c070(void);
s32 sub_42c230(void);
void sub_42c620(void);
void sub_42ca20(s32 time, u8 track, u8 laps, s32 testDrive, u8 value, char *out);
void sub_42cb40(record_t *record, char *out);

#endif
