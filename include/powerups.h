/* powerups.h -- the "use power-ups?" screen */

#ifndef POWERUPS_H
#define POWERUPS_H

#include "gametype.h"
#include "raster.h"
#include "types.h"
#include "menu.h"

extern panel_t g_powerups_5176b8;       /* first answer */
extern panel_t g_powerups_5176f8;       /* second answer */
extern u8 g_517738;                 /* 0 entering, 1 choosing, 2 leaving */
extern u8 g_517739;                 /* slide animation handle */

void sub_43be70(void);
s32 sub_43bfa0(void);
s32 sub_43c100(void);

extern gameWidget_t g_5176b8;       /* first answer */
extern gameWidget_t g_5176f8;       /* second answer */

#endif
