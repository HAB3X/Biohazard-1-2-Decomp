// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > caterpillar > caterpillar_set_motion_f1.c */
/* The giant caterpillar (enemy type 10), File 1: starting one of its motions.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamma_hunter_f1.h"
#include "caterpillar_init_f1.h"

void start_motion_on_unmarked_tracks(Thing *t, s16 motion,
    u32 blend, f32 start);

/* Starts one of the caterpillar's motions (a row of its motion table): from frame "start", easing in from the old
   motion over "blend" frames. It goes through start_motion_on_unmarked_tracks, which starts the motion on each of the
   model's animation layers that is not marked to be left alone; File 1's caterpillar marks none, so in practice every
   layer.

   When the game runs it: whenever the caterpillar starts a new motion. In: t, the caterpillar; motion, the row;
   start and blend. Out: nothing. Code note: the empty loop does nothing in the game but count up to the number of
   animation layers (it leaves that number in gCaterpillarLoop); the original has it, so it stays.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_SetMotion(Thing *t, s32 motion, f32 start, f32 blend) {
    for (gCaterpillarLoop = 0; gCaterpillarLoop < t->anims->per; gCaterpillarLoop++) {
    }
    start_motion_on_unmarked_tracks(t, motion, blend, start);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}
