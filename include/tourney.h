/* tourney.h -- choosing a tournament */

#ifndef TOURNEY_H
#define TOURNEY_H

#include "sheet.h"
#include "gametype.h"
#include "geometry.h"
#include "menu.h"
#include "text.h"

#define MODEL_COUNT       3
#define TOURNAMENT_PANELS 7

extern u16 g_470aec;
extern u16 g_470af0;

void sub_43f030(void);
void sub_43f050(void);
void sub_43f2c0(void);
s32 sub_43f320(void);
s32 sub_43f600(void);
u16 sub_43f720(void);
u16 sub_43f750(void);

#endif
