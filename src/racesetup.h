/* Declarations for the racesetup unit (0x00426f30 to 0x00429550). */
#ifndef RACESETUP_H
#define RACESETUP_H

#include "geometry.h"
#include "option.h"      /* quad_t, tileRect_t and the quad functions */

/* INTERIM SHARED TYPES: replace with include/ headers when they land. */
typedef struct colour_t {
    s16 r;
    s16 g;
    s16 b;
} colour_t;

/* a position without libgte's pad */
typedef struct vec3_t {
    s32 vx;
    s32 vy;
    s32 vz;
} vec3_t;

typedef struct car_t {
    u8 unk_00[0x94];
    s32 unk_94;
    u8 unk_98[8];
    s32 unk_a0;
    u8 unk_a4[0xc];
    s32 unk_b0;
    u8 unk_b4[0x3c];
    vec3_t pos;       /* 0xF0 */
    u8 unk_fc[0x54];
    s32 unk_150;
    u8 unk_154[4];
    s32 unk_158;
    u8 unk_15c[0xc0];
    s32 unk_21c;
    u8 unk_220[0x1e];
    s16 unk_23e;
    u8 unk_240[0xa];
    s16 unk_24a;
    u8 unk_24c[0x5c];
} car_t; /* 0x2a8 */
/* end INTERIM SHARED TYPES */

/* Entry of the task list: a type, an update function and its own data. */
typedef struct task_t {
    u16 type;
    u16 unk_2;
    void (*update)();
} task_t;

typedef struct flagTask_t {
    task_t task;
    s16 unk_8;
    s16 unk_0a;
    s16 frames;
    s16 unk_e;
    car_t *car;
    quad_t *quad;
} flagTask_t;

typedef struct gridTask_t {
    task_t task;
    s32 unk_08;
    s32 unk_c;
    s32 unk_10;
    s32 unk_14;
    s16 delay;
    s16 index;
} gridTask_t;

typedef struct goTask_t {
    task_t task;
    s32 unk_08;
    s32 time;
} goTask_t;

typedef struct fadeTask_t {
    task_t task;
    s32 unk_08;
    s32 frame;
    s32 step;
    s32 level;
    s32 frames;
} fadeTask_t;

typedef struct pushTask_t {
    task_t task;
    s32 unk_08;
    car_t *car;
} pushTask_t;

typedef struct smokeTask_t {
    task_t task;
    s32 unk_08;
    s16 life;
    s16 frame;
    s16 slot;
    s16 unk_12;
    quad_t *quads[2];
    s16 channel;
} smokeTask_t;

typedef struct dropTask_t {
    task_t task;
    s32 unk_08;
    s16 value;
    s16 unk_e;
    car_t *car;
} dropTask_t;

typedef struct countTask_t {
    task_t task;
    s32 unk_08;
    s16 frames;
} countTask_t;

typedef struct soundTask_t {
    task_t task;
    s32 unk_08;
    s16 volume;
    s16 channel;
    s16 sample;
    s16 pitch;
    vec3_t pos;
} soundTask_t;

typedef struct siren_t {
    s16 channel2;
    s16 channel;
    s16 pitch;
    s16 pitchStep;
    s16 volume;
    s16 volumeStep;
    s16 volumeMax;
} siren_t;

typedef struct sirenTask_t {
    task_t task;
    s32 unk_08;
    siren_t siren;
} sirenTask_t;

typedef struct scrollTask_t {
    task_t task;
    s32 unk_08;
    u8 count;
    u8 unk_d[3];
    s32 unk_10;
} scrollTask_t;

typedef struct gridEntry_t {
    s32 active;
    u8 unk_04[0x10];
    struct gridObject_t *object;
    u8 unk_18[8];
} gridEntry_t; /* 0x20 */

typedef struct gridObject_t {
    u8 unk_00[0x28];
    s16 unk_28;
    u8 unk_2a[0x1e];
    quad_t *quad;
} gridObject_t;

typedef struct spawn_t {
    s32 x;
    s32 y;
    u8 unk_08[4];
    s32 angle;
    s16 slot;
} spawn_t;

typedef struct level_t {
    s32 unk_0;
    s32 unk_4;
    u8 unk_08[0x24];
    s16 unk_2c;
    u8 unk_2e[0x26];
    s32 unk_54;
} level_t;

