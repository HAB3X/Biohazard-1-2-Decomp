/* BOTH GAMES | game > enemies > rat > rat_update.c */
/* The rat's frame: what runs for each rat once a frame.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "actord.h"
#include "game_enemies_common_decls.h"

void Char_RotatedDisplacement(void *o);

/* Runs one frame of a rat: it cannot be hit, then its current action runs and it moves as its animation says.

   When the game runs it: once a frame for each rat (the enemies' update table lists it for type 4).
   In: t, the rat. Out: nothing.

   The rat has two actions, in its table of actions (D_0023B018): 0 appear (Rat_SetUp) and 1 move about
   (Rat_RunMoveAction). Only whether the action number is odd or even counts, so any even number runs action 0 and any
   odd one action 1.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Rat_Update(Thing *t) {
    /* Keep last frame's place and turn. */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x14; /* movement flags for this frame: 4 nothing can hit it; 0x10 not known yet */
    t->noFloor = 0; /* it is kept on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x301; /* players' aim (1) and partners (0x200) skip it; 0x100 not known yet */
    D_0023B018[t->act[0] & 1](t); /* run the action */
    if (t->skipRootMotion == 0) {
        Char_RotatedDisplacement(t); /* move by what the animation says */
    }
}
