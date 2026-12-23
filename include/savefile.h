/* savefile.h -- save files; the globals describe the screen and the current mode */

#ifndef SAVEFILE_H
#define SAVEFILE_H

#include "geometry.h"
#include "types.h"

#define CARD_FILES      15      /* most files on one card */

typedef struct
{
    u16         count;                      /* 0x00 */
    char        names[CARD_FILES][22];      /* 0x02 */
} cardDirectory_t;                          /* 0x14c */

extern s32 g_4734d4;
extern s32 g_4734dc;                            /* screen height */

s32 sub_446cc0(s32 port, s32 slot, s32 flags, cardDirectory_t *directory);
s32 sub_446d30(u16 port, u16 slot);
void sub_446d60(void);
s32 sub_446d80(char *file, s32 port, s32 slot, void *data, s32 size, char *title, void *icon);
s32 sub_447000(char *file, s32 port, s32 slot, void *src, s32 size, void *dst);
void sub_4471b0(char *file, s32 port, s32 slot);
s32 sub_4472d0(char *file, s32 port, s32 slot);
s32 sub_447c50(void);
void sub_4488f0(void);

#endif
