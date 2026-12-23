/* Run-length recording and playback of one stream of input bytes. */
#include "netgame2.h"

void sub_41DB30(void)
{
    InputRecord *src = &g_53A650;
    InputRecord *dst = &g_53AE2C;

    src->time = -1;
    src->pos = 0;
    g_5169A8.playCount = 0;
    src->track = -1;
    g_5169A8.recCount = 0;
    dst->time = -1;
    dst->pos = 0;
    dst->track = -1;
}

/* NONMATCHING: operand order of two compares, one load scheduled later */
void sub_41DB70(void)
{
    int i;
    InputRecord *src = &g_53A650;
    InputRecord *dst = &g_53AE2C;

    if (src->track == g_50D2B8 && (g_473580->field_29A2 != 0 || g_473580->field_6D != 1)) {
        if (src->time != -1 && (dst->time == -1 || src->time < dst->time)) {
            for (i = 0; i < src->pos; i++)
                dst->data[i] = src->data[i];
            if (src->pos <= RECORD_SIZE - 3) {
                dst->data[src->pos] = 0;
                dst->data[src->pos + 1] = 0xFF;
            }
            dst->time = src->time;
            dst->track = src->track;
            g_5169A8.playing = 1;
        }
    } else {
        dst->time = -1;
        sub_40DA20(g_522E08);
        g_5169A8.playing = 0;
    }
    src->track = g_50D2B8;
    g_5169A8.playCount = 0;
    src->pos = 0;
    g_5169A8.recCount = 0;
    src->time = 0;
    dst->pos = 0;
    g_5169A8.recValue = 0;
    g_5169A8.playValue = 0;
}

void sub_41DC80(int value)
{
    if (g_5169A8.recValue != value)
        sub_41DCD0(value, g_5169A8.recCount);
    else if (g_5169A8.recCount == 0xFE)
        sub_41DCD0(value, g_5169A8.recCount);
    else
        g_5169A8.recCount++;
    if (g_522CB8)
        g_53A650.time = g_522DD4;
}

void sub_41DCD0(int value, u16 repeat)
{
    if (g_53A650.pos >= RECORD_SIZE - 3) {
        g_53A650.data[g_53A650.pos] = 0;
        g_53A650.data[g_53A650.pos + 1] = 0xFF;
    } else {
        g_53A650.data[g_53A650.pos] = value;
        g_53A650.data[g_53A650.pos + 1] = repeat;
        g_53A650.pos += 2;
    }
    g_5169A8.recCount = 0;
    g_5169A8.recValue = value;
}

int sub_41DD30(void)
{
    u8 repeat;

    if (g_53AE2C.time == -1)
        return 0;
    repeat = g_53AE2C.data[g_53AE2C.pos + 1];
    if (repeat == 0xFF)
        return 0;
    if (repeat == g_5169A8.playCount) {
        g_5169A8.playCount = 0;
        g_5169A8.playValue = g_53AE2C.data[g_53AE2C.pos];
        g_53AE2C.pos += 2;
    } else {
        g_5169A8.playCount++;
    }
    return g_5169A8.playValue;
}

void sub_41DDA0(void)
{
    g_53A650.time = -1;
    g_53A650.pos = 0;
    g_53A650.track = g_53AE2C.track;
}
