/* Declarations for the option unit (0x004088b0 to 0x00409f80). */
#ifndef OPTION_H
#define OPTION_H

#include <string.h>
#include <stdlib.h>
#include "geometry.h"

/* INTERIM SHARED TYPES: replace with include/ headers when they land. */
typedef struct character_t {
    u8 unk_0;
    char name[9];
    u8 unk_a;
    u8 unk_b;
    s32 unk_c[43];
    s32 unk_b8[43];
    s32 unk_164[43];
    s32 unk_210[43];
    u8 unk_2bc[43];
    u8 unk_2e7[43];
    u8 unk_312[43];
    u8 unk_33d[43];
    s16 unk_368;
    s16 unk_36a;
    s16 unk_36c;
    s16 unk_36e;
    s16 unk_370;
    u8 unk_372;
    u8 unk_373;
    u8 unk_374;
    u8 unk_375[29];
    u8 unk_392[8];
    u8 unk_39a[0x174];
} character_t; /* 0x510 */

typedef struct playerSlot_t {
    u8 unk_0[8];
    u8 unk_8;
    u8 unk_9;
    u8 unk_a;
    u8 unk_b;
    u8 unk_c;
    u8 unk_d[3];
} playerSlot_t; /* 0x10 */

typedef struct trackTime_t {
    s32 unk_0;
    u8 unk_4;
    u8 unk_5[11];
    s32 unk_10;
    u8 unk_14;
    u8 unk_15[11];
} trackTime_t; /* 0x20 */

typedef struct trackRecord_t {
    trackTime_t unk_0;
    trackTime_t unk_20;
} trackRecord_t; /* 0x40 */

typedef struct gameState_t {
    char signature[15];
    u8 unk_0f[0x55];
    u8 unk_64;
    u8 unk_65[5];
    s8 unk_6a;
    u8 unk_6b;
    s8 unk_6c;
    s8 unk_6d;
    u8 unk_6e[4];
    u8 unk_72;
    u8 unk_73;
    u8 unk_74;
    u8 unk_75;
    u8 unk_76[4];
    char unk_7a[12];
    u8 unk_86[4];
    u8 unk_8a[18];
    u8 unk_9c;
    u8 unk_9d;
    u8 unk_9e;
    u8 unk_9f[0x18];
    u8 unk_b7;
    u8 unk_b8;
    u8 unk_b9[8];
    u8 unk_c1[11];
    character_t characters[8]; /* 0xCC */
    u8 unk_294c[0x28];
    u8 unk_2974;
    u8 unk_2975;
    u8 unk_2976;
    u8 unk_2977;
    u8 unk_2978[6];
    u16 unk_297e[5];
    u8 unk_2988[8];
    u8 unk_2990[8];
    u8 unk_2998[4];
    u8 unk_299c[2];
    u8 unk_299e;
    u8 unk_299f;
    u8 unk_29a0;
    u8 unk_29a1;
    u8 unk_29a2;
    u8 unk_29a3;
    s32 unk_29a4;
    playerSlot_t players[8]; /* 0x29A8 */
    trackRecord_t tracks[43]; /* 0x2A28 */
} gameState_t;

extern gameState_t *g_473580;
/* end INTERIM SHARED TYPES */

typedef struct quadVertex_t {
    u16 index;
    u16 flags;
    s32 u;
    s32 v;
} quadVertex_t;

typedef struct quad_t {
    u16 unk_0;
    u16 vertexCount;
    quadVertex_t vertices[5];
    u8 unk_40[0x18];
    SVECTOR pos; /* 0x58 */
    SVECTOR rot; /* 0x60 */
    s16 width;
    s16 height;
    s16 unk_6c;
    s16 unk_6e;
    SVECTOR corners[4]; /* 0x70 */
    struct quad_t *next;  /* 0x90 */
    s16 unk_94;
    s16 unk_96;
    u32 colours[4][2]; /* 0x98 */
} quad_t;

/* a queued semi-transparent quad, sorted by depth */
typedef struct sortEntry_t {
    struct sortEntry_t *next;
    quad_t *quad;
    MATRIX matrix;
} sortEntry_t;

typedef struct tileRect_t {
    s32 flags;
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} tileRect_t;

typedef struct driverEntry_t {
    s8 unk_0;
    char name[19];
} driverEntry_t;

extern quad_t *g_50db6c;
extern quad_t *g_50db70;
extern int g_50db74;
extern SVECTOR g_46cb10;
extern VECTOR g_46cb18;
extern u8 g_46cb24[4];
extern s32 g_4734c8;
extern sortEntry_t *g_8bf100[256];
extern sortEntry_t g_8bf500[100];
extern sortEntry_t *g_8c04a0[256];
extern int g_8c08a0;
extern MATRIX g_4734f8;
extern tileRect_t *g_5934e4;
extern u8 g_473584[4];
extern char *g_473588[4];
extern char *g_473598[];
extern int g_50d2b4;
extern u8 g_46cc50[8];
extern int g_46cc58[];
extern char g_46ccec[];
extern char g_46cce0[];
extern s16 g_592b3e;
extern driverEntry_t g_592b55[];
extern s32 g_58f864;
extern u8 g_46ccd4;
extern s16 g_46ccd8;
extern s32 g_46ccdc;
extern char g_517694[];
extern char g_5176b8[];
extern char g_5176dc[];
extern char g_51771c[];
extern char g_51775c[6][0x40];
extern char g_51763c[];
extern char g_517650[];
extern u8 g_5178f4;
extern u8 g_5178f5;
extern u8 g_5178f7;

void sub_408b20(quad_t *quad, MATRIX *view);
void sub_408cd0(quad_t *quad, s16 tile);
void sub_408e40(quad_t *quad, u8 *colour);
void sub_408f00(quad_t *quad);
void sub_408f10(quad_t *quad);
void sub_409040(void);
void sub_409120(void);
void sub_409220(void);
void sub_409250(void);
void sub_409270(void);
void sub_409280(void);
void sub_4092e0(void);
void sub_409310(void);
void sub_409340(character_t *character);
s8 sub_409870(int player);
int sub_409b00(void);
s16 sub_409bb0(s16 buttons, int delay);
int sub_409ef0(void);

/* other units */
void sub_40afa0(quad_t *quad);
void sub_40cca0(void *a, s16 b, int c);
void sub_40cd30(void *a, void *b, int c, int d, int e, int f, int g, int h);
void sub_40cda0(char *text, void *a, int b);
void sub_41d3b0(int a, int b);
void sub_4323c0(void *a, s16 b, int c);
void sub_4323f0(void *a, void *b, s16 x, s16 y, s16 w, s16 h);
void sub_432560(char *text, void *a, int colour);
void sub_4328f0(void *a, int b, int c);
void sub_43cb00(void);
void sub_4495b0(SVECTOR *rot, MATRIX *matrix);
void sub_449cd0(MATRIX *a, MATRIX *b, MATRIX *out);
void sub_44ffb0(void);
int sub_450eb0(void);
void sub_455190(char *text, int a, int b);
int sub_4551e0(void);
void sub_4557c0(int a, int b);
int sub_458010(u8 a);
s16 sub_458060(u8 a);
void sub_458210(u8 *a, int b, int c, int d, int e, int f, int g);
char *sub_45c990(int id);

#endif
