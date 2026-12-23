/* video.h -- character portraits, race tables and Smacker playback */

#ifndef VIDEO_H
#define VIDEO_H

#include <windows.h>

#include "game.h"

/* smackw32.dll, which the game imports by ordinal */
typedef struct SmackTag
{
    u32         Version;            /* 0x000 */
    u32         Width;              /* 0x004 */
    u32         Height;             /* 0x008 */
    u32         Frames;             /* 0x00c */
    u8          unk_10[0x58];       /* 0x010 */
    u32         NewPalette;         /* 0x068 */
    u8          Palette[772];       /* 0x06c */
    u32         PalType;            /* 0x370 */
    u32         FrameNum;           /* 0x374 */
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

/* One blink or talk cycle of a character portrait */
typedef struct
{
    u16         frames;             /* 0x0 */
    u16         delay;              /* 0x2 ticks per frame */
    u16         minPause;           /* 0x4 */
    u16         maxPause;           /* 0x6 */
} faceCycle_t;                      /* 0x8 */

/* Animation of one character's portrait texture */
typedef struct
{
    faceCycle_t cycle[2];           /* 0x00 */
    s16         state;              /* 0x10 */
    u16         unk_12;             /* 0x12 */
    u16         frame;              /* 0x14 */
    u16         timer;              /* 0x16 */
    s32         sprite;             /* 0x18 index into the rectangle table */
    u32         offsets[1];         /* 0x1c per frame, byte offset of the pixels from here */
} faceAnim_t;

typedef struct
{
    u8          unk_0[8];
} faceImage_t;                      /* 0x8 */

/* A character portrait on screen. Entry 0 is unused. */
typedef struct
{
    u8          unk_0[8];           /* 0x00 */
    s32         visible;            /* 0x08 */
    s32         unk_c;              /* 0x0c */
    u8          unk_10[8];          /* 0x10 */
    s32         x;                  /* 0x18 */
    s32         y;                  /* 0x1c */
    u8          unk_20[0x24];       /* 0x20 */
    faceImage_t *image;             /* 0x44 */
    u16         baseImage;          /* 0x48 */
    u16         expression;         /* 0x4a */
    s32         mood;               /* 0x4c */
    s32         slide;              /* 0x50 0 off, 1 sliding in, 2 shown, 3 sliding out */
    s32         slideOffset;        /* 0x54 */
    u16         bobStep;            /* 0x58 */
    u16         activeStep;         /* 0x5a */
} face_t;                           /* 0x5c */

/* A rectangle of a texture page */
typedef struct
{
    u32         page;               /* 0x0 the low byte is the page */
    u8          x;                  /* 0x4 */
    u8          y;                  /* 0x5 */
    u8          w;                  /* 0x6 */
    u8          h;                  /* 0x7 */
} texRect_t;                        /* 0x8 */

typedef struct
{
    u8          character;          /* 0x00 */
    u8          unk_1[0xdf];        /* 0x01 */
} entrant_t;                        /* 0xe0 */

typedef struct
{
    u8          unk_0[0x48];        /* 0x00 */
    s16         x;                  /* 0x48 */
    s16         y;                  /* 0x4a */
    s16         z;                  /* 0x4c */
    u8          unk_4e[0x26];       /* 0x4e */
} unk4cdcb0_t;                      /* 0x74 */

typedef struct
{
    s32         unk_0;              /* 0x0 */
    u8          unk_4[0x10];        /* 0x4 */
} trackInfo_t;                      /* 0x14 */

typedef struct
{
    u8          unk_0[0x2c];        /* 0x00 */
    s32         unk_2c;             /* 0x2c rectangle of a stream's screen */
    u8          unk_30[0x2c];       /* 0x30 */
    s32         unk_5c;             /* 0x5c */
} unk5940fc_t;

void sub_45bee0(u32 *out);
void sub_45bf30(faceAnim_t *anim, int frame);
void sub_45bfd0(faceAnim_t *anim);
void sub_45c1b0(u8 character);
void sub_45c200(u8 character);
void sub_45c250(u16 current);
void sub_45c300(void);
void sub_45c3b0(void);
void sub_45c520(void);
void sub_45c580(void);
void sub_45c5c0(void);
void sub_45c5f0(void);
void sub_45c610(void);
void sub_45c630(void);
void sub_45c660(u16 face, u16 slot, int active);
void sub_45c720(u16 current);
void sub_45c780(u16 face);
void sub_45c7d0(u16 car);
void sub_45c800(void);
int sub_45c840(int group);
int sub_45c870(int group, int track);
int sub_45c8b0(void);
s32 sub_45c990(int group);
int sub_45c9c0(character_t *player, int group, int track);
void sub_45ca40(character_t *player, int group, int track, u8 result);
void sub_45cad0(character_t *player);
int sub_45cbe0(character_t *player);
s32 sub_45cc20(int group, int track);
void sub_45cc50(void);
int sub_45ccb0(int i);
s32 sub_45ccc0(void);
u32 sub_45ccd0(void);
void sub_45cce0(void);
int sub_45cd10(void);
void sub_45ce60(int stream);
void sub_45d000(s32 *phrase);
s32 sub_45d050(void);
int sub_45d060(void *directSound);
void sub_45d090(void);

/* Functions of other units, to move to their owners' headers */
int sub_404d20(int id);
void sub_4133f0(char *tunePath, char *streamPath);
void sub_40cd30(u8 *a, u8 *b, int c, int d, int x, int y, int w, int h);
void sub_41d3b0(int a, int b);
void sub_431c70(void);
void sub_432320(u8 *item, u8 shade);
void sub_4323f0(u8 *item, u8 *style, int x, int y, int w, int h);
void sub_43c700(int x, int y);
void sub_443170(s32 page);
int sub_444710(void);
u16 sub_445cc0(u8 character);
void sub_455190(const char *title, int a, int b);
void sub_4557c0(int a, int b);
void sub_458210(u8 *a, int b, int c, int d, int e, int f, int g);
int sub_409b00(void);

extern trackInfo_t g_46c5f0[];
extern s32 g_4734c8;
extern s32 g_4739e0[];
extern u8 g_473f88[];
extern s32 g_473f70[];
extern u8 g_473f90[];
extern s32 g_473fb0[];
extern u8 g_473fd0[];
extern u8 g_473fd8[];
extern u8 g_473ff8[];
extern u16 g_474d48;
extern u16 g_474d4c;
extern u16 g_474d50;
extern u16 g_474d54;
extern Smack *g_475468;
extern s32 g_47546c;                /* a stream is open */
extern s32 g_475470;
extern s32 g_475474;                /* texture page the stream decodes into, -1 for none */
extern char *g_475478[0x71];       /* Smacker file names */
extern s32 g_47563c;
extern s32 g_4cd870;
extern s32 g_4cd874;                /* Smacker sound goes through DirectSound */
extern s32 g_4cd878;                /* the phrase has reached its last frame */
extern s32 g_4cd87c;                /* frame to stop at */
extern u8 g_4cd880[256];            /* texture pages to upload again */
extern face_t g_4d5340[];
extern unk4cdcb0_t g_4cdcb0[];
extern s32 g_50d2a4;
extern s32 g_516840;
extern faceImage_t *g_5171a0;
extern u8 g_51763c[];
extern u8 g_517650[];
extern u8 g_517694[];
extern u8 g_5176b8[];
extern u8 g_5176dc[];
extern u8 g_51771c[];
extern u8 g_51775c[];
extern u8 g_51779c[];
extern u16 g_5177dc;
extern u16 g_5177de;                /* choice on the network screen */
extern u8 g_5177e0[];
extern faceAnim_t **g_519238;
extern faceAnim_t **g_51923c;
extern entrant_t g_519258[];
extern u16 g_519234;                /* current entrant */
extern u16 g_519b08;                /* number of entrants */
extern u16 g_521132;
extern u8 *g_5930e4[];
extern texRect_t *g_5934e4;
extern u32 *g_5940e8;
extern unk5940fc_t *g_5940fc;
extern faceAnim_t *g_594100[];
extern faceAnim_t *g_594154[];
extern s32 g_592658;
extern s16 g_592e00;
extern u32 g_591e3c;

#endif
