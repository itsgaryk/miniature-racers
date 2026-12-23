/* table.h -- result rows: sorting, time formatting and best times */

#ifndef TABLE_H
#define TABLE_H

#include "car.h"
#include "game.h"

typedef s32 (*compareFn_t)(void *a, void *b);

void sub_43c830(s32 base, s32 count, u32 size, compareFn_t compare);
s32 sub_43c8f0(player_t *a, player_t *b);
s32 sub_43c900(player_t *a, player_t *b);
s32 sub_43c910(player_t *a, player_t *b);
s32 sub_43c960(player_t *a, player_t *b);
s32 sub_43c9b0(player_t *a, player_t *b);
s32 sub_43c9c0(player_t *a, player_t *b);
s32 sub_43c9d0(player_t *a, player_t *b);
void sub_43c9e0(void);
void sub_43ca40(void);
void sub_43ca70(void);
void sub_43caa0(void);
void sub_43cad0(void);
void sub_43cb00(void);
void sub_43cb30(void);
s32 sub_43cb60(player_t *a, player_t *b);
void sub_43cba0(void);
void sub_43cbd0(char *src, char *dst);
void sub_43cbf0(s32 time, char *buf);
s32 sub_43cc70(void);

#endif
