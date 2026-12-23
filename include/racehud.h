/* racehud.h -- race display: clock digits, scores, energy bars, text and the list of icons */

#ifndef RACEHUD_H
#define RACEHUD_H

#include "car.h"
#include "draw2d.h"
#include "game.h"
#include "globals.h"
#include "overlay.h"
#include "raster.h"
#include "sound.h"

typedef struct
{
    s16 x;
    s16 y;
} iconPos_t;

#define ICON_BOX      0x4000    /* plain box: size and attr are held in the icon */
#define ICON_VISIBLE  0x8000

typedef struct icon_s
{
    union
    {
        image_t *gfx;
        struct
        {
            imageSize_t size;
            u16 attr;
        } box;
    } u;
    s16 x;
    s16 y;
    u16 flags;
    u16 unk_0a;
    struct icon_s *next;
} icon_t;

#define ICON_COUNT 100


extern char g_46e4d0[];             /* glyph widths, indexed from the start of the font */
extern int g_473560[8];             /* base of each clock digit, most significant first */
extern int g_4734dc;                /* screen height */

extern icon_t g_4d0a00[ICON_COUNT];
extern icon_t *g_50d60c;  /* free icons */
extern icon_t *g_50d610;  /* icons in use */
extern icon_t *g_50d6bc[8];  /* score pips / ranking icons */
extern icon_t *g_50d7bc;  /* "this is you" ranking marker */
extern icon_t *g_543970[60];          /* glyph icons */
extern int g_592df8;                /* the local player's car */

void sub_4269c0(s32 colour_a, s32 colour_b, icon_t *icon, s16 unk);
void sub_426a60(s32 pip, s16 side, s32 down);

void sub_41fe20(s32 ticks);
void sub_420410(s32 pip, s32 side, s32 state);
void sub_420230(void);
void sub_420600(void);
void sub_4207f0(car_t *car);
void sub_420a80(car_t *car, s32 value);
void sub_420a40(s32 player, s32 length, s32 value, s32 style);
void sub_420ad0(char *text, s32 x, s32 y, s32 unk);
icon_t *sub_420cd0(s32 frame, iconPos_t *pos, s16 flags);
void sub_420e40(icon_t *icon, s32 x, s32 y);
void sub_420eb0(icon_t *icon);

#endif
