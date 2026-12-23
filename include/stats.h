/* stats.h -- the statistics screen */

#ifndef STATS_H
#define STATS_H

#include "powerup.h"
#include "car.h"
#include "types.h"
#include "game.h"
#include "menu.h"

typedef struct trackInfo_t
{
    char *name;
    s32 unk_4[4];
} trackInfo_t; /* 0x14 */

extern trackInfo_t g_46c5e0[];
extern textBox_t g_stats_5176b8;
extern textBox_t g_stats_5176dc;
extern textBox_t g_stats_517700[4][3];
extern panel_t g_stats_5178b0;
extern panel_t g_stats_5178f0;
extern panel_t g_stats_517930;
extern u8 g_stats_517970;    /* stats screen state */
extern s8 g_stats_517971;    /* first track shown */
extern u8 g_stats_517972;    /* heading tween */
extern u8 g_stats_517973[4]; /* row tweens */
extern u8 g_520084;    /* which table is shown */

void sub_42c070(void);
s32 sub_42c230(void);
void sub_42c620(void);
void sub_42ca20(s32 time, u8 track, u8 laps, s32 testDrive, u8 value, char *out);
void sub_42cb40(record_t *record, char *out);

void sub_42cc50(car_t *car);
void sub_42cce0(car_t *car);
void sub_42ce30(car_t *car);
void sub_42cf10(car_t *car);

#endif
