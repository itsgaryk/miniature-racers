/* trackcol.h -- preparing models and their collision outlines */

#ifndef TRACKCOL_H
#define TRACKCOL_H

#include "raster.h"

void sub_404580(model_t *model);        /* turns the offsets of an OBJT chunk into pointers */
void sub_404610(s32 model);             /* number of a model in the level */
#include "types.h"

void sub_403790(s32 arg);
void sub_4043a0(void);
void sub_4045c0(void);

#endif
