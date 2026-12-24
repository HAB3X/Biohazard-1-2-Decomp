/* FILE 2 ONLY | game > enemies > common > common_f2.c */
/* What enemies share, File 2's own copies: running an enemy type's animation events, and playing one animation over and
   over.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "alpha_hunter_actions.h"
#include "game_enemies_common_decls.h"

void start_motion_on_all_tracks_set_two(DrawObjFull *o, s32 motion, f32 start, f32 blend);

/* Runs the "animation events" of one enemy: the sounds and effects tied to frames of its animations (a footstep, a
   growl). Each enemy type has its own function for this in the table D_00718320; a type without one does nothing.

   In: t, the enemy; speed, how fast its animation is playing. Out: nothing. An enemy that is not drawn is skipped.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunMotionEvents(Thing *t, f32 speed) {
    void (*f)(Thing *, f32);

    if (t->visible != 0) {
        f = D_00718320[t->kind];
        if (f != NULL) {
            f(t, speed);
        }
    }
}

/* Plays animation 0x64 over and over: piece 0 starts it, piece 1 keeps it going.

   In: o, the enemy. Out: nothing.

   How the games differ: File 1's copy is in player_bearings.c.

   Games: File 2 only.
   Versions: Japanese. */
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
