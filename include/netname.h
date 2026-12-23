/* netname.h -- the connection menu of a network game */

#ifndef NETNAME_H
#define NETNAME_H

#include "menu.h"
#include "text.h"

extern char g_475668[]; /* the name entered last */
extern textBox_t g_netname_5176b8;
extern panel_t g_netname_5176dc; /* YES and NO */
extern panel_t g_netname_51771c;
extern panel_t g_netname_51775c; /* TCP/IP and IPX */
extern panel_t g_netname_51779c;
extern s16 g_netname_5177dc; /* menu state */
extern s16 g_netname_5177de; /* connection chosen */
extern u8 g_netname_5177e0;  /* tween */

s32 sub_45d210(void);
s32 sub_45d790(void);

#endif
