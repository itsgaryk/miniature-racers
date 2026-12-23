/* powerups.h -- the "use power-ups?" screen */

#ifndef POWERUPS_H
#define POWERUPS_H

#include "types.h"
#include "raster.h"
#include "gametype.h"

extern rasterWidget_t g_517650;     /* roles of these widgets are not established */
extern rasterWidget_t g_517694;     /* the question */
extern gameWidget_t g_51763c;
extern gameWidget_t g_5176b8;       /* first answer */
extern gameWidget_t g_5176f8;       /* second answer */
extern u8 g_517738;                 /* 0 entering, 1 choosing, 2 leaving */
extern u8 g_517739;                 /* slide animation handle */

void sub_43be70(void);
s32 sub_43bfa0(void);
s32 sub_43c100(void);

#endif
