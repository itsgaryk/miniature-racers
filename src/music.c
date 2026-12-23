/* music.c -- CD audio, MIDI and volume, and the track scripts */

#include <stdio.h>

#include "music.h"
#include "racecamera.h"
#include "racesetup.h"

// FUNCTION: 0x0045e3b0
void sub_45e3b0(int script)
{
    g_race.unk_41c = 0;
    g_race.unk_418 = g_474d00[script];
}

// FUNCTION: 0x0045e3d0
void sub_45e3d0(void)
{
    g_race.unk_43c = 1;
}

// FUNCTION: 0x0045e3e0
void sub_45e3e0(void)
{
    g_race.unk_43c = 0;
}

// FUNCTION: 0x0045ece0
void sub_45ece0(int type)
{
    s16 index[8];
    s16 time[8];
    int count = 0;
    int sorted;
    int i;
    int next;

    for (i = 0; i < 8; i++)
    {
        if (g_4f7210[i].active && g_4f7210[i].type == type)
        {
            index[count] = count; /* BUG: the slot number i was probably meant */
            time[count] = g_4f7210[i].time;
            count++;
        }
    }
    do
    {
        sorted = 1;
        for (i = 0; i < count - 1; i++)
        {
            if (time[i + 1] < time[i])
            {
                s16 oldTime = time[i];
                s16 oldIndex = index[i];

                time[i] = time[i + 1];
                index[i] = index[i + 1];
                time[i + 1] = oldTime;
                index[i + 1] = oldIndex;
                sorted = 0;
            }
        }
    } while (!sorted);
    next = g_4f7210[0].time;
    for (i = 0; i < count; i++)
    {
        g_4f7210[index[i]].time = next;
        next += g_race.unk_434;
    }
}

// FUNCTION: 0x0045eda0
void sub_45eda0(void)
{
    int i;

    for (i = 0; i < g_race.carCount; i++)
    {
        car_t *car = &g_cars[i];

        if (!g_4f7210[i].active && !car->unk_150 && !car->unk_154)
        {
            sub_425a40(i);
        }
    }
}

// FUNCTION: 0x0045ee00
void sub_45ee00(void)
{
    switch (g_race.track)
    {
    case 32:
        g_sheetPool[13].road->directionMap = 0x5b;
        g_sheetPool[13].road->surfaceMap = 0xa1;
        break;
    case 35:
        g_sheetPool[8].road->directionMap = 0x5b;
        g_sheetPool[8].road->surfaceMap = 0xa1;
        break;
    }
}

// FUNCTION: 0x0045ee40
void sub_45ee40(void)
{
    switch (g_race.track)
    {
    case 32:
        g_sheetPool[13].road->directionMap = 0x5a;
        g_sheetPool[13].road->surfaceMap = 0xa0;
        break;
    case 35:
        g_sheetPool[8].road->directionMap = 0x5a;
        g_sheetPool[8].road->surfaceMap = 0xa0;
        break;
    }
}

// FUNCTION: 0x0045ee80
void sub_45ee80(void)
{
    g_47a574 = g_47a57c = -1;
}

// FUNCTION: 0x0045ee90
void sub_45ee90(void)
{
    MCI_GENERIC_PARMS params;

    if (g_47a574 != -1)
    {
        params.dwCallback = (DWORD)g_4cd860;
        mciSendCommandA(g_47a574, MCI_STOP, MCI_NOTIFY, (DWORD)&params);
    }
}

// FUNCTION: 0x0045eed0
int sub_45eed0(int tune)
{
    char path[512];
    MCI_OPEN_PARMSA open;
    MCI_PLAY_PARMS play;

    if (tune == 0)
    {
        return 0;
    }
    sub_45ee90();
    sprintf(path, "%s%s", g_4cd660, g_47a588[tune]);
    open.lpstrDeviceType = (LPCSTR)MCI_DEVTYPE_SEQUENCER;
    open.lpstrElementName = path;
    if (mciSendCommandA(0, MCI_OPEN, MCI_OPEN_TYPE_ID | MCI_OPEN_ELEMENT, (DWORD)&open))
    {
        return 0;
    }
    g_47a574 = open.wDeviceID;
    play.dwCallback = (DWORD)g_4cd860;
    if (mciSendCommandA(g_47a574, MCI_PLAY, MCI_NOTIFY, (DWORD)&play))
    {
        mciSendCommandA(g_47a574, MCI_CLOSE, 0, 0);
        g_47a574 = -1;
        return 0;
    }
    return 1;
}

