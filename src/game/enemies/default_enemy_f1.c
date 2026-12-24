/* FILE 1 ONLY | game > enemies > default_enemy_f1.c */
/* An enemy that only stands there: no behaviour of its own, one motion. */

#include "common.h"
#include "thing.h"
#include "gamma_hunter_f1.h"

void Enemy_StartMotionOnAllTracks(Thing *t, s32 motion, f32 start, f32 blend);

/* Runs the enemy for a frame: the first time it appears in motion 0x64, after that the motion runs on.
   File 1 only. */
void start_motion_0x64_then_advance(Thing *t) {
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}
