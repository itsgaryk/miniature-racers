/* inputrec.h -- recording and replaying input */

#ifndef INPUTREC_H
#define INPUTREC_H

#include "types.h"

#define RECORD_SIZE 2000

/* data holds (value, repeat) pairs; a repeat of 0xFF ends the stream. */
typedef struct inputRecord_t
{
    s32 time; /* -1: empty */
    s32 pos;
    s32 track;
    u8 data[RECORD_SIZE];
} inputRecord_t; /* 0x7DC */

typedef struct inputRepeat_t
{
    s32 recValue;
    s32 playValue;
    s16 playCount;
    u16 recCount;
    s32 playing;
} inputRepeat_t;

extern inputRepeat_t g_5169a8;
extern u8 g_522e08[];
extern inputRecord_t g_53a650; /* being recorded */
extern inputRecord_t g_53ae2c; /* being played back */

void sub_41db30(void);
void sub_41db70(void);
void sub_41dc80(s32 value);
void sub_41dcd0(s32 value, u16 repeat);
s32 sub_41dd30(void);
void sub_41dda0(void);

#endif
