/* comm.c - DirectPlay networking: connections, sessions, messages and the track download. */

#define INITGUID          /* the DirectPlay GUIDs are defined in this file */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <fcntl.h>
#include "comm_local.h"
#include "game.h"
#include "loader.h"
#include "netgame.h"
#include "trackobj.h"
#include "winmain.h"

// GLOBAL: 0x0046e658
s32 g_netActive = 0;         /* non-zero when hosting */
// GLOBAL: 0x0046e65c
short g_46e65c = 0;
// GLOBAL: 0x0046e660
int g_46e660 = 0;

// GLOBAL: 0x0058f864
s32 g_58f864;
// GLOBAL: 0x00590e30
MessageBuffer g_590e30;
// GLOBAL: 0x00591240
SessionDescBuffer g_591240;
// GLOBAL: 0x00591650
Session g_591650[MAX_SESSIONS];
// GLOBAL: 0x00591e30
MessageHandler *g_591e30;
// GLOBAL: 0x00591e34
s32 g_591e34;
// GLOBAL: 0x00591e38
s32 g_591e38;
// GLOBAL: 0x00591e3c
s32 g_591e3c;
// GLOBAL: 0x00591e40
Session g_591e40[MAX_SESSIONS];
// GLOBAL: 0x00592620
s16 g_592620;
// GLOBAL: 0x00592a30
void (*g_592a30)(void);
// GLOBAL: 0x00592a40
playerSync_t g_592a40[MAX_NET_PLAYERS];
// GLOBAL: 0x00592bf0
BYTE g_592bf0[0x200];
// GLOBAL: 0x00592df0
DPID g_592df0;
// GLOBAL: 0x00592df4
s32 g_592df4;
// GLOBAL: 0x00592df8
s32 g_592df8;
// GLOBAL: 0x00592dfc
s32 g_592dfc;
// GLOBAL: 0x00592e00
s16 g_592e00;
// GLOBAL: 0x00592e04
s32 g_592e04;
// GLOBAL: 0x00592e08
LPDIRECTPLAY3A g_592e08;
// GLOBAL: 0x00592e10
void *g_592e10[2];

// GLOBAL: 0x00591230
BYTE *g_591230;
// GLOBAL: 0x00591640
BlockMsg *g_591640;
// GLOBAL: 0x00592624
s32 g_592624;
// GLOBAL: 0x00592a34
s32 g_592a34;
// GLOBAL: 0x00592ae0
s16 g_592ae0;
// GLOBAL: 0x00592af0
Session g_592af0;

/* the error calls record the original source path and line */
#line 16 "D:\\prog\\micro_sdk\\comm.c"
#define COMM_ERROR(hr) sub_4241b0(hr, __FILE__, __LINE__)














































































/* Resets the state and finds which service providers (TCP/IP, IPX) can open a session. */
// FUNCTION: 0x00422900
HRESULT sub_422900(void) {
    HRESULT hr;
    LPDIRECTPLAYLOBBYA lobbyA = NULL;
    LPDIRECTPLAYLOBBY2A lobby = NULL;
    int i;

    g_592e08 = NULL;
    g_591e3c = 0;
    g_591230 = g_592bf0;
    memset(g_592e10, 0, sizeof(g_592e10));
    memset(&g_592af0, 0, sizeof(g_592af0));
    g_592af0.type = MSG_SYNC;
    g_592af0.unk_2 = 0;
    g_592df0 = 0;
    g_592ae0 = 0;
    g_netActive = 0;
    g_46e65c = 0;
    g_591640 = NULL;
    g_591e30 = NULL;
    g_592a30 = NULL;
    g_592624 = 0;
    g_591e34 = 0;
    g_592df8 = -1;
    g_46e660 = sizeof(Session);
    g_592df4 = 5000;
    g_592e00 = 0;
    g_592620 = 0;
    memset(g_592a40, 0, sizeof(g_592a40));
    g_592dfc = g_58f864;
    for (i = 0; i < MAX_NET_PLAYERS; i++)
        g_592a40[i].time = g_58f864;

    hr = DirectPlayLobbyCreateA(NULL, &lobbyA, NULL, NULL, 0);
    if (FAILED(hr))
        goto error;
    hr = IDirectPlayLobby_QueryInterface(lobbyA, &IID_IDirectPlayLobby2A, (LPVOID *)&lobby);
    if (FAILED(hr))
        goto error;
    for (i = 0; i < 2; i++)
        sub_423a60(lobby, i);
    if (!sub_422b70(0))
        g_591e3c |= 1;
    if (!sub_422b70(1))
        g_591e3c |= 2;
    sub_422ab0();
    IDirectPlayLobby_Release(lobbyA);
    IDirectPlayLobby_Release(lobby);
    g_592a34 = 0;
    g_netActive = 0;
    return 0;

error:
    if (lobbyA)
        IDirectPlayLobby_Release(lobbyA);
    if (lobby)
        IDirectPlayLobby_Release(lobby);
    COMM_ERROR(hr);
    return hr;
}
/* Releases the DirectPlay object. */
// FUNCTION: 0x00422ab0
HRESULT sub_422ab0(void) {
    HRESULT hr = E_FAIL;

    if (g_592e08)
        IDirectPlayX_Release(g_592e08);
    g_592e08 = NULL;
    return hr;
}






