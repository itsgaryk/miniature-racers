/* view.h -- sheets, the flat pieces that a track is built from: set-up and drawing */

#ifndef VIEW_H
#define VIEW_H

#include "racecamera.h"
#include "raster.h"
#include "lapmenu.h"
#include "overlay.h"
#include "race.h"
#include "trackcol.h"
#include "geometry.h"
#include "sheet.h"
#include "types.h"
#include "car.h"
#include "gamemath.h"

void InitSheet(sheet_t *sheet);                     // 0x00455a30
void sub_455dc0(sheet_t *sheet);
s32 sub_455e10(sheet_t *sheet);
void sub_455f70(sheet_t *sheet);
void MoveSheets(void);                              // 0x004560f0
void sub_456120(MATRIX *view);
void SortSheets(void);                              // 0x004561a0
s32 GetSheetDepth(sheet_t *sheet);                  // 0x00456270
s32 GetSlope(point_t *a, point_t *b);               // 0x00456420
void sub_456450(void);
void sub_4564e0(camera_t *camera);
void DrawSheet(point_t *points, s32 count, sheet_t *sheet);     // 0x004566b0
s32 sub_456fc0(SVECTOR *corners);
void sub_457030(SVECTOR *corners, s32 sprite, s32 size, s32 *shades);
void sub_4585e0(carReport_t *follow);

extern s32 g_473258;                                /* offset of the animated tile's picture */
extern s32 g_47325c;
extern s32 g_473260;
extern s32 g_473264;
extern s32 g_473268;
extern s32 g_47326c;
extern s32 g_473270;
extern s32 g_473274;
extern s32 g_473278;
extern s32 g_47327c;
extern s32 g_473280;
extern SVECTOR g_tileCorners[4];                    // 0x004cd340
extern point_t *g_leftEdge[10];                     // 0x004cd388
extern point_t *g_rightEdge[10];                    // 0x004cd3b0
extern s32 g_isCorner[10];                          // 0x004cd3d8
extern s32 g_543ad8;                                /* counts calls of DrawSheet */
void MoveSheets(void);
void SortSheets(void);

#endif
