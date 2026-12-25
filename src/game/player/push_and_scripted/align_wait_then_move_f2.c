/* FILE 2 ONLY | game > player > push and scripted > align_wait_then_move_f2.c */
/* Characters, File 2: walk to a spot, wait there, then walk on.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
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
#include "task.h"
#include "align_wait_then_move_f2_decls.h"
#include "enums/condition.h"

/* A character walks to a set spot and heading, waits there, then walks on a set distance and stands.

   What the player sees: the character steps into place, pauses, walks forward a little and stops.
   When the game runs it: once a frame while the character is in action 1, step 0x61 (File 2's step table,
   action_tables_f2.c).
   In: o, the character. standPos and standHeading are the spot; the wait there is in frames at 30 a second (the
   character's wait setting, kept at unkAEA, which scenes set to 60, 2 seconds, or 0 for no wait; it counts down by one
   a frame); walkOn is the distance to walk after, in game units. Out:
   nothing; at the end it stands in the normal action.

   The pieces, by the number in act[3] (act[2] is left to Char_StepToDoorSpot, which counts its own walking pieces
   there):
        0, 1  walk to the spot
        2     snap exactly onto the spot; with a wait, start the standing animation 0x2051
        3     wait
        4     walk on until the distance is covered; then stand
   What others see it doing: motion kind 0x38 ("being moved to a spot") on the way, then 0x40 (not named yet).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_AlignWaitThenMoveF2(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
        o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF; /* its no-hit timer at "never runs out" (NO_HIT_FOREVER): nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        /* What others see it doing: 0x38, "being moved to a spot (a door's, or one a script gives)". */
                o->motionKind = 0x38;
        o->unkD10[0] = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        o->act[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    case 1:
        /* Walk on to the spot. */
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[3] = 2;
            o->motionKind = 0x40; /* what others see it doing: number 0x40 (not named yet) */
        }
        break;
    case 2:
        /* There: stand exactly on the spot, facing its way. */
        o->motionKind = 0x40; /* what others see it doing: number 0x40 (not named yet) */
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->rot[1] = o->moveHeading;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[2] = 0;
        o->moveSum[2] = o->walkOn;
        o->timer0 = o->unkAEA;
        if (o->timer0 == 0) {
            o->act[3] = 4;
            break;
        }
        o->act[3]++;
                /* The standing animation 0x2051, blended in over 16 animation frames in danger, 8 otherwise. The blend
                   is given
           as a negative number (as in Char_StepDoorHit): the animation code takes its size and marks the layer for a
           second way of blending (layer flag 0x10; what it changes on screen is not known yet). */
        Char_StartMotion(o, 0x2051, 0.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 3:
        /* Wait, one frame at a time. */
        if (o->timer0 == 0) {
            o->act[3]++;
        } else {
            o->timer0--;
        }
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    case 4:
        /* Walk on, taking each frame's step off the distance left. */
        Char_StepWalk(o);
        o->moveSum[2] -= o->rootMove[2];
        if (o->moveSum[2] <= 0.0f) {
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            /* Back to action 1 (moving about normally), standing. */
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        break;
    }
}
