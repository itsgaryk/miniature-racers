/* nethost.h -- the menu for starting or joining a network game */

#ifndef NETHOST_H
#define NETHOST_H

#include "types.h"
#include "menu.h"

extern panel_t g_nethost_5176b8;
extern panel_t g_nethost_5176f8;
extern u8 g_nethost_517738; /* menu state */
extern u8 g_nethost_517739; /* tween */

void sub_41d690(void);
s32 sub_41d750(void);
s32 sub_41da20(void);

#endif