/* Creates the DirectPlay object and initialises it for a service provider. */
// FUNCTION: 0x00422ae0
HRESULT sub_422ae0(int provider) {
    HRESULT hr;

    if (g_592e08)
        sub_422ab0();
    if (FAILED(hr = CoCreateInstance(&CLSID_DirectPlay, NULL, CLSCTX_INPROC_SERVER, &IID_IDirectPlay3A,
                                     (LPVOID *)&g_592e08))) {
        if (g_592e08)
            IDirectPlayX_Release(g_592e08);
        COMM_ERROR(hr);
        return hr;
    }
    if (FAILED(hr = IDirectPlayX_InitializeConnection(g_592e08, g_592e10[provider], 0)))
        return hr;
    memset(g_591e40, 0, sizeof(g_591e40));
    return 0;
}


/* Checks that a service provider works by hosting a session and closing it. */
// FUNCTION: 0x00422b70
HRESULT sub_422b70(int provider) {
    HRESULT hr;
    if (SUCCEEDED(hr = sub_422ae0(provider)) && SUCCEEDED(hr = sub_422be0("Test Session", MAX_NET_PLAYERS)) && SUCCEEDED(hr = IDirectPlayX_Close(g_592e08))) {
        sub_422ab0();
        g_netActive = 0;
        return hr;
    }
    sub_422ab0();
    COMM_ERROR(hr);
    return hr;
}













/* Hosts a new session. */
// FUNCTION: 0x00422be0
HRESULT sub_422be0(char *name, int maxPlayers) {
    DPSESSIONDESC2 *desc;
    HRESULT hr;
    int i;

    memset(&g_591240.desc, 0, sizeof(g_591240.desc));
    desc = &g_591240.desc;
    desc->dwSize = sizeof(*desc);
    desc->dwFlags = DPSESSION_KEEPALIVE;
    desc->dwMaxPlayers = maxPlayers;
    desc->lpszSessionNameA = name;
    desc->guidApplication = g_46b1d8;
    hr = IDirectPlayX_Open(g_592e08, desc, DPOPEN_CREATE);
    if (FAILED(hr))
        return hr;
    desc->dwSize = sizeof(g_591240);
    hr = IDirectPlayX_GetSessionDesc(g_592e08, desc, &desc->dwSize);
    if (FAILED(hr)) {
        sub_422e50();
        COMM_ERROR(hr);
        return hr;
    }
    memset(&g_592af0, 0, sizeof(g_592af0));
    g_592af0.guidInstance = desc->guidInstance;
    g_netActive = 1;
    g_592af0.type = MSG_SYNC;
    g_592af0.unk_2 = 0;
    for (i = 0; i < MAX_NET_PLAYERS; i++)
        g_592af0.players[i].character = -1;
    strcpy(g_592af0.name, name);
    return hr;
}

