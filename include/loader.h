/* loader.h -- loading track and image data */

#ifndef LOADER_H
#define LOADER_H

#include "raster.h"

/* A loaded track or front end. The game keeps one at 0x005930e0, whose members the variables
   below name directly. Not finished: only what the drawing code shows. */
typedef struct
{
    s32 unk_0;                      /* 0x0 */
    u8 *pages[256];                 /* 0x4 texture pages, 256 x 256 */
    u8 unk_404[0xc04];              /* 0x404 */
    struct tagRGBQUAD *palette;     /* 0x1008 */
} level_t;

extern s32 g_5930e0;                    /* number of the loaded track */
extern u8 *g_5930e4[256];               /* texture pages, 256 x 256 */
extern model_t *g_5934e8[];             /* by object_t.model; 0 if not loaded */
extern u8 *g_5940e8;                    /* palette: blue, green, red, unused */
extern s32 g_5940ec;

void sub_4133e0(char **data, int *size);
int sub_4133f0(char *path, char *drive);
void sub_4135d0(int a);
void sub_413710(s32 arg);
void sub_413840(void);
void sub_413e70(void);
void sub_414c20(void);

#endif
