/* BOTH GAMES | include > effect_follow_then_fall_off_decls.h */
#ifndef EFFECT_FOLLOW_THEN_FALL_OFF_DECLS_H
#define EFFECT_FOLLOW_THEN_FALL_OFF_DECLS_H

#include "common.h"
#include "effect.h"
#include "effect_parts.h"
#include "effect_child_pose.h"
#include "game_types.h"

/* What the effect is doing once it is set up (Obj250L.act[1]). */
enum FollowStep {
    FOLLOW_STEP_WAIT = 0,       /* not shown yet */
    FOLLOW_STEP_APPEAR = 1,     /* shown; its motion starts */
    FOLLOW_STEP_RIDE = 2,       /* moves with its owner */
    FOLLOW_STEP_FALL = 3        /* the owner is gone: the rest of its motion plays */
};

#define FOLLOW_PART_LIFT 40.0f      /* how far above their place the parts are drawn while it appears and falls */
#define FOLLOW_PUSH_TO_CAMERA 15.0f /* how far toward the camera the parts are drawn while it rides on its owner */

void Effect_Free(Obj250L *e);
void Eff_StepBoneFollow65Children(Obj250L *e);

void Effect_FollowThenFallOff(Obj250L *e);
#endif