/* Joins an existing session. */
// FUNCTION: 0x00422d20
HRESULT sub_422d20(GUID *instance) {
    DPSESSIONDESC2 *desc;
    HRESULT hr;
    memset(&g_591240.desc, 0, sizeof(g_591240.desc));
    desc = &g_591240.desc;
    desc->dwSize = sizeof(*desc);
    desc->guidInstance = *instance;
    if (FAILED(hr = IDirectPlayX_Open(g_592e08, desc, DPOPEN_JOIN)))
        goto error;
    desc->dwSize = sizeof(g_591240);
    if (FAILED(hr = IDirectPlayX_GetSessionDesc(g_592e08, desc, &desc->dwSize)))
        goto error;
    memset(&g_592af0, 0, sizeof(g_592af0));
    g_592af0.guidInstance = desc->guidInstance;
    strcpy(g_592af0.name, desc->lpszSessionNameA);
    g_592af0.hostId = desc->dwUser1;
    g_592af0.user2 = desc->dwUser2;
    g_592af0.type = MSG_SYNC;
    g_592af0.unk_2 = 0;
    return hr;
error:
    sub_422e50();
    COMM_ERROR(hr);
    return hr;
}





/* Forgets the current session and closes it. */
// FUNCTION: 0x00422e50
HRESULT sub_422e50(void) {
    HRESULT hr = E_FAIL;
    int i;

    memset(&g_592af0, 0, sizeof(g_592af0));
    g_592e00 = 0;
    g_592df0 = 0;
    g_592620 = 0;
    g_netActive = 0;
    g_592df8 = -1;
    memset(g_592a40, 0, sizeof(g_592a40));
    g_592dfc = g_58f864;
    for (i = 0; i < MAX_NET_PLAYERS; i++)
        g_592a40[i].time = g_58f864;
    if (g_592e08) {
        hr = IDirectPlayX_Close(g_592e08);
        if (FAILED(hr)) {
            COMM_ERROR(hr);
            return hr;
        }
    }
    return hr;
}

/* Records the local player as host in the session description. */
// FUNCTION: 0x00422ef0
HRESULT sub_422ef0(DWORD user2) {
    DPSESSIONDESC2 *desc;
    HRESULT hr;

    g_591240.desc.dwSize = sizeof(g_591240);
    if (FAILED(hr = IDirectPlayX_GetSessionDesc(g_592e08, &g_591240.desc, &g_591240.desc.dwSize)))
        goto error;
    desc = &g_591240.desc;
    desc->dwUser1 = g_592df0;
    desc->dwUser2 = user2;
    if (FAILED(hr = IDirectPlayX_SetSessionDesc(g_592e08, desc, 0)))
        goto error;
    g_592af0.user2 = user2;
    g_592af0.hostId = g_592df0;
    return hr;
error:
    sub_422e50();
    COMM_ERROR(hr);
    return hr;
}




