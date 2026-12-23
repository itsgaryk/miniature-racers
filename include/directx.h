/* directx.h -- DirectX unit */

#ifndef DIRECTX_H
#define DIRECTX_H

#include "types.h"
#include "draw2d.h"
#include "raster.h"

extern s32 g_4734c8;                    /* not 0: Direct3D draws, not the software renderer */

void sub_443590(poly_t *poly, screenVertex_t *vertices, s32 *colours);
void sub_443cf0(image_t *image, s16 x, s16 y, s32 scale, s32 depth, s32 *colours);

void sub_442a50(void);
void sub_442aa0(void);

#endif
