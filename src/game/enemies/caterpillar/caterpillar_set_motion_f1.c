// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > caterpillar > caterpillar_set_motion_f1.c */
/* The giant caterpillar (enemy type 10): starting a motion. */

#include "common.h"
#include "thing.h"
#include "gamma_hunter_f1.h"
#include "caterpillar_init_f1.h"

void start_motion_on_unmarked_tracks(Thing *t, s16 motion,
    u32 blend, f32 start);

/* Starts motion from frame start, with a blend of that many frames. The empty loop only leaves the number of motion
   layers in gCaterpillarLoop.
   File 1 only. */
void Caterpillar_SetMotion(Thing *t, s32 motion, f32 start, f32 blend) {
    for (gCaterpillarLoop = 0; gCaterpillarLoop < t->anims->per; gCaterpillarLoop++) {
    }
    start_motion_on_unmarked_tracks(t, motion, blend, start);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}
