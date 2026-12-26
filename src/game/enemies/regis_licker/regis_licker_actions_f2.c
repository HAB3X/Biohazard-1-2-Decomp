/* FILE 2 ONLY | game > enemies > regis licker > regis_licker_actions_f2.c */
/* The Regis Licker (enemy type 20), File 2: its collapse when it dies, and starting its animations.

   Games: File 2 only.
   Versions: Japanese. */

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


/* Down, step 0: the Regis Licker collapses.

   What the player sees: it plays its dying animation (0x14) to the end, then lies dead (0x11).
   When the game runs it: once a frame while it is in action 4, step 0.
   In: t, the licker. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RegisLicker_CollapseStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 0x14, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 0x11, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Plays one of the Regis Licker's animations: starts it if it is not the one playing, otherwise moves it on by one
   frame.

   In: t, the licker; motion, the animation's number; start, the frame to start at. Out: nothing. The holding animation
   (6) starts 16 frames back; while idling (action 1) a new animation blends in over 10 frames; otherwise it starts at
   once.
   When the game runs it: each frame of its steps that play an animation. Blending mixes the old and new animation over
   a number of frames so the change looks smooth; the -16 the game passes for the holding animation starts it 16 frames
   back instead (how the game reads a negative blend is not checked yet).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}

/* Starts the first animation of a Regis Licker that has just been set up: lying dead (0x11) if it starts dead (action
   4), else its resting animation (0).
   When the game runs it: once, when the room sets it up (RegisLicker_InitF2).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RegisLicker_StartFirstMotion(Thing *t) {
    if (t->act[0] == 4) {
        Enemy_StartMotionF2(t, 0x11, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    } else {
        Enemy_StartMotionF2(t, 0, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}
