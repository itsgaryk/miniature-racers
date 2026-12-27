/* Compiled as the end of src/winmain.cpp, because these variables are private to it. */

/* Lets the main loop start the next frame at once, also when the clock has been set back. */
extern "C" void StartFrame(void)
{
    g_47bdd4 = g_58f864 - 40;
}
