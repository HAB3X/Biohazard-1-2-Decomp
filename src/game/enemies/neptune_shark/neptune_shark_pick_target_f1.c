/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_pick_target_f1.c */
/* The mutant shark Neptune (enemy type 26), File 1: finding a player to chase.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "caterpillar_init_f1.h"

extern void *gNeptuneTarget;

s32 Char_IsMotionKind21To24(DrawObjFull *o);

/* Looks for a player in motion kinds 21 to 24 (probably: in the water; the "21" in the name is the first of them) and
   makes the first one found the shark's target. The target is kept in two places: gNeptuneTarget, which the shark's
   other functions read, and the shark's own target.

   When the game runs it: each frame of swimming and chasing. In: t, the shark. Out: 1 when there is such a player, 0
   when none.
   Name: worked out from what it does (the name is old: it tests motion kinds, not an action).

   Games: File 1 only.
   Versions: Japanese. */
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
