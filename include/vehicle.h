/* vehicle.h -- choosing a car */

#ifndef VEHICLE_H
#define VEHICLE_H

#include "gametype.h"
#include "geometry.h"
#include "menu.h"
#include "menumodel.h"
#include "text.h"

#define MAX_VEHICLES 40

/* The cars that can be chosen, in a row */
typedef struct
{
    s32 count;
    menuModel_t models[MAX_VEHICLES];
} vehicleRow_t;

extern s32 g_5443e0; /* position of the carousel */

void sub_451430(void);
void sub_4515b0(void);
s32 sub_451900(void);
s32 sub_4522f0(void);
s32 sub_452370(void);
void sub_4526f0(s32 vehicle);
void sub_4527e0(u8 value, u8 *high, u8 *low);

#endif
