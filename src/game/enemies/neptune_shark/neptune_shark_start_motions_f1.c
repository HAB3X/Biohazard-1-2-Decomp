// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_start_motions_f1.c */
/* The mutant shark Neptune (enemy type 26), File 1: starting its animations.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamma_hunter_f1.h"
#include "neptune_shark.h"

void start_motion_on_unmarked_tracks(Thing *t, s16 motion, u32 blend, f32 start);

/* Starts one of the shark's animations at a chosen frame, on the animation layers not marked to start over; then marks
   every layer to start over.

   When the game runs it: whenever one of its steps changes animation.
   In: t, the shark; motion, the animation's number; blend, over how many frames to fade into it; unused, never read;
   start, the frame to start at. Out: nothing. The empty loop at the top is the original's and does nothing.
   start_motion_on_unmarked_tracks (targeting_interest_and_waits.c) starts the animation on each layer whose
   "start over" mark is not set.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_StartMotion(Thing *t, s32 motion, u32 blend, s32 unused, f32 start) {
    for (gNeptuneLoop = 0; gNeptuneLoop < t->anims->per; gNeptuneLoop++) {
    }
    start_motion_on_unmarked_tracks(t, motion, blend, start);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}