// FUNCTION: 0x0045efa0
void sub_45efa0(void)
{
    MCI_GENERIC_PARMS params;

    params.dwCallback = 0;
    if (g_47a56c != -1)
    {
        mciSendCommandA(g_47a56c, MCI_STOP, 0, (DWORD)&params);
        if (g_47a56c != -1)
        {
            mciSendCommandA(g_47a56c, MCI_CLOSE, 0, 0);
        }
        if (g_47a568 != -1)
        {
            auxSetVolume(g_47a568, g_4cd864);
        }
        g_47a56c = -1;
        g_47a580 = 0;
    }
}

// FUNCTION: 0x0045f020
void sub_45f020(void)
{
    MCI_GENERIC_PARMS params;

    if (g_47a56c != -1 && g_47a580)
    {
        g_47a580 = 0;
        params.dwCallback = 0;
        mciSendCommandA(g_47a56c, MCI_STOP, 0, (DWORD)&params);
    }
}

// FUNCTION: 0x0045f060
void sub_45f060(int track)
{
    MCI_PLAY_PARMS play;

    if (g_game->mode != 4)
    {
        play.dwFrom = (u8)track;
        play.dwTo = g_47a5e4[track];
        play.dwCallback = (DWORD)g_4cd860;
        mciSendCommandA(g_47a56c, MCI_PLAY, MCI_NOTIFY | MCI_FROM | MCI_TO, (DWORD)&play);
        g_47a580 = 1;
        g_4cd86c = g_47a604[track] + g_58f864;
    }
}

// FUNCTION: 0x0045f0d0
void sub_45f0d0(void)
{
    WAVEOUTCAPSA caps;
    int i;
    int count;

    count = waveOutGetNumDevs();
    g_47a578 = -1;
    for (i = 0; i < count; i++)
    {
        waveOutGetDevCapsA(i, &caps, sizeof(caps));
        if (caps.dwSupport & WAVECAPS_VOLUME)
        {
            g_47a578 = i;
        }
    }
    if (g_47a578 != -1)
    {
        waveOutGetVolume((HWAVEOUT)g_47a578, &g_4cd65c);
        waveOutSetVolume((HWAVEOUT)g_47a578, 0x80008000);
    }
}

// FUNCTION: 0x0045f150
void sub_45f150(void)
{
    if (g_47a578 != -1)
    {
        waveOutSetVolume((HWAVEOUT)g_47a578, 0);
    }
}

// FUNCTION: 0x0045f170
void sub_45f170(void)
{
    if (g_47a578 != -1)
    {
        waveOutSetVolume((HWAVEOUT)g_47a578, 0x80008000);
    }
}

// FUNCTION: 0x0045f190
void sub_45f190(HWND window)
{
    AUXCAPSA caps;
    MCI_OPEN_PARMSA open;
    MCI_SET_PARMS set;
    int count;
    int i;

    g_4cd860 = window;
    g_47a568 = -1;
    sub_45f0d0();
    sub_45ee80();
    count = auxGetNumDevs();
    for (i = 0; i < count; i++)
    {
        if (auxGetDevCapsA(i, &caps, sizeof(caps)) == 0 &&
            (caps.wTechnology & AUXCAPS_CDAUDIO) && (caps.dwSupport & AUXCAPS_VOLUME))
        {
            g_47a568 = i;
            auxGetVolume(i, &g_4cd864);
            auxSetVolume(i, 0);
        }
    }
    sub_4133f0(g_4cd660, 0);
    open.lpstrDeviceType = "sequencer";
    if (mciSendCommandA(0, MCI_OPEN, MCI_OPEN_TYPE, (DWORD)&open) == 0)
    {
        g_47a570 = open.wDeviceID;
    }
    open.lpstrDeviceType = "cdaudio";
    if (mciSendCommandA(0, MCI_OPEN, MCI_OPEN_TYPE, (DWORD)&open) == 0)
    {
        g_47a56c = open.wDeviceID;
        set.dwTimeFormat = MCI_FORMAT_TMSF;
        if (mciSendCommandA(g_47a56c, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD)&set))
        {
            sub_45efa0();
        }
    }
}

// FUNCTION: 0x0045f290
void sub_45f290(WPARAM flags, int device)
{
    if (device != g_47a56c)
    {
        mciSendCommandA(device, MCI_CLOSE, 0, 0);
        if (device == g_47a574)
        {
            g_47a574 = -1;
        }
    }
}

