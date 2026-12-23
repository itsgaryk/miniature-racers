/* Results table helpers (0x43c830 - 0x43cd1d). Unit boundaries are not established. */
#include <string.h>
#include "table.h"

/* Distance between two rows. The original computes it at run time. */
#define ROW_SIZE ((int)&g_473580->unk_29a8[1] - (int)&g_473580->unk_29a8[0])

/* Bubble sort of fixed-size records: swaps while compare(a[i], a[j]) > 0.
 * The array is passed as an integer address; a char * base does not match. */
void sub_43c830(int base, int count, unsigned int size, CompareFn compare)
{
    int i, j;
    unsigned int k;
    char tmp;

    for (i = 0; i < count; i++) {
        for (j = count - 1; j > i; j--) {
            if (compare((void *)(base + i * size), (void *)(base + j * size)) > 0) {
                for (k = 0; k < size; k++) {
                    tmp = *(char *)(base + j * size + k);
                    *(char *)(base + j * size + k) = *(char *)(base + i * size + k);
                    *(char *)(base + i * size + k) = tmp;
                }
            }
        }
    }
}

int sub_43c8f0(Entry *a, Entry *b)
{
    return a->unk_0 - b->unk_0;
}

int sub_43c900(Entry *a, Entry *b)
{
    return a->unk_4 - b->unk_4;
}

int sub_43c910(Entry *a, Entry *b)
{
    return g_473580->unk_43a[b->unk_a].unk_0 - g_473580->unk_43a[a->unk_a].unk_0;
}

int sub_43c960(Entry *a, Entry *b)
{
    return g_473580->unk_43a[b->unk_a].unk_2 - g_473580->unk_43a[a->unk_a].unk_2;
}

int sub_43c9b0(Entry *a, Entry *b)
{
    return a->unk_8 - b->unk_8;
}

int sub_43c9c0(Entry *a, Entry *b)
{
    return b->unk_8 - a->unk_8;
}

int sub_43c9d0(Entry *a, Entry *b)
{
    return a->unk_9 - b->unk_9;
}

/* Sort by unk_0 or unk_4 depending on unk_6b. */
void sub_43c9e0(void)
{
    if (g_473580->unk_6b == 1)
        sub_43c830((int)g_473580->unk_29a8, g_50d2b4,
                   ROW_SIZE,
                   (CompareFn)sub_43c8f0);
    else
        sub_43c830((int)g_473580->unk_29a8, g_50d2b4,
                   ROW_SIZE,
                   (CompareFn)sub_43c900);
}

void sub_43ca40(void)
{
    sub_43c830((int)g_473580->unk_29a8, g_50d2b4,
               (ROW_SIZE),
               (CompareFn)sub_43c910);
}

void sub_43ca70(void)
{
    sub_43c830((int)g_473580->unk_29a8, g_50d2b4,
               (ROW_SIZE),
               (CompareFn)sub_43c960);
}

void sub_43caa0(void)
{
    sub_43c830((int)g_473580->unk_29a8, g_50d2b4,
               (ROW_SIZE),
               (CompareFn)sub_43c9b0);
}

void sub_43cad0(void)
{
    sub_43c830((int)g_473580->unk_29a8, g_50d2b4,
               (ROW_SIZE),
               (CompareFn)sub_43c9c0);
}

void sub_43cb00(void)
{
    sub_43c830((int)g_473580->unk_29a8, g_50d2b4,
               (ROW_SIZE),
               (CompareFn)sub_43c9d0);
}

/* Sort rows two at a time. */
void sub_43cb30(void)
{
    sub_43c830((int)g_473580->unk_29a8, g_50d2b4 / 2,
               (ROW_SIZE) * 2,
               (CompareFn)sub_43cb60);
}

int sub_43cb60(Entry *a, Entry *b)
{
    return g_473580->unk_297e[(unsigned char)(b->unk_a >> 1)] -
           g_473580->unk_297e[(unsigned char)(a->unk_a >> 1)];
}

void sub_43cba0(void)
{
    sub_43c830((int)g_473580->unk_29a8, g_50d2b4 / 2,
               (ROW_SIZE) * 2,
               (CompareFn)sub_43c9b0);
}

/* Copy a string, turning spaces and control characters into spaces. */
void sub_43cbd0(char *src, char *dst)
{
    while (*src) {
        *dst = *src <= ' ' ? ' ' : *src;
        dst++;
        src++;
    }
    *dst = 0;
}

/* Format a time in hundredths of a second as mm.ss.cc. */
void sub_43cbf0(int time, char *buf)
{
    unsigned char hundredths, seconds, minutes;

    if (time == TIME_NONE) {
        strcpy(buf, "--.--.--");
        return;
    }
    hundredths = time % 100;
    seconds = time / 100 % 60;
    minutes = time / 100 / 60;
    sprintf(buf, "%02lu.%02u.%02u", minutes, seconds, hundredths);
}

/* The time to beat for the current mode and course. */
int sub_43cc70(void)
{
    if (!g_473580->unk_6d) {
        switch (g_473580->unk_6c) {
        case 2:
            return sub_45cc20(g_473580->unk_2974, g_473580->unk_2975);
        case 11:
            if (g_473580->unk_6b == 1)
                return g_473580->unk_2a28[g_473580->unk_72].unk_20;
            return g_473580->unk_2a28[g_473580->unk_72].unk_30;
        default:
            if (g_473580->unk_6b == 1)
                return g_473580->unk_2a28[g_473580->unk_72].unk_0;
            return g_473580->unk_2a28[g_473580->unk_72].unk_10;
        }
    }
    return g_473580->unk_29a4;
}
