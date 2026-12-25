/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter_choose_action.c */
/* Gamma hunter (type 23), both games: choosing its next action, starting an action and a motion, and starting to
   move about.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "gamma_hunter.h"
#include "enemy_update.h"
#include "enums/act_gamma_hunter.h"


s32 Enemy_BothOnUnmarkedFloor(Thing *t);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed); /* > 0: the motion has ended */

/* Picks the next action toward its target: idles when the target holds too little of its interest, otherwise walks
   on or attacks a target that is in reach, turning first when the target is well to the side.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_ChooseAction(Thing *t) {
    DrawObjFull *p = t->target;
    f32 dy;

    if (p == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        *(s16 *)t->unk10 = 0;
        GammaHunter_StartMoving(t);
        return;
    }
#ifdef VERSION_F2
    if (GammaHunter_TryStepByWater(t)) {
        return;
    }
#else
    if (select_actor_surface_variant_transition_from_target_geometry_candidate(t)) {
        return;
    }
#endif
    switch ((s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x3FFC, 0x11, 120.0f)) {
    case 1:
        t->act[0] = GAMMA_HUNTER_ACT_MOVE;
        t->act[1] = 4;
        break;
#ifndef VERSION_F2
    case 2:
        t->act[0] = GAMMA_HUNTER_ACT_MOVE;
        t->act[1] = 3;
        break;
#endif
    case 3:
        t->act[0] = GAMMA_HUNTER_ACT_MOVE;
        if (t->targetDist < 120.0f) {
            t->act[1] = 3;
        } else {
            t->act[1] = 4;
        }
        break;
    case 4:
        if (t->inWater) {
#ifdef VERSION_F2
            if (*(s16 *)t->unkC <= 0 && (s8)Enemy_BothOnUnmarkedFloor(t) && p->inWater) {
                t->act[0] = GAMMA_HUNTER_ACT_ATTACK;
                t->act[1] = 5;
            } else {
                t->act[0] = GAMMA_HUNTER_ACT_MOVE;
                t->act[1] = 3;
            }
#else
            if (*(s16 *)t->unkC <= 0 && !(p->status & 0x800000) && p->inWater) {
                t->act[0] = GAMMA_HUNTER_ACT_ATTACK;
                t->act[1] = 5;
            } else {
                t->act[0] = GAMMA_HUNTER_ACT_MOVE;
                t->act[1] = 3;
            }
#endif
        } else {
            dy = p->pos[1] - t->pos[1];
#ifdef VERSION_F2
            if (*(s16 *)t->unkC <= 0 && (s8)Enemy_BothOnUnmarkedFloor(t) &&
                p->hp <= p->maxHp / 4 && flAbs(dy) < 20.0f) {
                t->act[0] = GAMMA_HUNTER_ACT_ATTACK;
                t->act[1] = 3;
            } else if (t->targetDist < 120.0f && (p->motionKind == 0x31 || flAbs(dy) < 110.0f)) {
                t->act[0] = GAMMA_HUNTER_ACT_ATTACK;
                t->act[1] = 7;
            } else {
                t->act[0] = GAMMA_HUNTER_ACT_MOVE;
                t->act[1] = 3;
            }
#else
            if (*(s16 *)t->unkC <= 0 && p->hp <= p->maxHp / 4 && flAbs(dy) < 20.0f && !(p->status & 0x800000) &&
                (s8)Enemy_BothOnUnmarkedFloor(t)) {
                t->act[0] = GAMMA_HUNTER_ACT_ATTACK;
                t->act[1] = 3;
            } else if (t->targetDist < 120.0f && (p->motionKind == 0x31 || flAbs(dy) < 110.0f)) {
                t->act[0] = GAMMA_HUNTER_ACT_ATTACK;
                t->act[1] = 7;
            } else {
                t->act[0] = GAMMA_HUNTER_ACT_MOVE;
                t->act[1] = 3;
            }
#endif
        }
        break;
    default:
        t->act[0] = GAMMA_HUNTER_ACT_MOVE;
        t->act[1] = 3;
        break;
    }
    if (t->act[0] == GAMMA_HUNTER_ACT_MOVE && t->targetDist < 200.0f &&
        (t->targetAngle < -0x3000 || t->targetAngle > 0x3000)) {
        t->act[3] = t->act[1];
        t->act[1] = 5;
    }
    GammaHunter_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Starts the given action at the given step and sets that step's timers.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    GammaHunter_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Starts a motion, blending into it for a time that depends on the action and on the motion before it; a motion
   that is already playing plays on.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == GAMMA_HUNTER_ACT_MOVE) {
            if (cur == 14 && motion == 3) {
                blend = -10.0f;
            } else if (cur == 5 && motion == 3) {
                blend = -20.0f;
            } else if (motion == 3 && (cur == 9 || cur == 10)) {
                blend = 20.0f;
            } else if (cur == 3 && (motion == 9 || motion == 10)) {
                blend = 20.0f;
            } else if (cur == 3 && motion == 11) {
                blend = -10.0f;
            } else if (motion != 13 && motion != 14) {
                blend = 10.0f;
            }
        } else if (t->act[0] == GAMMA_HUNTER_ACT_ATTACK) {
            if (motion == 0x1B || motion == 0x16 || motion == 0x17 || motion == 0x1C) {
                blend = -4.0f;
            } else if (motion == 0x11) {
                blend = -14.0f;
                /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                or_primary_motion_track_flags_82(t);
            } else if (motion == 0x12) {
                blend = -16.0f;
                /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                or_primary_motion_track_flags_82(t);
            }
        } else if (t->act[0] == GAMMA_HUNTER_ACT_HURT && t->act[1] == 3) {
            if (motion == 0x2B) {
                blend = -16.0f;
                /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                or_primary_motion_track_flags_82(t);
            } else if (cur == 0x29 && motion == 0x33) {
                blend = 10.0f;
            }
        }
#ifdef VERSION_F2
        Enemy_StartMotionF2(t, motion, start, blend);
#else
        Enemy_StartMotion(t, motion, start, blend);
#endif
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/gamma_hunter/gamma_hunter_f2.c. */
/* Starts action 1: at step 0 (a pause), or, when it was already in step 0, at step 1 (walking) with a chance of 7
   in 10 in water and 9 in 10 on land.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in gamma_hunter_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_StartMoving(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == GAMMA_HUNTER_ACT_MOVE && t->act[1] == 0) {
        if (t->inWater != 0) {
            if (random_number(1) % 10 < 3) {
                t->nextStep = 0;
            } else {
                t->nextStep = 1;
            }
        } else {
            if (random_number(1) % 10 <= 0) {
                t->nextStep = 0;
            } else {
                t->nextStep = 1;
            }
        }
    } else {
        t->nextStep = 0;
    }
    t->act[0] = GAMMA_HUNTER_ACT_MOVE;
    t->act[1] = t->nextStep;
    GammaHunter_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}
