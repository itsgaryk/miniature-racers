/* postrace.h -- setting up the screens after a race */

#ifndef POSTRACE_H
#define POSTRACE_H

#include "netgame.h"
#include "text.h"
#include "table.h"
#include "menu.h"
#include "menumodel.h"
#include "option.h"
#include "loader.h"
#include "standings.h"

extern s16 g_46da50[8];
extern s16 g_46da60[8];
extern s16 g_46da70[8][3];
extern s16 g_46daa0[8][3];
extern s32 g_592e1c;

/* Functions of other units */
void sub_4085f0(void);
void sub_41b780(void);

s16 sub_4166d0(s16 *out);
void sub_417100(s32 set);
void sub_417190(void);
image_t *sub_417220(void);
void sub_417240(void);
void sub_416780(void);

#endif
