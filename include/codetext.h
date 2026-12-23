/* codetext.h -- encoding numbers as text */

#ifndef CODETEXT_H
#define CODETEXT_H

#include "types.h"

extern char g_4cd2b8[50];
extern u8 g_4cd2f0[]; /* the group being converted, from [1] */

void sub_452800(u8 *data, u16 length, char *out);

#endif
