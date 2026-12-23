/* listscreen.c -- a screen with a table of results */

#include "comm.h"
#include "particles.h"
#include "draw2d.h"
#include "game.h"
#include "listscreen.h"
#include "loader.h"
#include "menu.h"
#include "nameentry.h"
#include "panel.h"
#include "text.h"
#include "titlebar.h"
#include "tween.h"
#include "standings.h"

// FUNCTION: 0x0041e280
void sub_41e280(void)
{
    s32 i;

    sub_458410();
    sub_414f70();
    sub_4151b0(0);
    sub_4557c0(5, 3);
    sub_458210(&g_listscreen_51a284, TWEEN_SLOW_IN, 12, 0, -320, 0, 1);
    sub_458210(&g_listscreen_51a285, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    sub_458210(&g_listscreen_51a287, TWEEN_LINEAR, 1, 0, 0, 0, 1);
    sub_458210(&g_listscreen_51a288, TWEEN_LINEAR, 1, 0, 0, 0, 1);
    sub_40cd30(&g_listscreen_51a28c, &g_51763c, 1, 1, -128, 66, 128, 12);
    sub_40cd30(&g_listscreen_51a2b0, &g_517650, 1, 1, -128, 84, 128, 16);
    sub_40cd30(&g_listscreen_51a2d4, &g_51763c, 2, 0, -160, -70, 304, 12);
    for (i = 0; i < LIST_ROWS; i++)
    {
        sub_40cd30(&g_listscreen_51a2f8[i], &g_51763c, 0, 1, 8, i * 14 - 48, 32, 12);
        sub_40cd30(&g_listscreen_51a2f8[LIST_ROWS + i], &g_51763c, 0, 1, 40, i * 14 - 48, 64, 12);
        sub_40cd30(&g_listscreen_51a2f8[2 * LIST_ROWS + i], &g_51763c, 0, 1, 8, i * 14 - 48, 32,
                   12);
        sub_40cd30(&g_listscreen_51a2f8[3 * LIST_ROWS + i], &g_51763c, 0, 1, 40, i * 14 - 48, 64,
                   12);
        sub_40cd30(&g_listscreen_51a2f8[4 * LIST_ROWS + i], &g_51763c, 0, 1, 104, i * 14 - 48, 64,
                   12);
    }
    sub_4323f0(&g_listscreen_51a234, &g_51763c, 120, 88, 48, 24);
    if (!g_netActive)
        sub_432320(&g_listscreen_51a234, 0x40);
    g_listscreen_519b9c = 0;
    g_listscreen_51a27c = 0;
    g_listscreen_51a274 = 0;
    g_listscreen_51a278 = 1;
    g_listscreen_51a280 = g_levelData.images + g_levelData.groups->first[21];
    sub_423000(0);
    sub_45b890(g_listscreen_51a898);
    sub_415630(0x11);
}
