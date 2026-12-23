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
extern textBox_t g_tourney_5176b8;
extern panel_t g_tourney_5176dc;
extern panel_t g_tourney_51771c;
extern panel_t g_tourney_51775c[TOURNAMENT_PANELS];
extern menuModel_t g_tourney_51791c[MODEL_COUNT];
extern light_t g_tourney_517994;
extern light_t g_tourney_5179b0;
extern light_t g_tourney_5179cc;
extern u8 g_tourney_5179f8;
extern s32 g_tourney_5179fc;
extern u8 g_517a00; /* screen state */
extern u8 g_517a01; /* selected tournament */
extern u8 g_517a02;
extern u8 g_517a03;
extern u8 g_517a04;

void sub_43f030(void);
void sub_43f050(void);
void sub_43f2c0(void);
s32 sub_43f320(void);
s32 sub_43f600(void);
u16 sub_43f720(void);
u16 sub_43f750(void);

#endif
