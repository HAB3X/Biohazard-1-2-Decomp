/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_pick_target_f1.c */
/* Mutant shark Neptune (type 26), File 1: making a player that is in action 21 its target. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "caterpillar_init_f1.h"

extern void *gNeptuneTarget;

s32 Char_IsMotionKind21To24(DrawObjFull *o);

/* Makes the first of the four players that is in action 21 the shark's target; returns 1 when there is one.
   File 1 only. */
s32 Neptune_TargetPlayerInAction21(Thing *t) {
    s16 i;
    DrawObjFull *o;

    for (i = 0; i < 4; i++) {
        o = &gPlayers[i];
        if (Char_IsMotionKind21To24(o) != 0) {
            t->targetIndex = i;
            gNeptuneTarget = o;
            t->target = o;
            return 1;
        }
    }
    return 0;
}