typedef struct panel_t {
    s16 unk_0;
    u8 unk_02[0xf6];
} panel_t; /* 0xf8 */

/* a variable-sized polygon record; size is in bytes */
typedef struct meshPoly_t {
    u16 size;
    u16 vertexCount;
    quadVertex_t vertices[1];
} meshPoly_t;

typedef struct polyList_t {
    s32 count;
    u8 unk_04[0xc];
    meshPoly_t *polys;
} polyList_t;

typedef struct mesh_t {
    s32 unk_0;
    polyList_t list;
} mesh_t;

extern level_t *g_5940f8;
extern car_t g_522b60[];
extern s32 g_516848;
extern gridEntry_t g_4f7214[];
extern s32 g_50d2a8;
extern s32 g_50d2b8;
extern s32 g_50d1d4;
extern s32 g_50d1d8;
extern s32 g_50d1e0;
extern s32 g_50d600;
extern s32 g_50d380;
extern vec3_t g_50d1c4;
extern s32 g_50d52c;
extern s32 g_516850[];
extern SVECTOR g_46eb50;
extern SVECTOR g_46eb58;
extern SVECTOR g_46eb60;
extern SVECTOR g_46eb68;
extern SVECTOR g_46eb80;
extern SVECTOR g_46eb88;
extern s8 g_46eb8c;
extern s32 g_4734dc;
extern panel_t g_520a1c[];
extern mesh_t *g_59355c;
extern s32 g_590e20;
extern s32 g_590e28;
extern colour_t g_50d5ac;
extern colour_t g_50d5b2;
extern colour_t g_50d5b8;
extern colour_t g_50d5be;
extern s32 g_50d5c8;
extern s32 g_50d394;
extern s32 g_50d388;
extern s32 g_50d38c;
extern s32 g_516840;
extern s16 g_4d10b2;
extern s16 g_4d10b4;
extern s16 g_4d10b6;
extern char g_521130[];

void sub_426e60(task_t *task);
void sub_426fb0(flagTask_t *task);
void sub_427060(car_t *car);
void sub_427110(gridTask_t *task);
void sub_427210(gridTask_t *task);
void sub_4272d0(goTask_t *task);
void sub_427350(fadeTask_t *task);
void sub_4273f0(pushTask_t *task);
void sub_427450(smokeTask_t *task);
void sub_427640(dropTask_t *task);
void sub_4276a0(countTask_t *task);
void sub_427730(countTask_t *task);
void sub_4277b0(soundTask_t *task);
void sub_4277f0(s16 sample, s16 pitch, s16 volume, vec3_t *pos);
void sub_427840(task_t *task);
void sub_4278b0(void);
void sub_4278d0(soundTask_t *task);
void sub_4278f0(s16 volume, vec3_t *pos);
void sub_427950(sirenTask_t *task);
void sub_427a30(void);
void sub_427a80(void);
void sub_427ab0(void);
void sub_427ae0(scrollTask_t *task);
void sub_427c00(s32 unused);
void sub_427c30(void);
void sub_427c50(void);
void sub_427330(void);

/* other units */
quad_t *sub_408630(s16 tile, vec3_t *pos, SVECTOR *rot, int width, int height, SVECTOR *colour,
                 int a, int b, int c);
void sub_41d070(int id, int slot, int a, int b, vec3_t *pos);
s16 sub_41d140(s16 bank, s16 sample, int pan, s16 pitch, s16 volume, vec3_t *pos);
void sub_41d230(s16 channel, int bank, s16 pitch);
void sub_41d250(s16 channel, int bank, vec3_t *pos, s16 volume);
void sub_41d2d0(vec3_t *pos, s16 frame, s16 step);
void sub_41d350(s16 channel, int bank);
void sub_41d360(int left, int right);
void sub_420bd0(char *text, int y, int time);
void sub_420c50(void);
void *sub_424740(void);
void sub_424790(void *task);
void *sub_424810(int type);
void sub_426d40(int a, int b, int c, int d, int e, int f, void *g, int h);
int sub_429550(int angle);
int sub_4295b0(int angle);
void sub_4297e0(void);
void sub_44e320(vec3_t *pos, car_t *car);
gridObject_t *sub_44e540(s32 *a, int index);
void sub_4577a0(vec3_t *pos, int a);
void sub_45e3d0(void);
void sub_45e3e0(void);
void sub_45ee40(void);

#endif
