/* task.h -- small jobs run once a frame during a race */

#ifndef TASK_H
#define TASK_H

#include "car.h"
#include "sheet.h"
#include "racehud.h"
#include "sprite.h"

#define MAX_TASKS       30

/* Task ids */
#define TASK_START          1
#define TASK_2              2
#define TASK_OUT            3
#define TASK_4              4
#define TASK_WIN            5
#define TASK_BLINK_SPRITE   6
#define TASK_BANNER_7       7
#define TASK_CALL           8
#define TASK_FINISH         9
#define TASK_10             10
#define TASK_BLINK_TILE     12
#define TASK_BANNER_24      24

/* The members after next belong to the task and differ with run. Their names are guesses. */
typedef struct task_s
{
    u16         id;                 /* 0x00 */
    s16         unk_2;              /* 0x02 */
    void        (*run)(struct task_s *task);    /* 0x04 */
    struct task_s *next;            /* 0x08 */
    union
    {
        struct                      /* TASK_START, TASK_4 */
        {
            s16     timer;          /* 0x0c */
        } count;
        struct                      /* TASK_OUT, TASK_WIN, TASK_BANNER_7, TASK_BANNER_24 */
        {
            screenPoint_t pos;        /* 0x0c */
            s16     velX;           /* 0x10 256 = one pixel a frame, until the banner leaves */
            s16     velY;           /* 0x12 */
            struct icon_s  *sprite;        /* 0x14 */
            s16     timer;          /* 0x18 counts up */
            s16     player;         /* 0x1a */
        } banner;
        struct                      /* TASK_BLINK_SPRITE */
        {
            s32     frame;          /* 0x0c */
            s32     altFrame;       /* 0x10 */
            struct icon_s  *sprite;        /* 0x14 */
            s16     unk_18;         /* 0x18 */
            s16     timer;          /* 0x1a */
        } blink;
        struct                      /* TASK_BLINK_TILE */
        {
            s16     x;              /* 0x0c */
            s16     y;              /* 0x0e */
            s32     state;          /* 0x10 */
            s16     timer;          /* 0x14 */
        } tile;
        struct                      /* TASK_CALL */
        {
            void    (*call)(s32 arg);   /* 0x0c */
            s16     timer;          /* 0x10 */
            s32     arg;            /* 0x14 */
        } delayed;
        struct                      /* TASK_FINISH */
        {
            s16     timer;          /* 0x0c */
            s32     followed;       /* 0x10 */
            s16     follow;         /* 0x14 */
        } finish;
        struct                      /* TASK_10 */
        {
            sheet_t *sheet;         /* 0x0c */
            SVECTOR unk_10;         /* 0x10 */
            SVECTOR start;          /* 0x18 */
            SVECTOR objectStart;    /* 0x20 */
            s32     steps;          /* 0x28 */
            s32     step;           /* 0x2c */
            s32     object;         /* 0x30 index into g_4cdcf8 */
            s32     unk_34;         /* 0x34 */
            s32     moving;         /* 0x38 */
        } mover;
        struct                      /* TASK_2 */
        {
            s16     timer;          /* 0x0c */
            car_t   *car;           /* 0x10 the car that won the point */
            s32     unk_14;         /* 0x14 */
        } point;
        struct                      /* sub_426e60; not seen being started yet */
        {
            s16     timer;          /* 0x0c */
            s16     frame;          /* 0x0e */
            car_t   *car;           /* 0x10 */
            sprite_t *sprite;       /* 0x14 */
        } spin;
    } u;
} task_t;                           /* 0x3c */

extern task_t *g_freeTasks;                     // 0x00516830
extern task_t *g_tasks;                         // 0x00516834
extern s32 g_freeTaskCount;                     // 0x00516848
extern task_t g_taskPool[MAX_TASKS];            // 0x005200d0

#endif
