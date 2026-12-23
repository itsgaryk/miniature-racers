/* Framed menu panels, name entry, controller setup and the menus around them. */
#ifndef PANELS_H
#define PANELS_H

/* frontend.h declares these without all of their arguments or widths. */
#define sub_4323F0 sub_4323F0_no_font
#define sub_40CDA0 sub_40CDA0_int_depth
#define sub_432560 sub_432560_int_depth
#define sub_40CD30 sub_40CD30_int_box
#include "frontend.h"
#undef sub_4323F0
#undef sub_40CDA0
#undef sub_432560
#undef sub_40CD30
void sub_4323F0(Panel *panel, void *font, s16 x, s16 y, s16 width, s16 height);
void sub_40CDA0(char *text, TextBox *box, u16 depth);
void sub_432560(char *text, Panel *panel, u16 depth);
void sub_40CD30(TextBox *box, void *font, int alignX, int alignY, s16 x, s16 y, s16 width, s16 height);

/* The flat rectangle behind a panel: Panel.field_C up to Panel.text. */
typedef struct Fill {
    int width;
    int height;
    u8 color[3];
    u8 field_B;
    int field_C;
} Fill;

typedef struct Cheat {
    u8 flag;
    char *on;
    char *off;
} Cheat;

extern Sprite *g_58FD20;           /* panel frame sprites */
extern Sprite *g_5934E4;           /* menu sprites */
extern int *g_5940FC;              /* first sprite of each group */

extern Cheat g_470420[4];
extern char g_519188[];            /* name being entered */
extern u8 g_519197;
extern u8 g_51919A;
extern u8 g_51919B;                /* tween ids */
extern int g_5200CC;
extern int g_517690;
extern int g_47045C;
extern char g_474248[];            /* "ABC...": the name entry grid */
extern TextBox g_518BA0[40];
extern TextBox g_517694;
extern TextBox g_519140;
extern TextBox g_519164;
extern u8 g_51763C[];              /* a font */

void sub_432340(Panel *panel, u8 r, u8 g, u8 b, u8 brightness, int field_18, int scale);
void sub_4323E0(Sprite *frame);
s16 sub_40CB40(void *font, char *text);       /* width of the text */
void sub_43C3B0(Fill *fill, int depth, int x, int y);
void sub_44FD70(TextBox *box, int highlighted);

