/* standings.h -- between races: standings, the knockout bracket, the announcer and the layout of
 * the results screens (0x00414c80) */

#ifndef STANDINGS_H
#define STANDINGS_H

#include "geometry.h"
#include "menu.h"

#define STANDINGS_ENTRIES   64      /* entries of gameState_t.players that are copied (BUG) */
#define RING_POINTS         64

/* The race settings that the results screens change and put back */
typedef struct
{
    s32         unk_0[3];           /* 0x00 g_race.unk_3d0, unk_3d8, unk_3e0 */
    s32         unk_c[3];           /* 0x0c g_race.unk_3d4, unk_3dc, unk_3e4 */
    s16         unk_18[3][3];       /* 0x18 g_race.unk_3e8 */
    SVECTOR     unk_2a;             /* 0x2a g_race.unk_3fa */
} raceSettings_t;                   /* 0x34 */

/* A pair of objects on a results screen */
typedef struct
{
    s32         object;             /* 0x0 index into g_4cdcf8 */
    s32         unk_4;              /* 0x4 */
} objectSlot_t;                     /* 0x8 */

/* Everything about the screen is in one block: the whole of it is kept in g_spritePool while the
   next race is set up. */
typedef struct
{
    MATRIX      matrix;             /* 0x0000 of the camera */
    u8          unk_20[4];          /* 0x0020 */
    u16         frame;              /* 0x0024 0 to 15 */
    raceSettings_t settings;        /* 0x0028 */
    u8          unk_5c[0x78];       /* 0x005c */
    image_t     *background;        /* 0x00d4 */
    u8          unk_d8[0xbc];       /* 0x00d8 */
    panel_t     unk_194;            /* 0x0194 */
    panel_t     unk_1d4;            /* 0x01d4 */
    u8          unk_214[0x48];      /* 0x0214 */
    textBox_t   unk_25c;            /* 0x025c */
    textBox_t   unk_280;            /* 0x0280 */
    textBox_t   unk_2a4;            /* 0x02a4 */
    textBox_t   unk_2c8;            /* 0x02c8 */
    textBox_t   boxes[24];          /* 0x02ec three columns of eight, or the lines of a screen */
    image_t     *faces;             /* 0x064c the announcer */
    image_t     *unk_650;           /* 0x0650 */
    u16         face;               /* 0x0654 the announcer's reaction */
    u8          unk_656;            /* 0x0656 */
    objectSlot_t objects[2];        /* 0x0658 */
    s16         unk_668;            /* 0x0668 */
    s32         delay;              /* 0x066c frames until the announcer speaks, -1 never */
    u8          unk_670[0x28];      /* 0x0670 */
    s8          unk_698;            /* 0x0698 what the announcer is saying */
    u8          unk_699[3];         /* 0x0699 */
    s32         points[8];          /* 0x069c championship points to award */
    union
    {
        SVECTOR     ring[RING_POINTS];
        struct
        {
            textBox_t box;          /* 0x00 */
            u8      unk_24[0x25];   /* 0x24 */
            u8      unk_49;         /* 0x49 */
            u8      unk_4a[0x1e];   /* 0x4a */
            s32     players[4];     /* 0x68 the objects for each player */
            s32     unk_78;         /* 0x78 */
            s32     unk_7c;         /* 0x7c */
        } other;                    /* another screen's use of the same memory */
    } u;                            /* 0x06bc */
    u8          unk_8bc[0x22c];     /* 0x08bc */
    s8          unk_ae8;            /* 0x0ae8 */
    u8          unk_ae9[2];         /* 0x0ae9 */
    u8          unk_aeb;            /* 0x0aeb */
    u16         unk_aec;            /* 0x0aec */
    u8          unk_aee[0x82a];     /* 0x0aee */
    u8          unk_1318;           /* 0x1318 passed to sub_45b890 */
    u8          unk_1319[0x747];    /* 0x1319 */
    s8          unk_1a60;           /* 0x1a60 passed to sub_45b6c0 */
    u8          unk_1a61[3];        /* 0x1a61 */
    image_t     *faceImage;         /* 0x1a64 */
    u8          unk_1a68[5];        /* 0x1a68 */
    u8          tweenLeft;          /* 0x1a6d */
    u8          tweenRight;         /* 0x1a6e */
    u8          tweenTitle;         /* 0x1a6f */
    u8          unk_1a70[0x20];     /* 0x1a70 */
    u16         unk_1a90;           /* 0x1a90 */
    u8          unk_1a92;           /* 0x1a92 */
    u8          unk_1a93;           /* 0x1a93 */
    u8          unk_1a94;           /* 0x1a94 */
    u8          step;               /* 0x1a95 */
    u8          nextStep;           /* 0x1a96 */
    u8          unk_1a97;           /* 0x1a97 */
} standings_t;                      /* 0x1a98 */

extern s32 g_46da48;                            // 0x0046da48 meaning unknown
extern u8 g_474210[];                           // 0x00474210
extern s32 g_519b6c;                            // 0x00519b6c music playing
extern s32 g_519b70;                            // 0x00519b70 music wanted
extern s32 g_519b74;                            // 0x00519b74 frames until the music restarts
extern standings_t g_standings;                 // 0x00519b78
extern s8 g_51b610;                             // 0x0051b610
extern s32 g_51b614;                            // 0x0051b614 the screen's graphics are set up
extern s32 g_51b61c;                            // 0x0051b61c the announcer is speaking
extern u8 g_592e24;                             // 0x00592e24
extern u8 g_592e25;                             // 0x00592e25

void sub_414c80(void);
s32 sub_414ca0(void);
void sub_414cc0(void);
void sub_414d90(s32 sound);
void sub_414de0(void);
s32 sub_414e60(s32 *place);
void sub_414f50(void);
void sub_414f70(void);
void sub_414fa0(void);
void sub_415040(void);
void sub_4151b0(s32 unused);
void sub_415230(image_t *image, s16 unused);
void sub_415280(char *title, s32 buttons);
void sub_415400(void);
void sub_415420(void);
void sub_415440(void);
void sub_415460(void);
void sub_415480(void);
void sub_415630(s32 music);
void sub_415640(void);
void sub_415670(s32 music, s32 delay);
void sub_415690(void);
s32 sub_4156c0(void);
s32 sub_415980(void);
void sub_415a60(s32 state);
void sub_415aa0(s32 state);
void sub_415af0(s32 advance);
s32 sub_415e10(s32 entry);
s32 sub_415e80(s32 team);
void sub_415ef0(void);
s32 sub_416030(s32 *best, s32 *time);
void sub_4160b0(void);
void sub_416100(void);
void sub_416240(void);
void sub_4162e0(void);
void sub_416350(void);
void sub_4163b0(void);
s32 sub_416430(void);
s32 sub_416480(void);
s32 sub_4164a0(void);
void sub_4165e0(void);

#endif
