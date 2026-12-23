/* Declarations used by the challenge and tournament screens. */
#ifndef CHALLENGE_H
#define CHALLENGE_H

#include "frontend.h"
#include <stdio.h>

typedef struct SVector {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVector; /* 0x8 */

typedef struct Vector {
    int x;
    int y;
    int z;
} Vector; /* 0xC */

typedef struct Matrix {
    s16 m[3][3];
    int t[3];
} Matrix; /* 0x20 */

typedef struct Point {
    s16 x;
    s16 y;
} Point; /* 0x4 */

typedef struct Vertex {
    s16 x;
    s16 y;
    int z;
} Vertex; /* 0x8 */

typedef struct Quad {
    s16 field_0;
    s16 field_2;
    s16 field_4;
    s16 field_6;
    u8 field_8[8];
    struct {
        s16 index;
        u8 field_2[10];
    } vert[4];
    u8 field_40[0x18];
} Quad; /* 0x58; size from the stack frame only */

typedef struct Model {
    Matrix local;
    Matrix world;
    u8 field_40[8];
    SVector offset;
    u8 field_50[4];
    int field_54;
    u8 field_58[0x1C];
} Model; /* 0x74 */

typedef struct Light {
    int field_0[7];
} Light; /* 0x1C */

typedef struct LightSetup {
    s16 x;
    s16 y;
    u8 r;
    u8 g;
    u8 b;
} LightSetup; /* 0x8 */

typedef struct SpriteIndex {         /* first sprite of each group in the sprite set */
    u8 field_0[0x18];
    int field_18;
    u8 field_1C[0x24];
    int field_40;
    u8 field_44[0x10];
    int field_54;
} SpriteIndex;

extern SpriteIndex *g_5940FC;
extern u8 g_46DB48[][8];             /* colour ramps */
extern u8 g_46DB38[];
extern LightSetup g_46DAD0[3];
extern int g_4734C8;
extern int g_4734D8;                 /* screen width */
extern int g_4734DC;                 /* screen height */
extern Model g_4CDCB0[];
extern int g_50D594;
extern int g_50D598;
extern char g_517650[];              /* font */
extern Matrix g_519B78;               /* camera */
extern char g_519BD2[];              /* text being built */
extern Model *g_519CC4;
extern SVector g_519CD4;              /* rotation of the unlocked car */
extern Vector g_519CDC;               /* its position */
extern int g_519CF0;
extern Sprite *g_51A1C4;
extern SVector g_51A434[64];
extern s16 g_51A634;
extern int g_51A638;
extern Light g_519C70[3];
extern Sprite *g_51A1C8;
extern s16 g_51A1E0;
extern int g_51B5DC;
extern u8 g_51B60B;
extern u8 g_51B610;
extern TextBox g_51A63C;
extern int g_50D2AC;
extern Sprite *g_5934E4;
extern int g_5940F0;
extern int g_592E1C;
extern u8 g_51A661;
extern u8 g_51A666;                  /* tween ids */
extern u8 g_51A667;
extern Matrix g_5445A0;
extern Vertex g_7AD8C0[4];

extern int g_46DA48;
extern int g_50D2A0;
extern int g_50D2F8;
extern u8 g_51A1CE;
extern u8 g_51A3FB;
extern u8 g_51A663;
extern u16 g_51A664;
extern u8 g_51B5D8;
extern u8 g_51B5E4;                  /* tween ids */
extern u8 g_51B5E5;
extern u8 g_51B5E6;
extern u8 g_51B5E7;
extern u8 g_51B60A;                  /* "YES" is highlighted */
extern u8 g_51B60C;                  /* previous screen */
extern u8 g_51B60D;                  /* current screen */
extern u8 g_51B60E;                  /* next screen */

extern Panel g_519D0C;
extern Panel g_519D4C;
extern TextBox g_519DD4;
extern TextBox g_519DF8;
extern TextBox g_519E1C;
extern TextBox g_519E40;
extern TextBox g_519E64[24];        /* three columns of eight */

void sub_4085F0(void);
void sub_408F90(void);
void sub_415280(char *title, int arg);
void sub_415400(void);
void sub_415420(void);
void sub_415460(void);
void sub_415630(int arg);
void sub_415EF0(void);
void sub_417350(int screen, int hideLeft, int hideRight);
void sub_417C30(void);
void sub_417CE0(s16 angle, int distance);
u8 sub_417FA0(u8 *ramp);
int sub_417830(void);
int sub_417960(void);
void sub_418580(void);
void sub_417560(void);
void sub_4179B0(void);
void sub_417FE0(int screen, s16 x, s16 y);
void sub_418270(int screen, s16 x, s16 y);
void sub_418680(int screen, s16 x);
void sub_418950(int screen, s16 x, s16 y);
int sub_4192E0(int withExit);
int sub_419410(void);
int sub_419580(void);
void sub_419690(Player *player, int level);
int sub_419740(void);
int sub_419790(void);
int sub_419800(void);
int sub_419870(void);
int sub_4198E0(void);
int sub_4199A0(void);
void sub_419A60(void);
void sub_419AD0(Model *model, Matrix *camera);
void sub_41A570(void);
void sub_41A5E0(void);
int sub_414E60(int *result);
int sub_416030(int *time, int *target);
void sub_43CBD0(char *source, char *destination);
void sub_43CBF0(int time, char *text);
int sub_45C840(int course);
int sub_45C870(int course, int race);
int sub_45C8B0(void);
int sub_45C9C0(Player *player, int course, int race);
void sub_419C00(int screen, s16 x, s16 y);
void sub_41A220(int screen, s16 x, s16 y);
void sub_41A480(int screen, s16 x, s16 y);
void sub_41A600(int screen, s16 x, s16 y);
void sub_41A760(int screen, s16 x, s16 y);
void sub_41A830(int screen, s16 x, s16 y);
void sub_41AF70(int screen, s16 x, s16 y);
int sub_414CA0(void);
void sub_415A60(int arg);
void sub_427CC0(int r, int g, int b);
void sub_43C3B0(u8 *quad, int depth, int x, int y);
char *sub_45C990(int index);
int sub_45CCB0(int course);
void sub_45CE60(int arg);
void sub_448CD0(Light *light);
void sub_448CF0(Light *light);
void sub_448D10(Light *light, s16 x, s16 y);
void sub_448DA0(Light *light, u8 r, u8 g, u8 b);
void sub_448E50(int arg);
void sub_40AD00(Quad *quad);
void sub_41B780(void);
int sub_41C380(int id, SVector *position, SVector *rotation, int arg4, int arg5, int arg6);
void sub_41C470(void);
void sub_41C710(Model *model, Matrix *camera);
void sub_41C850(int index, SVector *position, SVector *rotation);
void sub_41D380(int arg);
void sub_443590(Quad *quad, Vertex *vertices, int *colours);
void sub_448F80(int x, int y);
void sub_448FA0(Matrix *matrix);
void sub_448FE0(Matrix *matrix);
void sub_449250(SVector *in, Matrix *matrix, s16 *screen, int *flag);
void sub_4494F0(Matrix *matrix, Vector *translation);
void sub_4495B0(SVector *rotation, Matrix *matrix);
int sub_45CCC0(void);
void sub_45CCE0(void);

#endif
