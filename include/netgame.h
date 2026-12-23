/* netgame.h -- tasks: small jobs run once a frame during a race */

#ifndef NETGAME_H
#define NETGAME_H

#include <stdlib.h>

#include "car.h"
#include "game.h"
#include "sheet.h"
#include "sprite.h"
#include "task.h"
#include "sndevent.h"
#include "sound.h"
#include "camera.h"




/* A network event that plays a sound on the other machines */
typedef struct
{
    netEvent_t  header;             /* 0x0 */
    u8          unk_4;              /* 0x4 */
    u8          unk_5;              /* 0x5 the sound */
    u8          unk_6;              /* 0x6 */
} soundEvent_t;

/* What sub_425420 needs of the entries at 0x004f7200 or nearby; another unit owns them. */
typedef struct
{
    s32         unk_0;              /* 0x0 */
    u8          unk_4[0x1c];        /* 0x4 */
} gridEntry_t;                      /* 0x20 */

extern s32 g_471de0;
extern s32 g_4734cc;  /* high resolution screen */
extern char *g_473588[];
extern gridEntry_t g_4f7214[];
extern s32 g_50d224;
extern s32 g_50d228;
extern s32 g_50d23c;
extern s32 g_50d250;
extern s32 g_50d264;
extern s32 g_50d2a8;
extern s32 g_50d2ac;
extern s32 g_50d2cc;
extern s32 g_50d2d0;
extern s32 g_50d2ec;
extern s32 g_50d2f0;
extern s32 g_50d2f8;  /* team game */
extern s32 g_50d314;  /* players still in the race */
extern s32 g_50d318;
extern s32 g_50d31c;  /* number of players in the race */
extern s32 g_50d334;
extern s32 g_50d51c;
extern s32 g_50d520;
extern s32 g_50d52c;
extern s32 g_50d604;
extern s32 g_50d608;  /* sides still to place */
extern s32 g_50d61c;
extern s32 g_50d620;
extern s16 g_50d7c0[8];  /* score of each side */
extern s32 g_50d7d0;                /* points needed to win, probably */
extern s32 g_50d7d4;
extern s32 g_516838;
extern s32 g_51683c;
extern s32 g_516844;  /* frames the task list has run */
extern s32 g_51684c;  /* which banner is on screen, 0 = none */
extern u8 g_519b0a;
extern u8 g_519b0b;
extern s32 g_590e24;

/* Functions of other units */
char *sub_4097e0(s32 player);
void sub_408cd0(sprite_t *sprite, s16 frame);
void sub_408f00(sprite_t *sprite);
s32 sub_40c8d0(s32 x, s32 y, s32 angle);
void sub_40da10(car_t *car);
void sub_410870(car_t *car);
void sub_4117b0(void);
s32 sub_412830(car_t *car, car_t *other);
void sub_4132b0(car_t *car);
s32 sub_41c380(s32 model, SVECTOR *pos, SVECTOR *rotation, s32 a4, s32 a5, s32 a6);
void sub_41fd20(void);
void sub_41fdf0(void);
s32 sub_420010(s32 player, s32 place);
void sub_420410(s32 x, s32 y, s32 state);
void sub_420bd0(char *text, s32 y, s32 player);
void sub_420c50(void);
quad_t *sub_420cd0(s16 frame, screenPos_t *pos, s16 a3);
void sub_420e30(quad_t *sprite, screenPos_t *pos);
void sub_420eb0(quad_t *sprite);
void sub_423000(s32 event);
void sub_423040(void);
void sub_423270(void);
void sub_423c20(void);
s32 sub_423cb0(s32 timeout);
void sub_427930(void);
void sub_42d000(car_t *car);
void sub_42f720(car_t *car);
s32 sub_43cc70(void);
void sub_43d250(car_t *car, s32 a2, s32 a3);
void sub_43e270(car_t *car);
void sub_442340(s32 x, s32 y, s32 angle);
void sub_44e0f0(VECTOR *world, car_t *car);
void sub_457bc0(camera_t *camera, s32 a2);
void sub_457be0(camera_t *camera, s32 x, s32 y, s32 z);
void sub_457e00(s32 a1, s32 a2);
s32 sub_458010(u8 a1);
s32 sub_458060(u8 a1);
void sub_45e370(s32 player);

void sub_424660(s32 a1, s32 a2, u8 a3);
void sub_424680(void);
void sub_424690(u8 a1, s32 a2, s32 a3);
s32 sub_4246c0(s32 a1, u8 a2);
void sub_424700(void);
task_t *sub_424740(void);
void sub_424790(task_t *task);
void sub_4247e0(void);
task_t *sub_424810(s32 id);
void sub_424830(task_t *task);
void sub_424b70(task_t *task);
void sub_424d80(void);
void sub_424dc0(tileRef_t *ref, s16 id);
void sub_424ea0(task_t *task);
s32 sub_425420(s16 *leader, s16 *loser, s32 a3);
void sub_425690(void);
s32 sub_425940(s32 player);
s32 sub_425960(s32 player);
s32 sub_4259b0(s32 player);
s32 sub_425a40(s32 player);
void sub_425a80(s32 player);
void sub_425ae0(task_t *task);
void sub_425c70(s32 player);
void sub_425d30(task_t *task);
void sub_425f00(void);
void sub_426080(s32 player);
void sub_426150(task_t *task);
void sub_426350(s32 follow);
void sub_4263f0(task_t *task);
void sub_4265a0(void);
void sub_426650(task_t *task);
void sub_426810(void);
void sub_4268c0(task_t *task);
void sub_4268e0(void);
void sub_426930(task_t *task);
void sub_4269c0(s32 frame, s32 altFrame, quad_t *sprite, s32 a4);
void sub_426a00(task_t *task);
void sub_426a60(s32 x, s32 y, s32 state);
void sub_426aa0(task_t *task);
void sub_426ae0(s32 timer, void (*call)(s32 arg), s32 arg);
void sub_426b10(task_t *task);
void sub_426c90(task_t *task);
void sub_426d40(sheet_t *sheet, s16 x, s16 y, s16 z, s16 steps,
                s32 objectX, s32 objectY, s32 objectZ);
void sub_426e60(task_t *task);

#endif
