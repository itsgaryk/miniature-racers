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

extern vehicleRow_t g_vehicle_517694;
extern light_t g_vehicle_517cd8;
extern light_t g_vehicle_517cf4;
extern light_t g_vehicle_517d10;
extern textBox_t g_vehicle_517d2c;
extern textBox_t g_vehicle_517d50;
extern textBox_t g_vehicle_517d74;
extern textBox_t g_vehicle_517d98;
extern textBox_t g_vehicle_517dbc;
extern panel_t g_vehicle_517de0;
extern panel_t g_vehicle_517e20;
extern panel_t g_vehicle_517e60;
extern panel_t g_vehicle_517ea0;
extern char g_vehicle_517ee0[];
extern u16 g_vehicle_517f80[]; /* vehicles the player has */
extern image_t *g_vehicle_517fc0;
extern image_t *g_vehicle_517fc4;
extern u8 g_vehicle_517fc8; /* state */
extern u8 g_vehicle_517fc9; /* cursor */
extern u8 g_vehicle_517fcb; /* number of vehicles */
extern u8 g_vehicle_517fcc; /* tweens */
extern u8 g_vehicle_517fcd;
extern u8 g_vehicle_517fce;
extern u8 g_vehicle_517fcf;
extern u8 g_vehicle_517fd0;
extern u8 g_vehicle_517fd1;
extern s32 g_5443e0; /* position of the carousel */

void sub_451430(void);
void sub_4515b0(void);
s32 sub_451900(void);
s32 sub_4522f0(void);
s32 sub_452370(void);
void sub_4526f0(s32 vehicle);
void sub_4527e0(u8 value, u8 *high, u8 *low);

#endif
