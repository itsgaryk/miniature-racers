/* loader.h -- loading track and image data */

#ifndef LOADER_H
#define LOADER_H

#include "types.h"
#include "sprite.h"
#include "geometry.h"
#include "draw2d.h"
#include "raster.h"

extern s32 g_5930e0;                    /* number of the loaded track */
extern u8 *g_5930e4[256];               /* texture pages, 256 x 256 */
extern model_t *g_5934e8[];             /* by object_t.model; 0 if not loaded */
extern u8 *g_5940e8;                    /* palette: blue, green, red, unused */

void sub_413eb0(void);
void sub_413f10(s32 *textures, s32 *unk);
void sub_413f50(s32 car);
void sub_413f60(void);
void sub_414630(s32 car, s32 controller);
void sub_4148f0(s32 player, s32 unk);
void sub_414980(void);
void sub_414c20(void);
extern s16 g_539d80[];              /* car of each player */
s32 sub_4133f0(s32 unk, char *path);

#endif
