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
