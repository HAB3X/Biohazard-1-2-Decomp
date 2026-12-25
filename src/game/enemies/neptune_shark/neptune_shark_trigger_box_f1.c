/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_trigger_box_f1.c */
/* The mutant shark Neptune (enemy type 26), File 1: looking for a player beside the pool, and keeping the shark at the
   water's surface.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "caterpillar_init_f1.h"
#include "avatar_scene_f1_decls.h"

extern DrawObjFull *gNeptuneTarget;

s32 Char_IsMotionKind21To24(DrawObjFull *o);

/* Looks for a player standing in the shark's trigger box: the strip beside the pool (x 1000 to 1200, z 5700 to 7800).

   When the game runs it: each frame while the hidden shark waits (Neptune_WaitForPlayerStep).
   In: t, the shark. Out: 1 when a player is there (the first found becomes the shark's target); if none, 1 when mark
   0x20 of the byte D_00306500 is set and 0 otherwise. What that byte is and what sets the mark is not known yet: with
   it set the shark leaps with no player in the box. Players in motion kinds 21 to 24 (probably: in the water) are
   passed over. The loop goes through the four players. Places are in game units.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Neptune_FindPlayerInTriggerBox(Thing *t) {
    s16 i;
    DrawObjFull *o;

    for (i = 0; i < 4; i++) {
        o = &gPlayers[i];
        if (Char_IsMotionKind21To24(o) == 0 && !(o->pos[2] < 5700.0f) && o->pos[2] <= 7800.0f &&
            !(o->pos[0] <= 1000.0f) && o->pos[0] < 1200.0f) {
            t->targetIndex = i;
            gNeptuneTarget = o;
            t->target = o;
            return 1;
        }
    }
    return (D_00306500[0] & 0x20) != 0;
}

/* Keeps the shark at the water's surface (height -1280) on every frame where no action took charge of its height.

   When the game runs it: at the end of each frame, from Neptune_Update. In: t, the shark. Out: nothing. Neptune_Update
   sets noFloor to 0x63 (99) at the start of each frame; an action that moves the shark up or down sets it to
   something else, and then this leaves the height alone.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_ForceDepth(Thing *t) {
    if (t->noFloor == 0x63) {
        t->pos[1] = -1280.0f;
    }
}