// FUNCTION: 0x0045f2c0
void sub_45f2c0(void)
{
    if (g_47a570 != -1)
    {
        mciSendCommandA(g_47a570, MCI_CLOSE, 0, 0);
    }
    sub_45ee90();
    sub_45efa0();
    if (g_47a578 != -1)
    {
        waveOutSetVolume((HWAVEOUT)g_47a578, g_4cd65c);
    }
}

// FUNCTION: 0x0045f300
void sub_45f300(int volume)
{
    volume |= volume << 16;
    if (g_47a568 != -1)
    {
        auxSetVolume(g_47a568, volume);
    }
}

// FUNCTION: 0x0045f320
void sub_45f320(void)
{
    if (g_47a56c != -1 && g_58f864 > g_4cd86c)
    {
        sub_45f020();
    }
}

// FUNCTION: 0x0045f340
void sub_45f340(int track)
{
    switch (track)
    {
    case 4:
    case 5:
        g_4cd868 = 2;
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        g_4cd868 = 3;
        break;
    case 16:
    case 17:
        g_4cd868 = 4;
        break;
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
        g_4cd868 = 5;
        break;
    case 61:
    case 62:
        g_4cd868 = 6;
        break;
    case 63:
    case 64:
        g_4cd868 = 7;
        break;
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
        g_4cd868 = 8;
        break;
    default:
        g_4cd868 = -1;
        break;
    }
    if (g_4cd868 != -1)
    {
        sub_45f300(0x3000);
        sub_45f060(g_4cd868);
    }
}

// FUNCTION: 0x0045f420
void sub_45f420(void)
{
    overlay_t *overlay = &g_543ae0[g_592df8];
    int frames;
    int i;

    if (overlay->unk_11c == 0)
    {
        g_race.unk_41c = 0;
        g_race.unk_418 = g_474d00[overlay->state.unk_a];
        frames = 1;
        g_race.unk_1b4 = 1;
    }
    else
    {
        frames = overlay->unk_11c - overlay->state.rotation.pad;
    }
    overlay->unk_11c = overlay->state.rotation.pad;
    for (i = 0; i < frames; i++)
    {
        if (g_race.unk_41c > 0)
        {
            g_race.unk_41c--;
        }
        else if (g_race.camera.moving == 0 && g_race.unk_418 >= 0)
        {
            sub_45f4d0();
        }
        if (g_race.camera.moving)
        {
            sub_457f40(&g_race.camera);
        }
        sub_457b00(&g_race.camera);
    }
}

// FUNCTION: 0x0045f4d0
void sub_45f4d0(void)
{
    scriptCommand_t *command = &g_4746e8[g_race.unk_418++];

    switch (command->op)
    {
    case 0:
        if (command->d == 1)
        {
            g_race.camera.targetX = command->a;
            g_race.camera.targetY = command->b;
            g_race.camera.targetZ = command->c;
            g_race.camera.preset = 10000;
            g_race.camera.unk_5c = 1;
        }
        else
        {
            sub_457e20(command->a, command->b, command->c, 0, command->d);
            g_race.unk_1b4 = 0;
        }
        break;
    case 1:
        /* BUG: the second coordinate is offset by the third origin, not the second */
        sub_457e20(command->a + g_race.camera.targetX, command->b + g_race.camera.targetZ, command->c + g_race.camera.targetZ, 0,
                   command->d);
        break;
    case 3:
        g_race.unk_418 = -1;
        break;
    case 4:
        g_race.unk_41c = command->d;
        break;
    case 5:
        g_race.unk_1b4 = 0;
        break;
    case 6:
        g_race.unk_418 = -1;
        break;
    case 7:
        g_race.unk_1b4 = 0;
        sub_457e20(command->a, command->b, command->c, 1, command->d);
        break;
    case 8:
        sub_4578d0(&g_race.camera, command->a, command->b, command->c, command->d);
        break;
    case 11:
        sub_4579a0(&g_race.camera, command->a, command->b, command->c);
        break;
    case 14:
        sub_41d070(command->d, 0, 0, 0x80, 0);
        break;
    case 16:
        if (command->d)
        {
            if (g_race.unk_43c)
            {
                g_race.unk_43c = 0;
                sub_427a80();
            }
        }
        else
        {
            if (!g_race.unk_43c)
            {
                g_race.unk_43c = 1;
                sub_427a30();
            }
        }
        break;
    }
}
