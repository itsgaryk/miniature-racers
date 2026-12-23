/* The vehicle selection screen. */
#ifndef VEHICLE_SELECT_H
#define VEHICLE_SELECT_H

#include "player_count.h"
#include "car_colours.h"

/* Vehicle selection screen ------------------------------------------------- */

/* One vehicle of the carousel. */
typedef struct VehicleModel {
    int slot;
    int scaleX;
    int scaleY;
    int scaleZ;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
    int angle;
    int field_1C;
    int field_20;
    void *data;
} VehicleModel; /* 0x28 */

/* What a player has unlocked for one vehicle: 31 of these start at Player
   offset 0x39A. */
typedef struct VehicleStats {
    u8 level;
    u8 acceleration;     /* 0: not available */
    u8 topSpeed;
    u8 grip;
    u8 field_4;
    u8 handling;
    u8 field_6[6];
} VehicleStats; /* 0xC */

#define VEHICLE_STATS(player) ((VehicleStats *)(g_473580->players[player].field_372 + 0x28))
#define MAX_VEHICLES 31
#define MAX_MODELS 40

typedef struct Widget {
    u8 field_0[0x1C];
} Widget;

extern VehicleModel g_517698[MAX_MODELS];
extern int g_count_517694;          /* shares the address of g_517694 */
extern Widget g_517CD8;
extern Widget g_517CF4;
extern Widget g_517D10;
extern TextBox g_517D2C;
extern TextBox g_517D50;
extern TextBox g_517D74;
extern TextBox g_517D98;
extern TextBox g_517DBC;
extern Panel g_517DE0;
extern Panel g_517E20;
extern Panel g_517E60;
extern Panel g_517EA0;
extern char g_517EE0[];
extern u16 g_517F80[];              /* vehicles the player has */
extern Sprite *g_517FC0;
extern Sprite *g_517FC4;
extern u8 g_517FC8;                 /* state */
extern u8 g_517FC9;                 /* cursor */
extern u8 g_517FCB;                 /* number of vehicles */
extern u8 g_517FCC;                 /* tweens */
extern u8 g_517FCD;
extern u8 g_517FCE;
extern u8 g_517FCF;
extern u8 g_517FD0;
extern u8 g_517FD1;
extern int g_517690;                /* next screen */
extern int g_4734C8;
extern int g_50D59C;
extern int g_50D5A0;
extern int g_50D5A4;
extern int g_50D5A8;
extern s16 g_50D5BE;
extern s16 g_50D5C0;
extern s16 g_50D5C2;
extern int g_5191A0;                /* player choosing */
extern int g_5191CC;
extern int g_52008C;
extern int g_5443E0;                /* carousel position */
extern void *g_5938E8[];

char *sub_409AF0(int vehicle);      /* vehicle name */
char sub_409870(int player);        /* colour */
void sub_414420(int vehicle, int slot, int colour);
void sub_414980(void);
void sub_4142A0(void);
void sub_41C470(void);
void sub_427C60(int x, int y, int z);
void sub_427C80(int x, int y, int z);
void sub_427CA0(int x, int y, int z);
void sub_43C710(int x, int y, int z);
void sub_442A20(void);
void sub_443170(int slot);
void sub_443530(void);
void sub_448CD0(Widget *widget);
void sub_448CF0(Widget *widget);
void sub_448D10(Widget *widget, int x, int y);
void sub_448DA0(Widget *widget, int r, int g, int b);
void sub_448DF0(int r, int g, int b);
void sub_448E50(int arg);
void sub_448F80(int x, int y);
void sub_44FDE0(int screen);
void sub_4512F0(VehicleModel *model);

void sub_451430(void);
void sub_4515B0(void);
int sub_451900(void);
int sub_4522F0(void);
int sub_452370(void);
void sub_4526F0(int vehicle);

#endif