/* Allows or stops players joining the session. */
// FUNCTION: 0x00422f80
HRESULT sub_422f80(int joinable) {
    HRESULT hr;

    g_591240.desc.dwSize = sizeof(g_591240);
    if (FAILED(hr = IDirectPlayX_GetSessionDesc(g_592e08, &g_591240.desc, &g_591240.desc.dwSize)))
        goto error;
    g_591240.desc.dwFlags &= ~DPSESSION_JOINDISABLED;
    if (!joinable)
        g_591240.desc.dwFlags |= DPSESSION_JOINDISABLED;
    if (FAILED(hr = IDirectPlayX_SetSessionDesc(g_592e08, &g_591240.desc, 0)))
        goto error;
    return hr;

error:
    sub_422e50();
    COMM_ERROR(hr);
    return hr;
}
/* Moves to a new frame; the host also starts timing the players. */
// FUNCTION: 0x00423000
void sub_423000(short frame) {
    if (g_netActive) {
        if (g_592e00 == frame)
            return;
        g_592620++;
        g_592dfc = g_58f864;
    }
    g_592e00 = frame;
}
/* Sets the builder and size of the host's sync message. */
// FUNCTION: 0x00423030
void sub_423030(void (*builder)(void), int size) {
    g_592a30 = builder;
    g_46e660 = size;
}
/* Sends the sync message to all players. */
// FUNCTION: 0x00423040
HRESULT sub_423040(void) {
    msgHeader_t *msg;

    if (g_592af0.playerCount <= 1)
        return 0;
    if (g_592a30) {
        g_592a30();
        msg = &g_592630.header;
    } else {
        msg = (msgHeader_t *)&g_592af0;
    }
    msg->frame = g_592e00;
    msg->seq = g_592620;
    return sub_4239c0(DPID_ALLPLAYERS, msg, g_46e660);
}
/* Sends the local player's keys to the host. */
// FUNCTION: 0x00423090
HRESULT sub_423090(void) {
    KeysMsg *msg;

    if (g_592df8 == -1)
        return 0;
    sub_450fd0(0);
    msg = &g_590e30.keys;
    msg->type = MSG_KEYS;
    msg->keys = sub_451180(0);
    msg->frame = g_592e00;
    msg->seq = g_592620;
    msg->player = g_592df8;
    return sub_423980(msg, sizeof(KeysMsg));
}
/* Sends command 6 to the host. */
// FUNCTION: 0x00423100
HRESULT sub_423100(DWORD value) {
    CommandMsg *msg = &g_590e30.command;

    msg->type = MSG_COMMAND_6;
    msg->value = value;
    return sub_423980(msg, sizeof(CommandMsg));
}
/* Sends command 7 to a player. */
// FUNCTION: 0x00423120
HRESULT sub_423120(DPID to, DWORD value) {
    CommandMsg *msg = &g_590e30.command;

    msg->type = MSG_COMMAND_7;
    msg->value = value;
    return sub_4239c0(to, msg, sizeof(CommandMsg));
}
/* Creates the local player. */
// FUNCTION: 0x00423140
HRESULT sub_423140(char *name) {
    HRESULT hr = E_FAIL;
    DPNAME playerName;

    memset(&playerName, 0, sizeof(playerName));
    playerName.dwSize = sizeof(playerName);
    playerName.lpszShortNameA = name;
    if (g_592e08)
        hr = IDirectPlayX_CreatePlayer(g_592e08, &g_592df0, &playerName, NULL, NULL, 0, 0);
    return hr;
}
/* Processes messages until one ends the wait; -1 on time out or if dropped. */
// FUNCTION: 0x00423190
int sub_423190(void) {
    int result;
    int start;

    g_592e04 = g_58f864;
    g_592a34 = 1;
    result = sub_4232a0();
    if (g_592a34) {
        start = g_58f864;
        do {
            g_591e38 = timeGetTime() - start;
            if (g_591e38 > g_592df4)
                return -1;
            result = sub_4232a0();
        } while (g_592a34);
    }
    sub_423270();
    if ((1 << g_592df8) & g_46e65c)
        return -1;
    return result;
}





















/* Number of messages queued for the local player. */
// FUNCTION: 0x00423220
DWORD sub_423220(void) {
    HRESULT hr;
    DWORD count = 0;

    if (!g_592e08)
        return 0;
    hr = IDirectPlayX_GetMessageCount(g_592e08, g_592df0, &count);
    if (FAILED(hr))
        COMM_ERROR(hr);
    return count;
}
/* Processes every queued message. */
// FUNCTION: 0x00423270
void sub_423270(void) {
    int result = 0;

    g_592e04 = g_58f864;
    while (sub_423220() && !result)
        result = sub_4232a0();
}







































/* Receives one message and passes it to its handler. */
// FUNCTION: 0x004232a0
int sub_4232a0(void) {
    HRESULT hr;
    DPID from;
    DWORD size;
    DPID to;

    size = sizeof(g_590e30);
    hr = IDirectPlayX_Receive(g_592e08, &from, &to, DPRECEIVE_ALL, &g_590e30, &size);
    if (hr == DPERR_NOMESSAGES)
        return hr;
    if (FAILED(hr)) {
        sub_422e50();
        COMM_ERROR(hr);
        return hr;
    }
    if (from == DPID_SYSMSG) {
        switch (g_590e30.system.dwType) {
        case DPSYS_SESSIONLOST:
            g_590e30.header.type = MSG_SESSION_LOST;
            break;
        case DPSYS_HOST:
            g_590e30.header.type = MSG_HOST;
            break;
        case DPSYS_SETSESSIONDESC:
            g_590e30.header.type = MSG_SESSION_DESC;
            break;
        default:
            return DPERR_NOMESSAGES;
        }
        g_590e30.header.unk_2 = 0;
    }
    if (g_590e30.header.type == MSG_SYNC) {
        g_592a34 = 0;
        g_592620 = g_590e30.header.seq;
        g_592ae0 = g_590e30.header.frame;
    }
    if (!g_netActive)
        g_46e65c = g_590e30.header.unk_2;
    if (g_591e30 && g_591e30[g_590e30.header.type])
        return g_591e30[g_590e30.header.type](from);
    return hr;
}

