/* collection.h -- cars won in a challenge: the checks and the collection screen */

#ifndef COLLECTION_H
#define COLLECTION_H

#include "game.h"
#include "geometry.h"
#include "menumodel.h"
#include "raster.h"
#include "text.h"

typedef struct courseTimes_t
{
    s32 unk_0;
    s32 unk_4;
    s32 unk_8[3];
} courseTimes_t; /* 0x14 */

extern courseTimes_t g_46c5e8[];
extern s8 g_46dae8[6];
extern s32 g_46daf0[6]; /* percentages of the course time */
extern s8 g_46db08[8];  /* level unlocked on each course, by kind of award */
extern s8 g_46db10[8];
extern s8 g_46db18[8];
extern s8 g_46db20[8];
extern s8 g_46db28[8];
extern s8 g_46db30[8];
extern u8 g_4cd881;
extern u8 g_4cd886;
extern textBox_t g_collection_51a234;
extern u8 g_collection_51a258;        /* tween ids */
extern SVECTOR g_collection_51a25a[]; /* positions of the spinning cars */
extern SVECTOR g_collection_51a27a[]; /* and their rotations */
extern s32 g_collection_51a29c[];     /* their models */
extern s32 g_collection_51a2ac;
extern s32 g_collection_51a2b0;
extern u8 g_collection_51a2b4;
extern u8 g_collection_51a2b5;
extern u8 g_collection_51a2b6;
extern u8 g_collection_51a2b7;
extern u8 g_collection_51a2b8;
extern u8 g_collection_51a2b9;
extern u8 g_collection_51a2ba;
extern u8 g_collection_51a2bb;
extern u8 g_collection_51a2bc;
extern u8 g_collection_51a2bd;
extern u8 g_collection_51a2be;
extern u8 g_collection_51a2bf;
extern s16 g_collection_51a2c0; /* delay */
extern s8 g_collection_51a2c2;  /* state of the screen */
extern s8 g_collection_51a2c3;  /* player being shown */
extern u8 g_challenge_51a660;   /* the car just unlocked */
extern u8 g_challenge_51a662;
extern s16 g_539d80[];    /* car of each slot */
extern model_t *g_5936e8; /* the mesh of the car just loaded */
extern u8 *g_59456c;

void sub_418950(s32 screen, s16 x, s16 y);
s32 sub_4192e0(s32 withExit);
s32 sub_419410(void);
s32 sub_419580(void);
void sub_419690(character_t *player, s32 level);
s32 sub_419740(void);
s32 sub_419790(void);
s32 sub_419800(void);
s32 sub_419870(void);
s32 sub_4198e0(void);
s32 sub_4199a0(void);
void sub_419a60(void);
void sub_419ad0(worldObject_t *model, MATRIX *camera);

#endif
