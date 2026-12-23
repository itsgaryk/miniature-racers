/* comm_local.h - DirectPlay networking (original unit: D:\prog\micro_sdk\comm.c). */
#ifndef COMM_LOCAL_H
#define COMM_LOCAL_H

#include <windows.h>
#include <dplay.h>
#include <dplobby.h>
#include "comm.h"

#define MAX_SESSIONS     8
#define MAX_NET_PLAYERS  8
#define SESSION_NAME_LEN 50
#define PLAYER_NAME_LEN  10

#define SESSION_BUFFER_SIZE 0x400
#define MESSAGE_BUFFER_SIZE 0x400
#define BLOCK_DATA_SIZE     0x3ec
#define BLOCK_HEADER_SIZE   12

/* message types in the header of a game message */
#define MSG_CHAT         0
#define MSG_HOST         1
#define MSG_SESSION_LOST 2
#define MSG_SESSION_DESC 3
#define MSG_KEYS         4
#define MSG_SYNC         5
#define MSG_COMMAND_6    6
#define MSG_COMMAND_7    7

/* values of MsgHeader.frame during the track download (guessed names) */
#define FRAME_DOWNLOAD_END   999
#define FRAME_DOWNLOAD_BLOCK 1000
#define FRAME_DOWNLOAD_START 1001

typedef struct SessionPlayer
{
    DPID id;
    BYTE unk_4[5];
    BYTE unk_9; /* set to 0xff when the list is cleared */
    char name[PLAYER_NAME_LEN];
} SessionPlayer;

/* one session; also what the host sends to the other players */
typedef struct Session
{
    short type; /* MSG_SYNC */
    short unk_2;
    short frame;
    short seq;
    GUID guidInstance;
    DPID hostId;
    char name[SESSION_NAME_LEN];
    short playerCount;
    short maxPlayers;
    int joinable;
    DWORD user2;
    SessionPlayer players[MAX_NET_PLAYERS];
} Session;

typedef struct PlayerSync
{
    int unk_0;
    short frame;
    short seq;
    int state; /* 0 in step, 1 late, 2 dropped (guess) */
    int time;
    int unk_10;
} PlayerSync;

typedef struct MsgHeader
{
    short type;
    short unk_2; /* from the host: mask of dropped players */
    short frame;
    short seq;
} MsgHeader;

typedef struct KeysMsg
{
    short type;
    short unk_2;
    DWORD keys;
    short frame;
    short seq;
    int player;
} KeysMsg;

typedef struct CommandMsg
{
    DWORD type;
    DWORD value;
} CommandMsg;

typedef struct ChatMsg
{
    short type;
    short unk_2;
    char text[SESSION_NAME_LEN];
} ChatMsg;

typedef struct BlockMsg
{
    short type;
    short unk_2;
    short frame;
    short seq;
    int total;
    char data[BLOCK_DATA_SIZE];
} BlockMsg;

typedef union MessageBuffer
{
    MsgHeader header;
    KeysMsg keys;
    CommandMsg command;
    ChatMsg chat;
    DPMSG_GENERIC system;
    char data[MESSAGE_BUFFER_SIZE];
} MessageBuffer;

typedef union SessionDescBuffer
{
    DPSESSIONDESC2 desc;
    BYTE data[SESSION_BUFFER_SIZE];
} SessionDescBuffer;

typedef int (*MessageHandler)(DPID from);

/* the game's DirectPlay application identifier */
DEFINE_GUID(g_46b1d8, 0x4846f9e1, 0x85de, 0x11d1, 0xbb, 0xae, 0x00, 0x80, 0xc8, 0x6c, 0xd5, 0x73);

extern MessageBuffer g_590e30;
extern BYTE *g_591230;                          /* next free byte of g_592bf0 */
extern SessionDescBuffer g_591240;
extern BlockMsg *g_591640;
extern Session g_591650[MAX_SESSIONS];          /* filled by the enumeration in progress */
extern MessageHandler *g_591e30;                /* handlers indexed by message type */
extern Session g_591e40[MAX_SESSIONS];          /* last complete session list */
extern MessageBuffer g_592630;
extern void (*g_592a30)(void);                  /* builds g_592630 before it is sent */
extern PlayerSync g_592a40[MAX_NET_PLAYERS];
extern Session g_592af0;                        /* the current session */
extern BYTE g_592bf0[0x200];                    /* service provider addresses; size unknown */
extern DPID g_592df0;                           /* local player */
extern LPDIRECTPLAY3A g_592e08;
extern void *g_592e10[2];                       /* service provider address: TCP/IP, IPX */

/* netgame.c: reports a failed call. It is declared here because only comm.c needs it. */
void sub_4241b0(HRESULT hr, const char *file, int line);

HRESULT sub_422be0(char *name, int maxPlayers);
HRESULT sub_422d20(GUID *instance);
HRESULT sub_422ef0(DWORD user2);
void sub_423030(void (*builder)(void), int size);
HRESULT sub_423100(DWORD value);
HRESULT sub_423120(DPID to, DWORD value);
HRESULT sub_423140(char *name);
DWORD sub_423220(void);
HRESULT sub_423980(void *data, DWORD size);
HRESULT sub_4239c0(DPID to, void *data, DWORD size);
HRESULT sub_423a00(const char *text);
HRESULT sub_423a60(LPDIRECTPLAYLOBBY2A lobby, int provider);
int sub_423e50(const GUID *a, const GUID *b);
BOOL FAR PASCAL sub_424040(LPCDPSESSIONDESC2 desc, LPDWORD timeOut, DWORD flags, LPVOID context);
BOOL FAR PASCAL sub_424130(DPID id, DWORD playerType, LPCDPNAME name, DWORD flags, LPVOID context);

#endif
