/* course.h -- choosing a course */

#ifndef COURSE_H
#define COURSE_H

#include "draw2d.h"
#include "menu.h"

extern s16 g_4705c8[];
extern s16 g_4705d8[];
extern s16 g_4705e8[];
extern u8 g_470618;
extern s32 g_4706b8;
extern s32 g_519b60;
extern s32 g_519b98;
extern image_t *g_frontend_519c4c;
extern panel_t g_frontend_519d38;
extern panel_t g_frontend_519d78;
extern panel_t g_frontend_519db8;
extern panel_t g_frontend_519df8;
extern panel_t g_frontend_519e38;
extern u8 g_frontend_519e78;
extern u8 g_frontend_519e79;
extern u8 g_course_519e7e;
extern u8 g_frontend_51a84b;
extern u8 g_frontend_51a84c;
extern char g_592b0c[];

s32 sub_437f60(void);
void sub_4386f0(char *text, s32 first);
void sub_4387e0(char *text, s32 i);
s32 sub_438b40(s16 x, s16 y);
void sub_4390b0(void);
void sub_4391b0(s32 event);
s32 sub_4397e0(s32 group);
s32 sub_439810(void);
void sub_439e50(void);
void sub_43a110(void);
s32 sub_43a2d0(void);
s32 sub_43a2f0(void);

#endif
