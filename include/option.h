/* option.h -- prototypes and globals of the option unit (0x004088b0) */

#ifndef OPTION_H
#define OPTION_H

#include "game.h"
#include "geometry.h"
#include "sprite.h"

typedef struct
{
    u8          r, g, b;
    u8          code;               /* the GPU command byte on the PlayStation, probably */
} color_t;

#define SET_RGB(c, red, green, blue) \
    ((c).r = (red), (c).g = (green), (c).b = (blue))

sprite_t *sub_408630(s16 id, VECTOR *pos, SVECTOR *rotation, s16 width, s16 height, color_t *color,
                     s16 unk_6c, s16 visible, s32 unused);   // 0x00408630
void sub_408ca0(sprite_t *sprite, VECTOR *pos);           // 0x00408ca0
void sub_408a30(MATRIX *view);
void sub_408cc0(sprite_t *sprite, int mode);            // 0x00408cc0
void sub_408cd0(sprite_t *sprite, s16 id);              // 0x00408cd0
void sub_408e40(sprite_t *sprite, color_t *color);      // 0x00408e40
void sub_408e80(sprite_t *sprite, s16 width, s16 height);   // 0x00408e80
void sub_408f00(sprite_t *sprite);
void sub_409340(character_t *character);
s8 sub_409870(s32 player);
int sub_409b00(void);                                   // 0x00409b00 random, 0 to 0x7fff

void sub_408f90(void);
u16 sub_409bb0(u16 buttons, s32 delay);

char *sub_4097e0(s32 slot); /* player name */

void sub_4098f0(void);

char *sub_409af0(s32 car);
s32 sub_409b40(void);

#endif