/* Host: sends the cached track file to the players in blocks. */
// FUNCTION: 0x004233d0
int sub_4233d0(int a) {
    BlockMsg *msg;
    int total = 0;
    int blocks = 0;
    int file;
    int first;
    int start;
    int bytes;
    int retry;

    first = 1;
    g_592dfc = g_58f864;
    g_592620++;
    g_592e00 = FRAME_DOWNLOAD_BLOCK;
    msg = (BlockMsg *)malloc(sizeof(BlockMsg));
    g_591640 = msg;
    msg->type = MSG_SYNC;
    msg->unk_2 = g_46e65c;
    msg->frame = FRAME_DOWNLOAD_START;
    msg->seq = g_592620;
    while (!sub_423cb0(5000)) {
        g_58f864 = timeGetTime();
        sub_4239c0(DPID_ALLPLAYERS, g_591640, BLOCK_HEADER_SIZE);
        Sleep(40);
        sub_423270();
    }
    msg->frame = FRAME_DOWNLOAD_BLOCK;
    sub_423c20();
    start = timeGetTime();
    sub_4135d0(a);
    if (!sub_4133f0((char *)&g_590e30, 0)) {
        free(g_591640);
        return -1;
    }
    strcat(g_590e30.data, "levels\\cached.bin");
    file = _open(g_590e30.data, _O_BINARY | _O_RDWR, 0x180);
    if (file != -1) {
        while ((bytes = _read(file, g_591640->data, BLOCK_DATA_SIZE)) != 0) {
            g_592620++;
            total += bytes;
            blocks++;
            msg->seq = g_592620;
            msg->total = total;
            bytes += BLOCK_HEADER_SIZE;
            sub_423bf0();
            do {
                g_592dfc = g_58f864 = timeGetTime();
                sub_4239c0(DPID_ALLPLAYERS, g_591640, bytes);
                if (first) {
                    sub_4239c0(DPID_ALLPLAYERS, g_591640, bytes);
                    first = 0;
                }
                while (!sub_423cb0(5000)) {
                    Sleep(20);
                    g_58f864 = timeGetTime();
                    sub_423270();
                }
                if ((retry = sub_423c70()) != 0)
                    sprintf(g_590e30.data, "Retrying block %d\n", blocks);
            } while (retry);
        }
        g_592e00 = FRAME_DOWNLOAD_END;
        g_592620++;
        msg->seq = g_592620;
        msg->frame = g_592e00;
        g_592dfc = timeGetTime();
        while (!sub_423cb0(5000)) {
            g_58f864 = timeGetTime();
            sub_4239c0(DPID_ALLPLAYERS, g_591640, BLOCK_HEADER_SIZE);
            Sleep(40);
            sub_423270();
        }
        sub_423c20();
        sprintf(g_590e30.data, "total download time = %d", g_58f864 - start);
    }
    _close(file);
    free(g_591640);
    return 0;
}




























