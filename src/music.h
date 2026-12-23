/* music.h -- CD audio, MIDI and volume, and the track scripts */

#ifndef MUSIC_H
#define MUSIC_H

#include <windows.h>
#include <mmsystem.h>

#include "car.h"
#include "game.h"

/* One command of the script that sub_45f4d0 runs */
typedef struct
{
    s16         op;                 /* 0x0 */
    s16         a;                  /* 0x2 */
    s16         b;                  /* 0x4 */
    s16         c;                  /* 0x6 */
    s16         d;                  /* 0x8 */
} scriptCommand_t;                  /* 0xa */

typedef struct
{
    u8          unk_0[0xa];         /* 0x000 */
    s16         unk_a;              /* 0x00a */
    u8          unk_c[6];           /* 0x00c */
    s16         frame;              /* 0x012 */
    u8          unk_14[0x108];      /* 0x014 */
    s16         lastFrame;          /* 0x11c */
    u8          unk_11e[2];         /* 0x11e */
} unk543ae0_t;                      /* 0x120 */

typedef struct
{
    s32         time;               /* 0x00 */
    s32         active;             /* 0x04 */
    u8          unk_8[4];           /* 0x08 */
    s16         type;               /* 0x0c */
    u8          unk_e[0x12];        /* 0x0e */
} unk4f7210_t;                      /* 0x20 */

typedef struct
{
    u8          unk_0[0x60];
} unk50d1c4_t;

void sub_45e3b0(int script);
void sub_45e3d0(void);
void sub_45e3e0(void);
void sub_45ece0(int type);
void sub_45eda0(void);
void sub_45ee00(void);
void sub_45ee40(void);
void sub_45ee80(void);
void sub_45ee90(void);
int sub_45eed0(int tune);
void sub_45efa0(void);
void sub_45f020(void);
void sub_45f060(int track);
void sub_45f0d0(void);
void sub_45f150(void);
void sub_45f170(void);
void sub_45f190(HWND window);
void sub_45f290(HWND window, int device);
void sub_45f2c0(void);
void sub_45f300(int volume);
void sub_45f320(void);
void sub_45f340(int track);
void sub_45f420(void);
void sub_45f4d0(void);

/* Functions of other units, to move to their owners' headers */
void sub_4133f0(char *path, char *name);
void sub_41d070(s16 a, s16 b, int c, int d, int e);
void sub_425a40(int car);
void sub_427a30(void);
void sub_427a80(void);
void sub_457b00(unk50d1c4_t *a);
void sub_457e20(int a, int b, int c, int d, int e);
void sub_457f40(unk50d1c4_t *a);
void sub_4578d0(unk50d1c4_t *a, s16 b, s16 c, s16 d, s16 e);
void sub_4579a0(unk50d1c4_t *a, s16 b, s16 c, s16 d);

extern s16 g_474d00[];              /* first command of each script */
extern scriptCommand_t g_4746e8[];
extern HWND g_4cd860;               /* window that gets the MCI notifications */
extern DWORD g_4cd864;              /* CD audio volume to restore */
extern DWORD g_4cd65c;              /* wave volume to restore */
extern char g_4cd660[];             /* folder of the tunes */
extern s32 g_4cd868;
extern s32 g_4cd86c;              /* time at which the CD track ends */
extern s32 g_47a568;                /* aux device of the CD drive, -1 for none */
extern MCIDEVICEID g_47a56c;        /* CD audio device, -1 for none */
extern MCIDEVICEID g_47a570;        /* MIDI sequencer device */
extern MCIDEVICEID g_47a574;        /* device playing a tune */
extern s32 g_47a578;                /* wave device with a volume control, -1 for none */
extern MCIDEVICEID g_47a57c;
extern s32 g_47a580;                /* the CD is playing */
extern char *g_47a588[];            /* tune file names */
extern DWORD g_47a5e4[];            /* per CD track, where to stop */
extern s32 g_47a604[];              /* per CD track, its length */
extern unk4f7210_t g_4f7210[8];
extern s32 g_50d218;
extern s32 g_50d378;
extern s32 g_50d5dc;                /* next command of the script, -1 when done */
extern s32 g_50d5e0;                /* frames to wait */
extern s32 g_50d5f8;
extern s32 g_50d600;
extern unk50d1c4_t g_50d1c4;
extern s32 g_50d1d8;
extern s32 g_50d1dc;
extern s32 g_50d1e0;
extern s32 g_50d220;
extern s16 g_50d230;
extern u16 *g_5211cc;
extern u16 *g_5216a4;
extern unk543ae0_t g_543ae0[];
extern s32 g_58f864;
extern s32 g_592df8;

#endif
