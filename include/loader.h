/* loader.h */

#ifndef LOADER_H
#define LOADER_H

#include "types.h"

/* A loaded track or front end. Not finished: only what the drawing code shows. */
typedef struct
{
    s32 unk_0;                      /* 0x0 */
    u8 *pages[256];                 /* 0x4 texture pages, 256 x 256 */
    u8 unk_404[0xc04];              /* 0x404 */
    struct tagRGBQUAD *palette;     /* 0x1008 */
} level_t;

void sub_4133e0(char **data, int *size);
int sub_4133f0(void *path, int a);
void sub_4135d0(int a);

#endif