/* Client: receives the track file sent by sub_4233d0. */
// FUNCTION: 0x004236d0
int sub_4236d0(void) {
    HRESULT hr = E_FAIL;
    int file;
    int total;
    int start;
    DPID from;
    DPID to;
    DWORD size;

    g_591640 = (BlockMsg *)malloc(sizeof(BlockMsg));
    if (!sub_4133f0((char *)&g_590e30, 0))
        goto error; /* closes a file not yet opened, as shipped */
    strcat(g_590e30.data, "levels\\cached.bin");
    file = _open(g_590e30.data, _O_BINARY | _O_CREAT | _O_TRUNC | _O_RDWR, 0x180);
    total = 0;
    g_592df4 = 10000;
    g_592e00 = FRAME_DOWNLOAD_BLOCK;
    if (file != -1) {
        g_592a34 = 1;
        start = timeGetTime();
        while (g_592a34) {
            g_591e38 = timeGetTime() - start;
            if (g_591e38 > g_592df4)
                goto fail;
            size = sizeof(BlockMsg);
            hr = IDirectPlayX_Receive(g_592e08, &from, &to, DPRECEIVE_ALL, g_591640, &size);
            if (hr == DPERR_NOMESSAGES)
                continue;
            if (FAILED(hr))
                goto error;
            if (from == DPID_SYSMSG) {
                switch (((DPMSG_GENERIC *)g_591640)->dwType) {
                case DPSYS_SESSIONLOST:
                    g_591640->type = MSG_SESSION_LOST;
                    break;
                case DPSYS_HOST:
                    g_591640->type = MSG_HOST;
                    break;
                case DPSYS_SETSESSIONDESC:
                    g_591640->type = MSG_SESSION_DESC;
                    break;
                default:
                    continue;
                }
                g_591640->unk_2 = 0;
            }
            if (g_591640->type == MSG_SYNC) {
                if (g_591640->frame == FRAME_DOWNLOAD_END) {
                    g_592e00 = FRAME_DOWNLOAD_END;
                    g_592a34 = 0;
                } else if (g_591640->frame == FRAME_DOWNLOAD_BLOCK) {
                    if (g_591640->seq - g_592620 == 1) {
                        _write(file, g_591640->data, size - BLOCK_HEADER_SIZE);
                        total += size - BLOCK_HEADER_SIZE;
                        if (g_591640->total != total)
                            goto fail;
                        start = timeGetTime();
                    } else if (g_591640->seq == g_592620) {
                        start = timeGetTime();
                    }
                }
                g_592620 = g_591640->seq;
            } else if (g_591e30 && g_591e30[g_591640->type]) {
                g_591e30[g_591640->type](from);
            }
            sub_423090();
        }
    }
    _close(file);
    free(g_591640);
    return 0;

error:
    COMM_ERROR(hr);
fail:
    sub_422e50();
    _close(file);
    free(g_591640);
    return -1;
}

/* Sends a message to the host. */
// FUNCTION: 0x00423980
HRESULT sub_423980(void *data, DWORD size) {
    HRESULT hr;
    if (FAILED(hr = IDirectPlayX_Send(g_592e08, g_592df0, g_592af0.hostId, 0, data, size)))
        COMM_ERROR(hr);
    return hr;
}



/* Sends a message to a player, or to everyone. */
// FUNCTION: 0x004239c0
HRESULT sub_4239c0(DPID to, void *data, DWORD size) {
    HRESULT hr;
    if (FAILED(hr = IDirectPlayX_Send(g_592e08, g_592df0, to, 0, data, size)))
        COMM_ERROR(hr);
    return hr;
}



/* Sends a chat line to everyone. */
// FUNCTION: 0x00423a00
HRESULT sub_423a00(const char *text) {
    HRESULT hr;

    g_590e30.chat.type = MSG_CHAT;
    g_590e30.chat.unk_2 = 0;
    memcpy(g_590e30.chat.text, text, sizeof(g_590e30.chat.text));
    hr = IDirectPlayX_Send(g_592e08, g_592df0, DPID_ALLPLAYERS, 0, &g_590e30, sizeof(ChatMsg));
    if (FAILED(hr))
        COMM_ERROR(hr);
    return hr;
}







