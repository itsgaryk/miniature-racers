/* loader.h -- loading track and image data */

#ifndef LOADER_H
#define LOADER_H

#include "raster.h"
#include "draw2d.h"

extern s32 g_5930e0;                    /* number of the loaded track */
extern u8 *g_5930e4[256];               /* texture pages, 256 x 256 */
extern model_t *g_5934e8[];             /* by object_t.model; 0 if not loaded */
extern s16 g_539d80[];                  /* car of each player */
extern u8 *g_5940e8;                    /* palette: blue, green, red, unused */

void sub_414c80(void);
s32 sub_414ca0(void);
void sub_414de0(void);
s32 sub_414e60(s32 *result);
void sub_414f70(void);
void sub_4151b0(s32 a);
void sub_415230(image_t *sprites, s16 a);
void sub_415280(char *title, char *subtitle);
void sub_415400(void);
void sub_415420(void);
void sub_415460(void);
void sub_415630(s32 arg);
void sub_415640(void);
void sub_415670(s32 sound, s32 arg);
void sub_415a60(s32 arg);
void sub_415af0(s32 a);
void sub_415ef0(void);
s32 sub_416030(s32 *time, s32 *target);
void sub_4160b0(void);

void sub_414c20(void);
void sub_414cc0(void);
s32 sub_414d90(s32 arg);
void sub_415440(void);
void sub_415480(void);

void sub_414f50(void);
void sub_413eb0(void);
void sub_413f10(s32 *textures, s32 *unk);
void sub_413f50(s32 car);
void sub_413f60(void);
void sub_414630(s32 car, s32 controller);
void sub_4148f0(s32 player, s32 unk);
void sub_414980(void);

#endif
