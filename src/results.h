#ifndef RESULTS_H
#define RESULTS_H

#include "types_media.h"

extern u8 g_473f88[];
extern s32 g_473f70[];
extern u8 g_473f90[];
extern s32 g_473fb0[];
extern u8 g_473fd0[];
extern u8 g_473fd8[];
extern u8 g_473ff8[];

typedef struct TrackInfo {
    s32 unk0;
    u8 pad4[0x10];
} TrackInfo;

extern TrackInfo g_46c5f0[];

int sub_404d20(int id);

int sub_45c840(int group);
int sub_45c870(int group, int track);
int sub_45c8b0(void);
s32 sub_45c990(int group);
int sub_45c9c0(Player *player, int group, int track);
void sub_45ca40(Player *player, int group, int track, u8 result);
void sub_45cad0(Player *player);
int sub_45cbe0(Player *player);
s32 sub_45cc20(int group, int track);
void sub_45cc50(void);
int sub_45ccb0(int i);

#endif
