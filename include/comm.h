/* comm.h -- network play: what the rest of the game uses */

#ifndef COMM_H
#define COMM_H

#include "race.h"
#include "types.h"

/* the view as it is received from the network host */
typedef struct
{
    viewpoint_t view;                   /* 0x00 */
    s16         offsetX;                /* 0x14 */
    s16         offsetY;                /* 0x16 */
} netView_t;                            /* 0x18 */

#define MAX_NET_PLAYERS  8

/* what is known about each player of a network game */
typedef struct
{
    u16 buttons;                /* 0x00 */
    u8 unk_2[2];
    s16 frame;                  /* 0x04 */
    s16 seq;
    s32 state;                  /* 0x08 0 in step, 1 late, 2 dropped (guess) */
    s32 time;
    s32 unk_10;
} playerSync_t;

extern s16 g_46e65c;                            /* mask of dropped players */
extern s32 g_46e660;                            /* size of the host's sync message */
extern s32 g_591e34;                            /* number of entries in g_591650 */
extern s32 g_58f864;                            /* current time in ms */
extern s32 g_591e38;                            /* time waited */
extern s32 g_591e3c;                            /* bit 0 TCP/IP works, bit 1 IPX works */
extern s16 g_592620;                            /* message sequence number */
extern s32 g_592624;                            /* number of entries in g_591e40 */
extern netView_t g_592638;
extern s32 g_592a34;                            /* non-zero while waiting */
extern playerSync_t g_592a40[MAX_NET_PLAYERS];
extern s16 g_592ae0;
extern s32 g_592b08;                            /* not 0: run the network code */
extern s32 g_592df4;                            /* time out in ms */
extern s32 g_592df8;                            /* local player index, -1 if none */
extern s32 g_592dfc;                            /* when the current wait began, 0 if none */
extern s16 g_592e00;                            /* current frame */
extern s32 g_592e04;

/* The functions that return a long return a DirectPlay HRESULT */
long sub_422900(void);
long sub_422ab0(void);
long sub_422ae0(s32 provider);
long sub_422b70(s32 provider);
long sub_422e50(void);
long sub_422f80(s32 joinable);
void sub_423000(s16 frame);
long sub_423040(void);
long sub_423090(void);
s32 sub_423190(void);
void sub_423270(void);
s32 sub_4232a0(void);
s32 sub_4233d0(s32 a);
s32 sub_4236d0(void);
void sub_423bf0(void);
void sub_423c20(void);
s32 sub_423c70(void);
s32 sub_423cb0(s32 timeout);
s32 sub_423dd0(void);
long sub_423e80(void);
long sub_423f30(void);
long sub_423fd0(void);

#endif
