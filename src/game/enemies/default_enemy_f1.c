/* FILE 1 ONLY | game > enemies > default_enemy_f1.c */
/* An enemy type with no behaviour of its own, File 1: it only stands there playing one animation.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamma_hunter_f1.h"

void Enemy_StartMotionOnAllTracks(Thing *t, s32 motion, f32 start, f32 blend);

/* Runs, for one frame, an enemy whose type has no update of its own: on its first frame it is shown and starts
   animation 0x64 (number 100); after that the animation just plays on.

   When the game runs it: once a frame for each such enemy; it is the first ("Default") entry of File 1's table of
   enemy updates (update_slots_f1.c), used for every type the table gives no row of its own. You see it stand and play
   that one animation.
   In: t, the enemy. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void start_motion_0x64_then_advance(Thing *t) {
    /* Every frame: walls do not stop it, nothing can hit it, and partners ignore it. */
    t->moveFlags = 0x17;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 0;
    t->enemyFlags |= 0x301;
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1; /* drawn */
        Enemy_StartMotionOnAllTracks(t, 0x64, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    default:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}
