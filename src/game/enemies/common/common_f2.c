/* FILE 2 ONLY | game > enemies > common > common_f2.c */
/* What enemies share, File 2's own copies: the dispatcher of the enemy types' motion events and the looping motion. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "alpha_hunter_actions.h"
#include "game_enemies_common_decls.h"

void start_motion_on_all_tracks_set_two(DrawObjFull *o, s32 motion, f32 start, f32 blend);

/* Runs the callback for a visible object's kind, if the kind has one.
   File 2 only. */
void Enemy_RunMotionEvents(Thing *t, f32 speed) {
    void (*f)(Thing *, f32);

    if (t->visible != 0) {
        f = D_00718320[t->kind];
        if (f != NULL) {
            f(t, speed);
        }
    }
}

/* Starts motion 0x64 on all tracks in its first phase and steps the animation in its second.
   File 2 only. */
void Enemy_PlayLoopingMotion(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        start_motion_on_all_tracks_set_two(o, 0x64, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
