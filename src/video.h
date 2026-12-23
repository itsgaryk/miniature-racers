#ifndef VIDEO_H
#define VIDEO_H

#include <windows.h>

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;

/* INTERIM SHARED TYPES: belong to the shared headers in include/. */
typedef struct Player {
    u8 pad0[0x372];
    u8 progress0;           /* 0x372: highest group reached in game mode 0 */
    u8 progress2;           /* 0x373: game mode 2 */
    u8 progress1;           /* 0x374: game mode 1 */
    u8 results[1];          /* 0x375: per race, 2 bits for each game mode */
} Player;

typedef struct PlayerSlot {
    Player player;
    u8 pad376[0x510 - 0x376];
} PlayerSlot;

typedef struct GameState {
    u8 pad0[0x6c];
    s8 gameMode;            /* 0x6C */
    s8 unk6D;
    s8 unk6E;
    u8 pad6F[0xcc - 0x6f];
    PlayerSlot players[8];  /* 0xCC */
    u8 pad294C[0x2974 - 0x294c];
    u8 group;               /* 0x2974 */
    u8 track;               /* 0x2975 */
    u8 unk2976;
    u8 playerIndex;         /* 0x2977 */
    u8 unk2978[8];
} GameState;

typedef struct Car {
    u8 character;           /* 0x00 */
    u8 pad1[0xe0 - 1];
} Car;

typedef struct Object {
    u8 pad0[0x48];
    s16 x;
    s16 y;                  /* 0x4A */
    s16 z;
    u8 pad4E[0x74 - 0x4e];
} Object;

extern GameState *g_473580;
extern Car g_519258[];
extern u16 g_519234;
extern u16 g_519b08;
extern Object g_4cdcb0[];
extern s32 g_516840;
/* END INTERIM SHARED TYPES */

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

/* One blink/talk cycle of a character portrait. */
typedef struct FaceCycle {
    u16 frames;
    u16 delay;              /* ticks per frame */
    u16 minPause;
    u16 maxPause;
} FaceCycle;

/* Animation of one character's portrait texture. */
typedef struct FaceAnim {
    FaceCycle cycle[2];     /* 0x00 */
    s16 state;              /* 0x10 */
    u16 pad12;
    u16 frame;              /* 0x14 */
    u16 timer;              /* 0x16 */
    s32 sprite;             /* 0x18: index into the sprite table */
    u32 offsets[1];         /* 0x1C: per frame, byte offset of the pixels from this field */
} FaceAnim;

/* A character portrait on screen. Entry 0 is unused. */
typedef struct Face {
    u8 pad0[8];
    s32 visible;            /* 0x08 */
    s32 unkC;               /* 0x0C */
    u8 pad10[8];
    s32 x;                  /* 0x18 */
    s32 y;                  /* 0x1C */
    u8 pad20[0x24];
    struct Image *image;    /* 0x44 */
    u16 baseImage;          /* 0x48 */
    u16 expression;         /* 0x4A */
    s32 mood;               /* 0x4C */
    s32 slide;              /* 0x50: 0 off, 1 in, 2 shown, 3 out */
    s32 slideOffset;        /* 0x54 */
    u16 bobStep;            /* 0x58 */
    u16 activeStep;         /* 0x5A */
} Face;

/* 8-byte entry of the sprite table. */
typedef struct Sprite {
    u32 page;               /* 0x00: low byte is the texture page */
    u8 x;
    u8 y;
    u8 w;
    u8 h;
} Sprite;

extern Face g_4d5340[];
extern FaceAnim **g_519238;
extern FaceAnim **g_51923c;
extern FaceAnim *g_594100[];
extern FaceAnim *g_594154[];
typedef struct TrackInfo {
    s32 unk0;
    u8 pad4[0x10];
} TrackInfo;

extern TrackInfo g_46c5f0[];
typedef struct Image {
    u8 data[8];
} Image;

extern Image *g_5171a0;
extern u16 g_474d48;
extern u16 g_474d4c;
extern u16 g_474d50;
extern u16 g_474d54;
extern s32 g_4739e0[];

extern Sprite *g_5934e4;
extern u8 *g_5930e4[];
extern u8 g_4cd880[256];    /* texture pages to upload again */

extern u8 g_473f88[];
extern s32 g_473f70[];
extern u8 g_473f90[];
extern s32 g_473fb0[];
extern u8 g_473fd0[];
extern u8 g_473fd8[];
extern u8 g_473ff8[];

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
extern s32 g_50d2a4;
extern s16 g_592e00;
extern u16 g_521132;
extern s32 g_592658;

int sub_404d20(int id);
u16 sub_445cc0(u8 character);
void sub_443170(s32 page);
int sub_444710(void);
int sub_409b00(void);

void sub_45bf30(FaceAnim *anim, int frame);
void sub_45bfd0(FaceAnim *anim);
void sub_45c1b0(u8 character);
void sub_45c200(u8 character);
void sub_45c300(void);
void sub_45c3b0(void);
void sub_45c520(void);
void sub_45c580(void);
void sub_45c5c0(void);
void sub_45c660(u16 face, u16 slot, int active);
void sub_45c780(u16 face);
int sub_45c840(int group);
int sub_45c870(int group, int track);
int sub_45c9c0(Player *player, int group, int track);
void sub_45ca40(Player *player, int group, int track, u8 result);

#endif
