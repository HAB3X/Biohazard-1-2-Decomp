/* FILE 2 ONLY | include > actor_swell_by_keys_f2.h */
#ifndef ACTOR_SWELL_BY_KEYS_F2_H
#define ACTOR_SWELL_BY_KEYS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"

/* A key: how big at which frame. */
typedef struct {
    f32 value;
    s32 frame;
} SizeKey;

extern u8 gOptionsHalfRate[];
extern SizeKey *gSwellKeyLists[];    /* one table for each direction */
extern f32 gSwellStartSize;
extern f32 gSwellFullRed;

s32 Task_Free();

void Task_SwellActorByKeys(ActorF2 *t);

extern SizeKey D_00715CD0[];
extern SizeKey D_00716460[];
extern SizeKey D_00716BF0[];

#endif
