/* music.h -- CD audio, MIDI and volume, and the track scripts */

#ifndef MUSIC_H
#define MUSIC_H

#include <windows.h>
#include <mmsystem.h>

#include "car.h"
#include "game.h"
#include "race.h"
#include "lapmenu.h"
#include "netplayer.h"
#include "raceflow.h"
#include "sndevent.h"
#include "video.h"
#include "overlay.h"

/* One command of the script that sub_45f4d0 runs */
typedef struct
{
    s16         op;                 /* 0x0 */
    s16         a;                  /* 0x2 */
    s16         b;                  /* 0x4 */
    s16         c;                  /* 0x6 */
    s16         d;                  /* 0x8 */
} scriptCommand_t;                  /* 0xa */

#define GRAVITY     220             /* added to a falling car's speed each frame */

void sub_45e3b0(int script);
void sub_45e3d0(void);
void sub_45e3e0(void);
void sub_45e3f0(void);
void sub_45e9e0(s16 car, s16 event);
void sub_45ece0(int type);
void sub_45eda0(void);
void sub_45ee00(void);
void sub_45ee40(void);
void sub_45ee80(void);
void sub_45ee90(void);
int sub_45eed0(int tune, int loop);
void sub_45efa0(void);
void sub_45f020(void);
void sub_45f060(int track);
void sub_45f0d0(void);
void sub_45f150(void);
void sub_45f170(void);
void sub_45f190(HWND window);
void sub_45f290(WPARAM flags, int device);
void sub_45f2c0(void);
void sub_45f300(int volume);
void sub_45f320(void);
void sub_45f340(int track);
void sub_45f420(void);
void sub_45f4d0(void);

/* Functions of other units, to move to their owners' headers */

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
extern DWORD g_47a5e4[9];           /* per CD track, where to stop */
extern s32 g_47a608[];              /* length of each CD track, from track 1 */

#endif
