// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_start_motions_f1.c */
/* Mutant shark Neptune (type 26): starting its motions. */

#include "common.h"
#include "thing.h"
#include "gamma_hunter_f1.h"
#include "neptune_shark.h"


void start_motion_on_unmarked_tracks(Thing *t, s16 motion,
                                                                                         u32 blend, f32 start);

/* Starts a motion. What is left of a loop over the motion layers does nothing.
   File 1 only. */
void start_motion_and_activate_banks(Thing *t, s32 motion, u32 blend, f32 start) {
    for (gNeptuneLoop = 0; gNeptuneLoop < t->anims->per; gNeptuneLoop++) {
    }
    start_motion_on_unmarked_tracks(t, motion, blend, start);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}
