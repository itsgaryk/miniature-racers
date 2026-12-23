/* cheat.h -- cheat codes */

#ifndef CHEAT_H
#define CHEAT_H

#include "types.h"

#define MAX_PARTICLES 64

typedef struct particle_t
{
    s32 unk_0;
    s32 unk_4;
    s32 unk_8;
    s32 unk_c;
    u8 unk_10;
    u8 unk_11;
    u8 unk_12[2];
} particle_t; /* 0x14 */

extern u16 g_46e610;
extern u16 g_46e614;
extern u16 g_46e618;
extern u16 g_46e61c;
extern particle_t g_4d1500[MAX_PARTICLES];

void sub_422590(void);
void sub_422700(void);
void sub_422710(s32 car, s16 value);
void sub_422730(u8 which, char *src, u16 count, char *dst);
void sub_422770(u8 which, char *src, u16 count, char *dst);
void sub_4227b0(u8 subtract, char *key, char *src, u16 count, char *dst);
void sub_422820(char *out, u8 which);

#endif
