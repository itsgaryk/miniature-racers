/* racerecord.h -- racerecord unit */

#ifndef RACERECORD_H
#define RACERECORD_H

#include "types.h"

extern u8 *g_58f8c8;                /* where the events of a frame start in the message */
extern u8 *g_58fcd0;                /* the events added this frame */

void sub_43a350(void);
void sub_43a390(void);

#endif
