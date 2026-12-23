/* character.h -- drawing the character select screen */

#ifndef CHARACTER_H
#define CHARACTER_H

#include "draw2d.h"
#include "menu.h"
#include "text.h"

extern image_t g_character_5176ec;
extern textBox_t g_character_517774;
extern textBox_t g_character_517798;
extern textBox_t g_character_5177bc;
extern panel_t g_character_5177e0;
extern panel_t g_character_517820;
extern panel_t g_character_517860;
extern panel_t g_character_5178a0;
extern u8 g_character_5178e0;  /* state to draw while moving */
extern u8 g_character_5178e1;  /* state */
extern u8 g_character_5178e2;  /* state after moving */
extern u16 g_character_5178e4; /* player being saved */
extern u16 g_character_5178e6; /* delay */
extern u8 g_character_5178e8;
extern s32 g_character_5178ec; /* yes or retry is selected */
extern s32 g_character_5178f0;

void sub_44a800(void);
s32 sub_44a930(void);
void sub_44ad70(void);
void sub_44adc0(void);

#endif
