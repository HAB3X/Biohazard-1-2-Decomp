/* FILE 2 ONLY | include > char_step_helpers_f2.h */
#ifndef CHAR_STEP_HELPERS_F2_H
#define CHAR_STEP_HELPERS_F2_H

/* What nearly every step of a character in File 2 does: starting a step, standing again, easing over to a spot.
   grabbed.h has start_step and stand_again for the files of both games. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "effect.h"
#include "actor_f2.h"
#include "enums/actor_type.h"
#include "enums/condition.h"
#include "model.h"
#include "motion_ref.h"

extern f32 kGpTwoPi;
void Char_SaveStart();
void Char_SendUpdate();
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
void Actor_SetTrackRestartMarks();
void or_primary_motion_track_flags_82();
s32 Char_TakeMotionChange();
s32 Char_StepToDoorSpot();
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, MotRef *ref);
s8 Actor_AdvanceMotionTracks(DrawObjFull *, f32);
s32 is_session_offline();
void EvFlag_PutAsOurs(s32 id, s32 on);
s32 flCalcTransVelocity(f32, f32, f32 *, FlBone *);
void interpolate_position_smooth(f32 *, f32 *, f32 *, f32, f32);
void Angle_Ease(s16 *, s16 *, s16 *, f32, f32);

#define MOTION_STAND 0x2050     /* the standing animation */

/* Lets the character stand again (action 1, moving about), the standing animation blended in over `blend` frames.
   Games: Both games.
   Versions: Japanese. */
static inline void stand_again(DrawObjFull *o, f32 blend) {
    o->motionKind = 0;
    o->actionFlags &= ~1; /* it is no longer tilting to the ground */
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, MOTION_STAND, 0.0f, blend);
    Actor_SetTrackRestartMarks(o);
}

/* Stops the animation from moving the character this frame: clears the move of its root bone.
   Games: Both games.
   Versions: Japanese. */
static inline void stop_root(DrawObjFull *o) {
    o->rootMove[0] = 0.0f;
    o->rootMove[1] = 0.0f;
    o->rootMove[2] = 0.0f;
}

/* How a step's animation blends in from walking: over 16 frames in danger, else over 8. The number is negative, which
   asks for the game's other way to blend (it sets flag 0x10 of the motion track; what that changes is not known).
   File 2 only. */
static inline f32 Char_GetBlendByCondition(DrawObjFull *o) {
    if (o->condition == CONDITION_DANGER) {
        return -16.0f;
    }
    return -8.0f;
}

/* Starts a step of an action from its first part, and notes where the character stands as it begins.
   Games: Both games.
   Versions: Japanese. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* How long a character takes to ease over to a goal, in frames: a third of a second. */
#define EASE_FRAMES (gOptions.halfRate ? 10 : 20)

/* Begins to ease over from here to the goal. While a character eases over, moveStart and moveHeading hold the goal,
   moveSum and easeHeading hold where it began, and timer3 the frames left. (Going through a door uses the same members
   for other things, and is where their names come from.)
   File 2 only. */
static inline void start_ease(DrawObjFull *o) {
    *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
    o->easeHeading = o->rot[1];
    o->timer3 = EASE_FRAMES;
}

/* Puts the character at the goal.
   File 2 only. */
static inline void place_at_goal(DrawObjFull *o) {
    *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
    o->rot[1] = o->moveHeading;
}

/* Eases the character on to the goal, a frame a call; at the last one it stands there.
   File 2 only. */
static inline void ease_to_goal(DrawObjFull *o) {
    f32 frames;

    if (o->timer3 != 0) {
        frames = EASE_FRAMES;
        o->timer3--;
        interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, frames - (f32)o->timer3, frames);
        Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, frames - (f32)o->timer3, frames);
        stop_root(o);
        if (o->timer3 == 0) {
            place_at_goal(o);
        }
    }
}

/* Makes the spot of the action the goal, at the height we are at.
   File 2 only. */
static inline void goal_from_spot(DrawObjFull *o) {
    o->moveStart[0] = o->standPos[0];
    o->moveStart[2] = o->standPos[2];
    o->moveStart[1] = o->pos[1];
    o->moveHeading = o->standHeading;
}

/* Moves the goal by `v`, a distance given as the character will face at the goal (z is ahead of it). `v` itself is
   turned to the room's directions on the way, so the caller cannot use it again.
   File 2 only. */
static inline void add_to_goal(DrawObjFull *o, f32 *v) {
    flvecRotY(v, kGpTwoPi * (f32)(s32)(u16)o->moveHeading / 65536.0f);
    /* match: added as points; as arrays Char_WalkToSpotAndWaitThere is 6 instructions too long. */
    ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
    ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
    ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
}

#endif
