/* task.h -- small jobs run once a frame during a race */

#ifndef TASK_H
#define TASK_H

#include "types.h"

#define MAX_TASKS       30

/* The members after next belong to the task and differ with run. */
typedef struct task_s
{
    u16         id;                 /* 0x00 */
    s16         unk_2;              /* 0x02 */
    void        (*run)(struct task_s *task);    /* 0x04 the parameter is not proven */
    struct task_s *next;            /* 0x08 */
    s16         timer;              /* 0x0c in most tasks */
    s16         unk_e;              /* 0x0e */
    s32         unk_10;             /* 0x10 */
    s32         unk_14;             /* 0x14 */
    s16         unk_18;             /* 0x18 */
    s16         unk_1a;             /* 0x1a */
    s32         unk_1c;             /* 0x1c */
    s16         unk_20;             /* 0x20 */
    s16         unk_22;             /* 0x22 */
    s32         unk_24;             /* 0x24 */
    s32         unk_28;             /* 0x28 */
    s32         unk_2c;             /* 0x2c */
    s32         unk_30;             /* 0x30 */
    s32         unk_34;             /* 0x34 */
    s32         unk_38;             /* 0x38 */
} task_t;                           /* 0x3c */

extern task_t *g_freeTasks;                     // 0x00516830
extern task_t *g_tasks;                         // 0x00516834
extern s32 g_freeTaskCount;                     // 0x00516848
extern task_t g_taskPool[MAX_TASKS];            // 0x005200d0

#endif