typedef struct SVector {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVector;

/* A 3D object shown beside a menu. */
typedef struct MenuObject {
    int field_0;
    int field_4;
    int field_8;
    int field_C;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
    int field_18;
    int field_1C;
    int field_20;
    int field_24;
} MenuObject;

/* An entry of the model table. */
typedef struct Model {
    u8 field_0[0x48];
    s16 field_48;
    u8 field_4A[0xA];
    int field_54;
    u8 field_58[0x1C];
} Model; /* 0x74 */

typedef struct ModelRef {
    Model *model;
    int scaleX;
    int scaleY;
    int scaleZ;
    SVector angle;
    int x;
    int y;
    int z;
    u8 field_24[4];
} ModelRef; /* 0x28 */

/* A car preview and its place on screen. */
typedef struct Preview {
    int positionX;
    int positionY;
    s16 tileX;
    s16 tileY;
    u8 state;
    u8 field_D[3];
    Sprite *sprite;
    int flags;
    s16 field_18;
    u8 field_1A[2];
    TextBox label;         /* 0x1C */
    char *name;
    s16 heading;
    s16 speed;
    int height;
    int rise;
    int bounce;
    s16 field_54;
    s16 x;
    s16 y;
    u8 field_5A[4];
    s16 width;
    s16 boxHeight;
    u8 slide;              /* tween id */
    u8 field_63;
    int car;
    int model;
    u8 field_6C[0x14];
    ModelRef *ref;
    u8 field_84[2];
    u8 field_86;
    u8 field_87;
} Preview; /* 0x88 */

/* Two of the race setup globals are a tween id pair in some paths and a whole value in others. */
typedef union Handle {
    int value;
    Sprite *sprite;
    struct {
        u8 slide;
        u8 state;
    } ids;
} Handle;

typedef struct Point {
    int x;
    int y;
} Point;

/* Controller selection */
extern u8 g_517786;
extern u8 g_517787;
extern u8 g_517788;                /* tween ids */
extern u8 g_51778A;
extern TextBox g_517694;
extern Panel g_5176B8;
extern MenuObject g_5176F8;
extern char *g_473588[];

/* The cursor that glides between grid positions; 24.8 fixed point. */
typedef struct Glide {
    int x;
    int y;
    int speedX;
    int speedY;
    int accelX;
    int accelY;
    int targetX;
    int targetY;
    int topX;
    int topY;
    int pending;
    u16 steps;
} Glide;

extern Glide g_5191D4;
extern int g_519204;               /* bounds */
extern int g_519208;
extern int g_51920C;
extern int g_519210;
extern Point *g_519214;            /* 30 per row */

/* Track choice */
extern u8 g_519B1E;                /* group */
extern u8 g_519B1F[8];             /* index in each group */
extern u8 g_519B2A[8];             /* tracks available in each group */
extern u8 g_519B32[];              /* the available tracks */
extern u8 g_46C5B0[];
extern u8 g_470548[8];
extern u8 g_470550[8];
extern u8 g_470558[8];
extern u8 g_470560[8];
extern u8 g_470568[8];
extern u8 g_470570[8];
extern u8 g_470578[8];
extern u8 g_470580[8];
extern u8 g_470588[8];
extern u8 g_470590[8];
extern u8 g_470598[10];
extern int g_46E658;
extern int g_50D2AC;
extern int g_50D2B8;
extern int g_50D2F4;
extern u8 g_51B610;
extern int g_51B618;

u8 sub_404D20(int track);
u8 sub_45C8B0(void);
void sub_4512F0(MenuObject *object);
void sub_433A10(int *x, int *y);
void sub_433A30(int x, int y);
u8 sub_433E20(int group, int index);
void sub_433E50(void);
int sub_4340F0(void);
int sub_434160(int group);
void sub_434190(int count);
int sub_4336E0(void);
int sub_433860(void);
void sub_434770(Preview *preview, int unused1, int unused2);

/* Race setup */
extern Preview g_519F24[];
extern Model g_4CDCB0[];
extern u8 g_470670[][5];
extern u8 g_470658[][3];
extern int g_470690;
extern s16 g_470650[];
extern s16 g_470654[];
extern u8 g_4705B8[][2];
extern u8 *g_594544[];
extern u8 *g_5940E8;
extern u8 g_4CD880[];
extern u8 g_519B1C;
extern u8 g_519B1D;
extern u8 g_519B27;
extern u8 g_519B28;
extern u8 g_519B29;
extern int g_519B64;
extern Sprite *g_519D28;
extern Sprite *g_519D2C;
extern Sprite *g_519D30;
extern Handle g_519E7C;
extern Handle g_519E80;
extern u8 g_519E81;
extern int g_519F0C;
extern int g_519F10;
extern u8 g_51A84A;
extern u8 g_51A84F;
extern s16 g_51A854;
extern int g_4734C8;
extern int g_46DA48;
extern int g_50D2B0;
extern int g_50D2B4;
extern int g_51B794;
extern s16 g_592B3E;

int sub_404300(int arg);
char sub_409870(int arg);
int sub_414D90(int arg);
void sub_415440(void);
int sub_41C380(int id, SVector *position, SVector *angle, int a, int b, int c);
void sub_45EED0(int track, int arg);
int sub_434A90(int index, int count, s16 size, s16 gap);
void sub_4351D0(void);
void sub_435210(void);
void sub_435290(void);
void sub_4352D0(void);

/* Menu screens and their transitions */
typedef struct Matrix {
    s16 m[3][3];
    int t[3];
} Matrix;

typedef struct Vector {
    int x;
    int y;
    int z;
} Vector;

extern Panel g_5177EC[7];
extern TextBox g_5176DC[7];
extern Panel g_5179AC;
extern u8 g_5179EC;                /* state */
extern u8 g_5179ED;                /* tween ids */
extern u8 g_5179EE;
extern u8 g_5179F0;                /* number of entries */
extern int g_5191A0;
extern int g_5191CC;
extern u8 g_517720[];              /* three 3D models */
extern u8 g_51773C[];
extern u8 g_517758[];
extern s8 g_517774[18];
extern u8 g_517789;
extern void *g_51771C;
extern int g_517690;
extern int g_520088;
extern int g_52008C;
extern u8 g_51763C[];
extern u8 g_517650[];              /* fonts */
extern u8 g_517678[];
extern u8 g_4705A8[];
extern u8 g_4705B0[];
extern s16 g_4705AC;
extern s16 g_4705B2;
extern int g_50D2A0;
extern int g_50D2A8;
extern int g_50D594;
extern int g_50D598;
extern int g_50D59C;
extern int g_50D5A0;
extern int g_50D5A4;
extern int g_50D5A8;
extern int g_58FCD8;
extern int g_58FCDC;
extern int g_4F7310[0x6A6];
extern int g_519B78[0x6A6];
extern u16 g_519B9C;
extern TextBox g_519C50;
extern TextBox g_519C74;
extern TextBox g_519C98;
extern TextBox g_519CBC;
extern TextBox g_519CE0;
extern TextBox g_519D04;
extern TextBox g_519E84;
extern TextBox g_519EA0;
extern TextBox g_519EA8;
extern TextBox g_519ECC;
extern TextBox g_519EF0;
extern u8 g_519F14;                /* tween ids */
extern u8 g_519F15;
extern u8 g_519F16;
extern u8 g_519F17;
extern u8 g_519F18;
extern u8 g_519F1A;
extern u8 g_519F1B;
extern u8 g_519F1C;
extern u8 g_519F1D;
extern u8 g_519F1E;
extern u8 g_519F20;
extern u8 g_519F21;
extern s8 g_519F22;
extern ModelRef g_51A700[];
extern u8 g_51A848;
extern u8 g_51A849;
extern u8 g_51A850;
extern u8 g_51A851;
extern u16 g_51A856;
extern u8 g_51A84D;
extern u8 g_522B60[][0x2A8];

void sub_4043A0(void);
void sub_4085F0(void);
void sub_4098F0(void);
void sub_40CF90(void);
void sub_410BA0(int angle, u8 *sound);
void sub_414C20(void);
void sub_414CC0(void);
void sub_4151B0(int arg);
void sub_415420(void);
void sub_415460(void);
void sub_415630(int track);
void sub_415640(void);
void sub_41B780(void);
void sub_41C470(void);
void sub_41C930(void);
void sub_422550(s16 players);
void sub_422710(int player, int team);
void sub_427D00(int track);
void sub_429770(void);
void sub_43C710(int a, int b, int c);
void sub_43CB00(void);
void sub_43F780(void);
void sub_448CD0(u8 *model);
void sub_448CF0(u8 *model);
void sub_448D10(u8 *model, int a, int b);
void sub_448DA0(u8 *model, int x, int y, int z);
void sub_448DF0(int r, int g, int b);
void sub_448E50(int arg);
void sub_448F80(int width, int height);
void sub_4490A0(u8 *vector, Matrix *matrix, Vector *out);
void sub_4495B0(u8 *angle, Matrix *matrix);
void sub_44FDE0(int screen);
void sub_44FFB0(void);
int sub_450F80(int button);
void sub_4558D0(void);
u8 sub_45CBE0(Player *player);
void sub_45CC50(void);
int sub_432950(void);
void sub_433390(void);
int sub_433CA0(int refresh);
void sub_434240(void);
void sub_434810(void);
void sub_434840(int i);
void sub_4343A0(void);
int sub_434FF0(void);
void sub_435030(void);
void sub_435090(void);
void sub_4352E0(void);
void sub_4357E0(void);
void sub_435870(void);
void sub_436100(void);

#endif
