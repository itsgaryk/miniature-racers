/* Smacker video playback. */
#include <stdio.h>
#include "video.h"

/* FUNCTION: 0x0045ccc0 */
s32 sub_45ccc0(void)
{
    return g_47546c;
}

/* FUNCTION: 0x0045ccd0 */
u32 sub_45ccd0(void)
{
    return g_475468->FrameNum;
}

/* FUNCTION: 0x0045cce0 */
void sub_45cce0(void)
{
    if (g_47546c) {
        SmackClose(g_475468);
        g_47546c = 0;
    }
    g_475474 = -1;
}

/* FUNCTION: 0x0045cd10 */
int sub_45cd10(void)
{
    int paletteChanged = 0;
    char message[0x34];

    SmackSoundCheck();
    if (g_4cd878)
        return 0;
    if (SmackWait(g_475468))
        return 0;
    if (g_475470 && g_475468->NewPalette) {
        u8 *rgb;
        PALETTEENTRY *entry;
        int i;

        g_47563c++;
        rgb = g_475468->Palette;
        entry = (PALETTEENTRY *)g_5940e8;
        for (i = 0; i < 0xff; i++, rgb += 3) {
            entry[i].peRed = rgb[2];
            entry[i].peGreen = rgb[1];
            entry[i].peBlue = rgb[0];
        }
        paletteChanged = 1;
    }
    SmackDoFrame(g_475468);
    if (g_4734c8 && g_475474 != -1)
        sub_443170(g_475474);
    if (g_475468->Frames - g_475468->FrameNum == 1) {
        g_475474 = -1;
        g_47546c = 0;
        sprintf(message, "finished stream changed palettes %d\n", g_47563c);
        SmackClose(g_475468);
        return paletteChanged;
    }
    if (!g_4cd878) {
        SmackNextFrame(g_475468);
        if (g_475468->FrameNum == g_4cd87c)
            g_4cd878 = 1;
    }
    return paletteChanged;
}

/* FUNCTION: 0x0045d000 */
void sub_45d000(s32 *phrase)
{
    if (g_4cd874) {
        if (phrase[0])
            SmackGoto(g_475468, phrase[0] - 10);
        else
            SmackGoto(g_475468, phrase[0]);
        g_4cd87c = phrase[1] - 10;
        g_4cd878 = 0;
    }
}

/* FUNCTION: 0x0045d050 */
s32 sub_45d050(void)
{
    return g_4cd878;
}

/* FUNCTION: 0x0045d060 */
int sub_45d060(void *directSound)
{
    if (directSound) {
        g_4cd874 = 1;
        return SmackSoundUseDirectSound(directSound);
    }
    g_4cd874 = 0;
    return 1;
}
