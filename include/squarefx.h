/* squarefx.h -- textured squares that fade out */

#ifndef SQUAREFX_H
#define SQUAREFX_H

#include "geometry.h"
#include "raster.h"

#define MAX_SQUARES 50

extern SVECTOR g_470af8;
extern placedQuad_t g_4d3720[MAX_SQUARES];
extern placedQuad_t *g_516870; /* in use */
extern placedQuad_t *g_516874; /* free */
extern s32 g_58f86c;
extern shadow_t g_58f870;
extern model_t *g_594d48;

void sub_43f780(void);
placedQuad_t *sub_43f800(void);
void sub_43f830(SVECTOR *pos, sheet_t *sheet, u16 unused);
void sub_43f8a0(void);
void sub_43f8c0(placedQuad_t *square);
void sub_43fa70(MATRIX *matrix);

#endif
