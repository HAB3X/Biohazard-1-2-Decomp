/* FILE 2 ONLY | game > enemies > regis licker > regis_licker_actions_f2.c */
/* Regis Licker (type 20), File 2: its collapse when it dies, and File 2's own start of a motion and of its first
   motion. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "enums/act_regis_licker.h"

void RegisLicker_StartMotion(Thing *o, s32 motion, f32 start);


/* Action 4, step 0. Plays motion 0x14 to its end, then stays in motion 0x11 (lying dead).
   File 2 only. */
void RegisLicker_CollapseStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 0x14, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 0x11, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Starts a motion from a frame, blending -16 into motion 6 and 10 frames in action 1; a motion that is playing
   already plays on.
   File 2 only. */
void RegisLicker_StartMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (motion == 6) {
            blend = -16.0f;
        } else if (t->act[0] == REGIS_LICKER_ACT_RUN_IDLE_ACTION) {
            blend = 10.0f;
        }
        Enemy_StartMotionF2(t, motion, start, blend);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Starts the motion of a Regis Licker that has just been set up: lying dead (motion 0x11) in action 4, else motion
   0.
   File 2 only. */
void RegisLicker_StartFirstMotion(Thing *t) {
    if (t->act[0] == 4) {
        Enemy_StartMotionF2(t, 0x11, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    } else {
        Enemy_StartMotionF2(t, 0, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}
