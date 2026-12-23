/* frontend.h -- setting up a race */

#ifndef FRONTEND_H
#define FRONTEND_H

#include "draw2d.h"
#include "geometry.h"
#include "menu.h"
#include "menumodel.h"
#include "text.h"
#include "video.h"

/* The menus and the races share memory: the 0x1a98 bytes from g_519b78 are kept in g_spritePool
   while a race runs. */
#define MENU_STATE_SIZE 0x1a98

/* The car of a preview and where it stands */
typedef struct previewModel_t
{
    worldObject_t *model;
    s32 scaleX;
    s32 scaleY;
    s32 scaleZ;
    SVECTOR angle;
    s32 x;
    s32 y;
    s32 z;
    u32 *colours;
} previewModel_t; /* 0x28 */

/* A car preview and its place on screen. */
typedef struct preview_t
{
    s32 positionX;
    s32 positionY;
    s16 tileX;
    s16 tileY;
    s8 state;
    u8 unk_d[3];
    image_t *sprite;
    s32 scale; /* 0x14, 12-bit fraction */
    s16 timer;
    u8 unk_1a[2];
    textBox_t label; /* 0x1C */
    char *name;
    s16 heading;
    s16 speed;
    s32 height;
    s32 rise;
    s32 bounce;
    s16 unk_54;
    s16 x; /* where it comes to rest */
    s16 y;
    s16 drawX; /* where it is drawn */
    s16 drawY;
    s16 width;
    s16 boxHeight;
    u8 slide; /* tween id */
    u8 unk_63;
    s32 car;
    s32 model;
    u8 unk_6c[0x14];
    previewModel_t *ref;
    u16 buttons; /* 0x84 what a computer player presses */
    u8 unk_86;
    u8 unk_87;
} preview_t; /* 0x88 */

extern SVECTOR g_4705a8; /* heading of the preview car */
extern SVECTOR g_4705b0; /* its speed */
extern u8 g_4705b8[][2];
extern s16 g_470650[];
extern s16 g_470654[];
extern u8 g_470658[][3];
extern u8 g_470670[][5];
extern s32 g_470690;
extern u8 g_519b1c;
extern u8 g_519b1d;
extern u8 g_519b27;
extern s8 g_519b28;
extern s8 g_519b29;
extern u16 g_4706a0[12]; /* buttons a computer player may press */
extern s32 g_519b64;
extern u16 g_frontend_519b9c;
extern textBox_t g_frontend_519c50;
extern textBox_t g_frontend_519c74;
extern textBox_t g_frontend_519c98;
extern textBox_t g_frontend_519cbc;
extern textBox_t g_frontend_519ce0;
extern textBox_t g_frontend_519d04;
extern image_t *g_frontend_519d28;
extern image_t *g_frontend_519d2c;
extern image_t *g_frontend_519d30;
extern u8 g_course_519e7c;
extern s32 g_frontend_519e7c;
extern u8 g_course_519e7d;
extern image_t *g_course_519e80;
extern u8 g_frontend_519e80;
extern u8 g_frontend_519e81;
extern textBox_t g_frontend_519e84;
extern textBox_t g_ladder_519ea0[8]; /* knockout: quarter finalists */
extern textBox_t g_frontend_519ea8;
extern textBox_t g_frontend_519ecc;
extern textBox_t g_frontend_519ef0;
extern s32 g_frontend_519f0c;
extern s32 g_frontend_519f10;
extern u8 g_frontend_519f14; /* tween ids */
extern u8 g_frontend_519f15;
extern u8 g_frontend_519f16;
extern u8 g_frontend_519f17;
extern u8 g_frontend_519f18;
extern u8 g_frontend_519f1a;
extern u8 g_frontend_519f1b;
extern u8 g_frontend_519f1c;
extern u8 g_frontend_519f1d;
extern u8 g_frontend_519f1e;
extern u8 g_frontend_519f20;
extern u8 g_frontend_519f21;
extern s8 g_frontend_519f22; /* knockout match */
extern preview_t g_frontend_519f24[];
extern textBox_t g_frontend_519fc0[4]; /* semi finalists */
extern textBox_t g_frontend_51a050[2]; /* finalists */
extern textBox_t g_frontend_51a098;    /* champion */
extern textBox_t *g_frontend_51a0bc[]; /* the two names about to race */
extern panel_t g_frontend_51a0c4;
extern u16 g_frontend_51a364;
extern previewModel_t g_frontend_51a700[];
extern u8 g_frontend_51a848;
extern u8 g_frontend_51a849;
extern u8 g_frontend_51a84a;
extern u8 g_frontend_51a84d;
extern u8 g_frontend_51a84e; /* the car picked at random */
extern u8 g_frontend_51a84f;
extern u8 g_frontend_51a850;
extern u8 g_frontend_51a851;
extern u16 g_frontend_51a852; /* frames left to wait */
extern u16 g_frontend_51a854; /* results state */
extern u16 g_frontend_51a856;
extern s32 g_51b794;
extern s32 g_58fcd8;
extern s32 g_58fcdc;

void sub_434240(void);
void sub_4343a0(void);
void sub_434770(preview_t *preview, s32 unused1, s32 unused2);
void sub_434810(void);
void sub_434840(s32 i);
s32 sub_434a90(s32 index, s32 count, s16 size, s16 gap);
void sub_434ac0(void);
s32 sub_434ff0(void);
void sub_435030(void);
void sub_435090(void);
void sub_4351d0(void);
void sub_435210(void);
void sub_435290(void);
void sub_4352d0(void);
void sub_4352e0(void);
void sub_4357e0(void);
void sub_435870(void);
s32 sub_435950(void);
void sub_435ef0(preview_t *preview, u16 buttons);
void sub_436100(void);

#endif
