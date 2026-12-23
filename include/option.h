/* option.h -- sprites in the 3D scene, the options in g_game and the tournament menu (0x004088b0) */

#ifndef OPTION_H
#define OPTION_H

#include "game.h"
#include "geometry.h"
#include "menu.h"
#include "sprite.h"

#define DEPTH_BUCKETS           256
#define MAX_SORTED_SPRITES      100

typedef struct
{
    u8          r, g, b;
    u8          code;               /* the GPU command byte on the PlayStation, probably */
} color_t;

#define SET_RGB(c, red, green, blue) \
    ((c).r = (red), (c).g = (green), (c).b = (blue))

/* A see-through sprite, kept back until all of them can be drawn in order of depth */
typedef struct sortedSprite_s
{
    struct sortedSprite_s *next;    /* 0x00 */
    sprite_t    *sprite;            /* 0x04 */
    MATRIX      matrix;             /* 0x08 */
} sortedSprite_t;                   /* 0x28 */

/* A driver in a network game */
typedef struct
{
    s8          character;          /* 0x00 -1 for none */
    char        name[19];           /* 0x01 */
} netDriver_t;                      /* 0x14 */

extern SVECTOR g_46cb10;                /* rotation of a new sprite */
extern VECTOR g_46cb18;                 /* position of a new sprite */
extern color_t g_46cb24;
extern u8 g_46cc50[8];
extern s32 g_46cc58[];
extern u8 g_46ccd4;                     /* calls of sub_409b00; it wraps, to seed rand again */
extern u16 g_46ccd8;                    /* buttons that sub_409bb0 returned last */
extern s32 g_46ccdc;                    /* and when */
extern u8 g_473584[4];                  /* controller of each team */
extern char *g_473588[4];               /* team names */
extern char *g_473598[8];               /* names of the computer's characters */
extern sortedSprite_t *g_8bf100[DEPTH_BUCKETS];     /* by the low byte of the depth */
extern sortedSprite_t g_8bf500[MAX_SORTED_SPRITES];
extern sortedSprite_t *g_8c04a0[DEPTH_BUCKETS];     /* by the third byte of the depth */
extern s32 g_8c08a0;                    /* entries of g_8bf500 in use */
extern s16 g_592b3e;                    /* number of drivers in g_592b55 */
extern netDriver_t g_592b55[];

/* The tournament menu */
extern textBox_t g_option_5176b8;
extern panel_t g_option_5176dc;
extern panel_t g_option_51771c;
extern panel_t g_option_51775c[6];
extern u8 g_option_5178f4;              /* state: sliding in, choosing, sliding out */
extern u8 g_option_5178f5;              /* the tournament selected */
extern u8 g_option_5178f7;              /* tween */

sprite_t *sub_408630(s16 id, VECTOR *pos, void *rotation, s16 width, s16 height, void *texture,
                     int a, int b, int c);              // 0x00408630
sprite_t *sub_4088b0(u16 index, s16 width, s16 height);
void sub_408a30(MATRIX *view);
void sub_408b20(sprite_t *sprite, MATRIX *view);
void sub_408ca0(sprite_t *sprite, VECTOR *pos);
void sub_408cc0(sprite_t *sprite, int mode);            // 0x00408cc0
void sub_408cd0(sprite_t *sprite, s16 id);              // 0x00408cd0
void sub_408e40(sprite_t *sprite, color_t *color);      // 0x00408e40
void sub_408e80(sprite_t *sprite, s16 width, s16 height);   // 0x00408e80
void sub_408f00(sprite_t *sprite);
void sub_408f10(sprite_t *sprite);
void sub_408f90(void);
void sub_409040(void);
void sub_409120(void);
void sub_409220(void);
void sub_409250(void);
void sub_409270(void);
void sub_409280(void);
void sub_4092e0(void);
void sub_409310(void);
void sub_409340(character_t *character);
s32 sub_409400(s32 force);
char *sub_4097e0(s32 player);
s8 sub_409870(s32 player);
void sub_4098f0(void);
s32 sub_409af0(s32 index);
int sub_409b00(void);                                   // 0x00409b00 random, 0 to 0x7fff
u8 sub_409b40(void);
u16 sub_409bb0(u16 buttons, s32 delay);
void sub_409c00(void);
s32 sub_409d80(void);
s32 sub_409ef0(void);
void sub_409f80(s32 enabled);

#endif
