/* directx.h -- the drawing, sound and input functions that the rest of the game calls */

#ifndef DIRECTX_H
#define DIRECTX_H

#include "draw2d.h"
#include "raster.h"

extern s32 g_4734c8;                    /* not 0: Direct3D draws, not the software renderer */

s32 sub_440a70(void);
s32 sub_440ea0(void);
s32 sub_4410a0(void);
void sub_4419b0(void);
void sub_441a80(void);
s32 sub_441dc0(void);
s32 sub_441f60(void);
s32 sub_441fa0(void);
s32 sub_441fe0(void);
s32 sub_442230(void);
s32 sub_442340(s32 red, s32 green, s32 blue);
s32 sub_4423d0(void);
s32 sub_442720(void);
void sub_4429f0(s32 depth);
void sub_442a20(void);
void sub_442a50(void);
void sub_442aa0(void);
s32 sub_442ae0(s32 width, s32 height);
s32 sub_442c10(void);
s32 sub_442d60(void);
void sub_442e50(void);
s32 sub_442fa0(s32 page);
s32 sub_443170(s32 page);
void sub_443370(void);
s32 sub_443440(void);
s32 sub_443490(void);
void sub_443530(void);
void sub_443590(poly_t *poly, screenVertex_t *vertices, s32 *colours);
void sub_443cf0(image_t *image, s16 x, s16 y, s32 doubled, s32 z, s32 *colours);
s32 sub_443f40(void);
void sub_444110(void);
void sub_444190(s32 arg);
void sub_444320(s32 sample, s32 handle, s32 pitch, s32 volume, s32 flags);
void sub_444450(s32 sample, s32 handle);
void sub_444490(s32 sample, s32 handle, s32 volume);
void sub_4444f0(s32 sample, s32 handle, s32 pitch);
void sub_444570(s32 **samples, s32 *sizes);
void sub_444640(s32 player, s32 car);
int sub_444710(void);

#endif
