/* FILE 1 ONLY | game > enemies > gamma hunter > select_actor_surface_variant_transition_from_f1.c */
/* File 1's gamma hunter at the water's edge: whether it leaps in, out or across the room, or lunges from the water. */

#include "gamma_hunter_actions.h"
#include "options.h"
#include "select_actor_surface_variant_transition_from_f1_decls.h"
#include "enums/scenario.h"
#include "enums/act_gamma_hunter.h"


/* Starts a leap or a lunge when the water's edge lies between the gamma hunter and its target, or now and then on land.
   Returns 1 when it started one, else 0; GammaHunter_ChooseAction then picks something else. The target must be ahead
   (within a quarter turn).
   - It is in deep water and the target is not. Within 200 units it attacks from the water: step 0 at a target more than
     50 units above the surface, step 1 (the lunge) at a lower one. Room 10 of Decisions, Decisions always takes step 0,
     and room 6 never does. Farther away it leaps (move step 6) once timer2 has passed 6 seconds.
   - The target is in deep water and it is not: it leaps when the target is nearly straight ahead and the way there is
     blocked by an edge it can leap from (the walls' flags 0x848).
   - Neither is in the water: it leaps one time in two at a target over 200 units away, once timer2 has passed 2
     seconds.
   Name: a guess from what it does, not checked.
   Games: File 1 only.
   Versions: Japanese. */
s32 GammaHunter_TryLeapByWater(Thing *t) {
    Vec3 to;
    s32 hit;
    DrawObjFull *target = t->target;
    s32 started = 0;
    s8 targetWhere;
    s32 noStepUp;

    if (target == NULL) {
        return 0;
    }
    if (t->targetAngle > 0x4000 || t->targetAngle < -0x4000) {
        return 0;
    }
    if (target->motionKind == 0x31) {
        targetWhere = TARGET_CROUCHED;
    } else if (target->inWater != 0 && target->floorKind == 3) {
        targetWhere = TARGET_IN_DEEP_WATER;
    } else {
        targetWhere = TARGET_ON_LAND;
    }
    if (t->inWater != 0 && targetWhere != TARGET_IN_DEEP_WATER) {
        if (t->targetDist < 200.0f) {
            f32 dy = target->pos[1] - t->waterY;
            noStepUp = 0;
            if (target->status & 0x2000000) {
                return 0;
            }
            if (gOptions.scenario == SCENARIO_DECISIONS_DECISIONS && gOptions.room == 6) {
                noStepUp = 1;
            }
            if (gOptions.scenario == SCENARIO_DECISIONS_DECISIONS && gOptions.room == 10) {
                GammaHunter_StartAction(t, GAMMA_HUNTER_ACT_ATTACK, 0);
                started = 1;
            } else if (dy > 50.0f && !noStepUp) {
                GammaHunter_StartAction(t, GAMMA_HUNTER_ACT_ATTACK, 0);
                started = 1;
            } else if (dy < 50.0f) {
                if (!(target->status & 0x800000)) {
                    GammaHunter_StartAction(t, GAMMA_HUNTER_ACT_ATTACK, 1);
                    started = 1;
                }
            }
        } else if (t->timer2 > 360 / gFrameStep) {
            GammaHunter_StartAction(t, GAMMA_HUNTER_ACT_MOVE, 6);
            started = 1;
        }
    } else if (t->inWater == 0 && targetWhere == TARGET_IN_DEEP_WATER) {
        if (!(t->targetAngle >= 0x2000 || t->targetAngle <= -0x2000)) {
            to = *(Vec3 *)target->pos;
            to.y = t->pos[1];
            Coll_IsBlockedOnGrid0(t->pos, &to.x, 0x20FFFF, 0, &hit);
            if (hit & 0x848) {
                GammaHunter_StartAction(t, GAMMA_HUNTER_ACT_MOVE, 6);
                started = 1;
            }
        }
    } else if (t->inWater == 0) {
        if (t->timer2 > 120 / gFrameStep && t->targetDist > 200.0f && (random_number(1) & 1)) {
            GammaHunter_StartAction(t, GAMMA_HUNTER_ACT_MOVE, 6);
            started = 1;
        }
    /* match: this never runs, for the branch above takes every case on land; without it the code
       is 26 instructions shorter. */
    } else if (t->inWater == 0 && targetWhere == TARGET_ON_LAND && t->wallFlags != 0) {
        if (!(flAbs(target->pos[1] - t->pos[1]) < 50.0f) &&
            !(t->targetAngle >= 0x2000 || t->targetAngle <= -0x2000)) {
            GammaHunter_StartAction(t, GAMMA_HUNTER_ACT_MOVE, 6);
            started = 1;
        }
    }
    return started;
}
