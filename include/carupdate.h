/* carupdate.h -- surfaces, bumps and magnets that act on a car, and paths over the map */

#ifndef CARUPDATE_H
#define CARUPDATE_H

#include "raceflow.h"
#include "car.h"
#include "trackmap.h"
#include "types.h"
#include "sheet.h"

/* A magnet over a track of the BREAKY theme that pulls cars up */
typedef struct
{
    VECTOR position;                /* 0x00 */
    s32 angle;                      /* 0x0c the way it faces */
    s16 number;                     /* 0x10 */
    s16 track;                      /* 0x12 */
} magnet_t;                         /* 0x14 */

typedef struct
{
    u8 unk_0[0xc];
    s16 timer;                      /* 0x0c */
    u8 unk_e[0xe];
    s16 voice;                      /* 0x1c */
} magnetTask_t;

void sub_444570(s32 *textures, s32 *unk);
void sub_444640(s32 player, s32 car);
void sub_444720(void);
roadTile_t *sub_444730(s32 columns, s32 rows);
void sub_4447d0(car_t *car);
void sub_444b70(car_t *car);
u16 sub_444be0(car_t *car);
void sub_444bf0(void);
void sub_444cf0(car_t *car, s32 force);
void sub_444d40(car_t *car);
void sub_445620(car_t *car, s32 distance);
void sub_4456c0(car_t *car, SVECTOR *velocity, s32 maxSpeed, s32 slowdown);
s32 sub_445740(s32 x, s32 y);
s32 sub_445770(car_t *car, s32 across, s32 down);
void sub_4458f0(car_t *car);
void sub_445ae0(car_t *car);
void sub_445c50(car_t *car);
void sub_445ca0(car_t *car);
s16 sub_445cc0(u8 square);
void sub_445d20(s32 *column, s32 *row, u16 heading, s32 forward);
void sub_445db0(s32 column, s32 row, mapRace_t *race);
u16 sub_445e80(s32 column, s32 row, u16 heading);
void sub_4460d0(s32 column, s32 row);
void sub_446100(s32 column, s32 row, u16 heading, mapRace_t *race);
u16 sub_446390(s32 column, s32 row, u16 heading);
s16 sub_446620(mapRace_t *race);
void sub_446670(car_t *car, magnet_t *magnet);
void sub_446960(car_t *car);
void sub_446a20(magnet_t *magnet);
void sub_446ac0(void);

extern u8 g_471d68[4][16];          /* direction by quarter turns and entry in a direction map */
extern magnet_t g_4735b8[];
extern magnetTask_t *g_516850[8];
extern mapRace_t g_519248[10];      /* paths found by sub_446100 */
extern u16 g_519b08;                /* how many */

#endif