/* Builds the DirectPlay address of a service provider into g_592bf0. */
// FUNCTION: 0x00423a60
HRESULT sub_423a60(LPDIRECTPLAYLOBBY2A lobby, int provider) {
    HRESULT hr;
    DPCOMPOUNDADDRESSELEMENT element[2];
    DWORD size = 0x100;
    char host = 0;

    switch (provider) {
    case 0:
        element[0].guidDataType = DPAID_ServiceProvider;
        element[0].dwDataSize = sizeof(GUID);
        element[0].lpData = (LPVOID)&DPSPGUID_TCPIP;
        element[1].guidDataType = DPAID_INet;
        element[1].dwDataSize = sizeof(host);
        element[1].lpData = &host;
        g_592e10[0] = g_591230;
        hr = IDirectPlayLobby_CreateCompoundAddress(lobby, element, 2, g_591230, &size);
        if (FAILED(hr))
            goto error;
        g_591230 += size;
        return 0;
    case 1:
        element[0].guidDataType = DPAID_ServiceProvider;
        element[0].dwDataSize = sizeof(GUID);
        element[0].lpData = (LPVOID)&DPSPGUID_IPX;
        g_592e10[1] = g_591230;
        hr = IDirectPlayLobby_CreateCompoundAddress(lobby, element, 1, g_591230, &size);
        if (FAILED(hr))
            goto error;
        g_591230 += size;
        return 0;
    default:
        return 0;
    }

error:
    sub_422e50();
    g_592e10[provider] = NULL;
    COMM_ERROR(hr);
    return hr;
}
/* Marks every late player as in step again. */
// FUNCTION: 0x00423bf0
void sub_423bf0(void) {
    int i;

    for (i = 0; i < g_592af0.playerCount; i++) {
        if (g_592a40[i].state && g_592a40[i].state < 2)
            g_592a40[i].state = 0;
    }
}
/* Drops every late player and records them in the mask. */
// FUNCTION: 0x00423c20
void sub_423c20(void) {
    int i;

    for (i = 0; g_592af0.playerCount > i; i++) {
        if (g_592a40[i].state == 1) {
            g_592a40[i].state = 2;
            g_46e65c |= 1 << i;
        }
    }
}
/* True if any player is late. */
// FUNCTION: 0x00423c70
int sub_423c70(void) {
    int i;

    for (i = 0; i < g_592af0.playerCount; i++) {
        if (g_592a40[i].state && g_592a40[i].state < 2)
            return 1;
    }
    return 0;
}
/* True when every player has caught up, or the wait has timed out. */
// FUNCTION: 0x00423cb0
int sub_423cb0(int timeout) {
    char text[100];
    int done = 1;
    int i;

    if (!g_592dfc)
        return done;
    g_592a40[g_592df8].input.frame = g_592e00;
    g_592a40[g_592df8].input.seq = g_592620;
    if (g_58f864 - g_592dfc > timeout) {
        for (i = 0; i < g_592af0.playerCount; i++) {
            if (g_592a40[i].state < 2 && (g_592a40[i].input.frame != g_592e00 || g_592a40[i].input.seq != g_592620)) {
                g_592a40[i].state++;
                sprintf(text, "Player %d time out with (%d,%d) server was (%d,%d)\n",
                        i, g_592a40[i].input.frame, g_592a40[i].input.seq, g_592e00, g_592620);
            }
        }
    } else {
        for (i = 0; i < g_592af0.playerCount; i++) {
            if (g_592a40[i].state < 2) {
                if (g_592a40[i].input.frame == g_592e00 && g_592a40[i].input.seq == g_592620)
                    g_592a40[i].state = 0;
                else
                    done = 0;
            }
        }
    }
    if (done)
        g_592dfc = 0;
    return done;
}
/* Marks players not heard from for ten seconds as late. */
// FUNCTION: 0x00423dd0
int sub_423dd0(void) {
    char text[100];
    int i;

    g_592a40[g_592df8].time = g_58f864;
    for (i = 0; i < g_592af0.playerCount; i++) {
        if (g_592a40[i].state < 2 && g_58f864 - g_592a40[i].time > 10000) {
            sprintf(text, "Player %d timed out from time out\n", i);
            g_592a40[i].state++;
        }
    }
    return 1;
}
/* True if two GUIDs are the same. */
// FUNCTION: 0x00423e50
int sub_423e50(const GUID *a, const GUID *b) {
    return ((long *)a)[0] == ((long *)b)[0] && ((long *)a)[1] == ((long *)b)[1] &&
           ((long *)a)[2] == ((long *)b)[2] && ((long *)a)[3] == ((long *)b)[3];
}
/* Publishes the sessions found so far and carries on searching. */
// FUNCTION: 0x00423e80
HRESULT sub_423e80(void) {
    HRESULT hr = E_FAIL;
    DPSESSIONDESC2 desc;

    memcpy(g_591e40, g_591650, sizeof(g_591e40));
    g_592624 = g_591e34;
    memset(g_591650, 0, sizeof(g_591650));
    g_591e34 = 0;
    if (g_592e08) {
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.guidApplication = g_46b1d8;
        hr = IDirectPlayX_EnumSessions(g_592e08, &desc, 0, sub_424040, NULL,
                                       DPENUMSESSIONS_ALL | DPENUMSESSIONS_ASYNC | DPENUMSESSIONS_RETURNSTATUS);
    }
    return hr;
}
/* Stops the session search. */
// FUNCTION: 0x00423f30
HRESULT sub_423f30(void) {
    HRESULT hr = E_FAIL;
    DPSESSIONDESC2 desc;

    g_591e34 = 0;
    g_592624 = 0;
    memset(g_591650, 0, sizeof(g_591650));
    memset(g_591e40, 0, sizeof(g_591e40));
    if (g_592e08) {
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.guidApplication = g_46b1d8;
        hr = IDirectPlayX_EnumSessions(g_592e08, &desc, 0, sub_424040, (LPVOID)1,
                                       DPENUMSESSIONS_ALL | DPENUMSESSIONS_STOPASYNC | DPENUMSESSIONS_RETURNSTATUS);
    }
    return hr;
}






























