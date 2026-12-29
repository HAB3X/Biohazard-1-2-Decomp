/* FILE 1 ONLY | include > room_light_fade_task_f1_decls.h */
#ifndef ROOM_LIGHT_FADE_TASK_F1_DECLS_H
#define ROOM_LIGHT_FADE_TASK_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    f32 v[2];
} Point2;

typedef struct {
    u8 pad0[0x30];
    f32 falloff;        /* 0x30: 0 is off */
} FadeLight;

typedef struct LightFadeTask {
    u8 pad0[8];
    u8 state;           /* 0x08 */
    u8 pad9[3];
    s16 timeA;          /* 0x0C */
    s16 timeB;          /* 0x0E */
    u8 pad10[0x24 - 0x10];
    FadeLight *aux;     /* 0x24: from the second set's auxiliary records */
    FadeLight *primary; /* 0x28 */
} LightFadeTask;

extern f32 D_00239CA8;
extern Point2 D_0023A8F8;
extern Point2 D_0023A900;
void bezier_point_xz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out);
s32 func_006808F0(u8 *light);
s32 Light_FreeSlot(void *l);
s32 Task_Free(void *p);
#endif
