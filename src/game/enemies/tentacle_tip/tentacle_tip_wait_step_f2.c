/* FILE 2 ONLY | game > enemies > tentacle tip > tentacle_tip_wait_step_f2.c */
/* File 2 code that has no folder of its own yet: one step of the tentacle tip (it waits, then chooses its next
   action). */
#include "common.h"
#include "thing.h"
#include "vu0.h"
#include "gamma_hunter_f1.h"
#include "game_not_sorted_yet_f2_decls.h"

void Variant_KeepOrPickMotion(Thing *t, s32 motion, f32 start);

/* Starts motion 0, counts down the tentacle tip's wait and then chooses its next action or turn toward its target.
   File 2 only. */
void TentacleTip_WaitStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1: {
        s16 n = t->timer1 - 1;

        t->timer1 = n;
        if (n < 0) {
            TentacleTip_ChooseAction(t);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
    }
}