/* Rebuilds the current session's player list. */
// FUNCTION: 0x00423fd0
HRESULT sub_423fd0(void) {
    HRESULT hr = E_FAIL;
    int i;

    memset(g_592af0.players, 0, sizeof(g_592af0.players));
    for (i = 0; i < MAX_NET_PLAYERS; i++)
        g_592af0.players[i].character = -1;
    g_46e65c = 0;
    if (g_592e08) {
        g_592af0.playerCount = 0;
        hr = IDirectPlayX_EnumPlayers(g_592e08, NULL, sub_424130, &g_592af0, 0);
    }
    if (FAILED(hr))
        COMM_ERROR(hr);
    return hr;
}
/* EnumSessions callback: adds a session to g_591650. */
// FUNCTION: 0x00424040
BOOL FAR PASCAL sub_424040(LPCDPSESSIONDESC2 desc, LPDWORD timeOut, DWORD flags, LPVOID context) {
    if (flags & DPESC_TIMEDOUT)
        return FALSE;
    if (context)
        return FALSE;
    if (flags & DPESC_TIMEDOUT) /* tested twice in the original */
        return FALSE;
    if (g_591e34 < MAX_SESSIONS) {
        g_591650[g_591e34].guidInstance = desc->guidInstance;
        g_591650[g_591e34].playerCount = (short)desc->dwCurrentPlayers;
        g_591650[g_591e34].maxPlayers = (short)desc->dwMaxPlayers;
        g_591650[g_591e34].hostId = desc->dwUser1;
        g_591650[g_591e34].user2 = desc->dwUser2;
        g_591650[g_591e34].joinable = !(desc->dwFlags & DPSESSION_JOINDISABLED);
        strcpy(g_591650[g_591e34].name, desc->lpszSessionNameA);
        g_591e34++;
    }
    return TRUE;
}
/* EnumPlayers callback: adds a player to the session given as context. */
// FUNCTION: 0x00424130
BOOL FAR PASCAL sub_424130(DPID id, DWORD playerType, LPCDPNAME name, DWORD flags, LPVOID context) {
    Session *session = (Session *)context;
    SessionPlayer *player;

    if (!session)
        return FALSE;
    if (session->playerCount == MAX_NET_PLAYERS)
        return FALSE;
    player = &session->players[session->playerCount];
    player->id = id;
    if (name->lpszShortNameA)
        strcpy(player->name, name->lpszShortNameA);
    session->playerCount++;
    return TRUE;
}
