#ifndef VIDEO_H
#define VIDEO_H

#include <windows.h>
#include "types_media.h"

/* smackw32.dll */
typedef struct SmackTag {
    u32 Version;
    u32 Width;
    u32 Height;
    u32 Frames;             /* 0x0C */
    u8 pad10[0x68 - 0x10];
    u32 NewPalette;         /* 0x68 */
    u8 Palette[772];        /* 0x6C */
    u32 PalType;            /* 0x370 */
    u32 FrameNum;           /* 0x374 */
} Smack;

__declspec(dllimport) Smack * __stdcall SmackOpen(const char *name, u32 flags, u32 extrabuf);
__declspec(dllimport) void __stdcall SmackClose(Smack *smk);
__declspec(dllimport) u32 __stdcall SmackDoFrame(Smack *smk);
__declspec(dllimport) void __stdcall SmackNextFrame(Smack *smk);
__declspec(dllimport) u32 __stdcall SmackWait(Smack *smk);
__declspec(dllimport) void __stdcall SmackGoto(Smack *smk, u32 frame);
__declspec(dllimport) void __stdcall SmackToBuffer(Smack *smk, u32 left, u32 top, u32 pitch,
                                                   u32 destheight, void *buf, u32 flags);
__declspec(dllimport) void __stdcall SmackSoundCheck(void);
__declspec(dllimport) u8 __stdcall SmackSoundUseDirectSound(void *directSound);

typedef struct Sprite {
    u32 page;               /* 0x00: low byte is the texture page */
    u8 x;
    u8 y;
    u8 w;
    u8 h;
} Sprite;

extern Smack *g_475468;
extern s32 g_47546c;        /* a stream is open */
extern s32 g_475470;
extern s32 g_475474;        /* texture page the stream decodes into, -1 none */
extern char *g_475478[];
extern s32 g_47563c;
extern s32 g_4cd874;        /* Smacker sound through DirectSound */
extern s32 g_4cd878;        /* the phrase has reached its last frame */
extern s32 g_4cd87c;        /* frame to stop at */
extern s32 g_4cd980;
extern s32 g_4734c8;
extern u32 *g_5940e8;
extern s32 g_592658;

void sub_443170(s32 page);

s32 sub_45ccc0(void);
u32 sub_45ccd0(void);
void sub_45cce0(void);
int sub_45cd10(void);
void sub_45d000(s32 *phrase);
s32 sub_45d050(void);
int sub_45d060(void *directSound);

#endif
