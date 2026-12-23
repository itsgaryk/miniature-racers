/* raster.h -- drawing unit */

#ifndef RASTER_H
#define RASTER_H

#include "types.h"
#include "draw2d.h"

typedef struct rasterWidget_t rasterWidget_t;       /* layout belongs to this unit */

void sub_40c110(image_t *spr, s16 x, s16 y, s32 z);
void sub_40c4e0(image_t *spr, s16 x, s16 y, s32 z);
void sub_40cca0(rasterWidget_t *w, s16 offset, s32 flags);
void sub_40cd30(rasterWidget_t *w, rasterWidget_t *style, s32 a, s32 b, s32 x, s32 y,
                s32 width, s32 height);
void sub_40cda0(const char *text, rasterWidget_t *w, s32 flags);

#endif
