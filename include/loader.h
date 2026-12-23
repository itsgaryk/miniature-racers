/* loader.h -- loading track and image data */

#ifndef LOADER_H
#define LOADER_H

#include "raster.h"

extern s32 g_5930e0;                    /* number of the loaded track */
extern u8 *g_5930e4[256];               /* texture pages, 256 x 256 */
extern model_t *g_5934e8[];             /* by object_t.model; 0 if not loaded */
extern s16 g_539d80[];                  /* car of each player */
extern u8 *g_5940e8;                    /* palette: blue, green, red, unused */

#endif
