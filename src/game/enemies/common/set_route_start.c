/* BOTH GAMES | game > enemies > common > set_route_start.c */
/* An enemy type with only two actions: its frame.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "actord.h"
#include "game_enemies_common_decls.h"

void Char_RotatedDisplacement(void *o);

/* Runs one frame of an enemy that has two actions (the table D_0023B018): even action numbers run the first, odd ones
   the second.

   In: t, the enemy. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void Enemy_RunActionByParity(Thing *t) {
    /* Keep last frame's place and turn. Nothing can hit it, and partners ignore it (enemy flags 0x301). */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x14;
    t->noFloor = 0;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x301;
    D_0023B018[t->act[0] & 1](t); /* run the action */
    if (t->skipRootMotion == 0) {
        Char_RotatedDisplacement(t); /* move by what the animation says */
    }
}
