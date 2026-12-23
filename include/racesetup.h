/* racesetup.h -- tasks for the start of a race and settings for each track (0x00426f30) */

#ifndef RACESETUP_H
#define RACESETUP_H

#include "netgame.h"
#include "task.h"

/* Where sub_4274e0 puts a puff of smoke: behind both wheels, probably */
typedef struct
{
    VECTOR      pos;                /* 0x00 */
    s32         angle;              /* 0x0c */
    s16         slot;               /* 0x10 index into g_516850 */
} smokeSpawn_t;

extern SVECTOR g_46eb50;                /* rotation and colour of new sprites */
extern color_t g_46eb58;
extern SVECTOR g_46eb60;
extern color_t g_46eb68;
extern SVECTOR g_46eb80;
extern color_t g_46eb88;
extern s8 g_46eb8c;                     /* counts 0 to 28 */
extern s16 g_4d10b2;
extern s16 g_4d10b4;
extern s16 g_4d10b6;
extern task_t *g_516850[8];             /* TASK_SMOKE by slot */
extern s32 g_516878;
extern s32 g_590e20;                    /* frame of the animated texture, 0 to 15 */
extern s32 g_590e28;                    /* its image */

void sub_426f30(car_t *car);
void sub_426fb0(task_t *task);
void sub_427060(car_t *car);
void sub_4270c0(void);
void sub_427110(task_t *task);
void sub_4271d0(s32 x, s32 y, s32 z);
void sub_427210(task_t *task);
void sub_4272b0(void);
void sub_4272d0(task_t *task);
void sub_427330(void);
void sub_427350(task_t *task);
void sub_4273b0(s32 step, s32 frames);
void sub_4273f0(task_t *task);
void sub_427430(car_t *car);
void sub_427450(task_t *task);
task_t *sub_4274e0(smokeSpawn_t *spawn);
void sub_427640(task_t *task);
void sub_427670(car_t *car);
void sub_4276a0(task_t *task);
void sub_427710(void);
void sub_427730(task_t *task);
void sub_427790(void);
void sub_4277b0(task_t *task);
void sub_4277f0(s16 sample, s16 pitch, s16 volume, VECTOR *pos);
void sub_427840(task_t *task);
void sub_4278b0(void);
void sub_4278d0(task_t *task);
void sub_4278f0(s16 volume, VECTOR *pos);
void sub_427930(void);
void sub_427950(task_t *task);
void sub_427a30(void);
void sub_427a80(void);
void sub_427ab0(task_t *task);
void sub_427ac0(void);
void sub_427ae0(task_t *task);
void sub_427c00(s32 unk);
void sub_427c30(task_t *task);
void sub_427c50(void);
void sub_427c60(s16 r, s16 g, s32 b);
void sub_427c80(s16 r, s16 g, s32 b);
void sub_427ca0(s16 r, s16 g, s32 b);
void sub_427cc0(s16 r, s16 g, s32 b);
void sub_427ce0(s32 r, s32 g, s32 b);
void sub_429010(s32 track);
void sub_429300(s32 track);

#endif
