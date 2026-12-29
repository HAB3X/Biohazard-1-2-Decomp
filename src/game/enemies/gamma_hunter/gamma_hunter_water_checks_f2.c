// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_water_checks_f2.c */
/* File 2's gamma hunter: in and out of the water. */

#include "common.h"
#include "gamma_hunter_water_checks_f2.h"

/* Starts a leap or a lunge when the water's edge lies between the gamma hunter and its target, or now and then on land.
   Returns 1 when it started one, else 0; GammaHunter_ChooseAction, which calls it, then picks something else. The
   target must be ahead (within a quarter turn).
   - It is in the water and the target is not in deep water. Within 200 units it attacks from the water: step 0 at a
     target more than 50 units above the surface, step 1 (the lunge) at a lower one. Farther away it leaps (move step 6)
     once timer2 has passed 6 seconds.
   - The target is in deep water and it is on land: it leaps when the target is nearly straight ahead and the way there
     is blocked by an edge it can leap from (the walls' flags 0x48).
   - Otherwise, on land: it leaps one time in two at a target over 200 units away, once timer2 has passed 2 seconds. */
s32 GammaHunter_TryLeapByWater(ActorF2 *o) {
    s8 how;
    ActorF2 *who = o->target;
    s32 did = 0;
    f32 up;
    Vec3 to;
    s32 hit;

    if (who == NULL) {
        return 0;
    }
    if (o->targetAngle > 0x4000 || o->targetAngle < -0x4000) {
        return 0;
    }
    if (who->motionKind == 0x31) {
        how = 2;
    } else if (who->inWater != 0 && who->floorKind == 3) {
        how = 1;
    } else {
        how = 0;
    }
    if (o->inWater != 0 && how != 1) {
        if (o->targetDist < 200.0f) {
            up = who->pos[1] - o->waterY;
            if (who->unkBB8 & 0x8DC8) {
                return 0;
            }
            if (!(up <= 50.0f)) {
                GammaHunter_StartAction(o, 2, 0);
                did = 1;
            } else if (up < 50.0f) {
                if (Enemy_BothOnUnmarkedFloor(o) != 0) {
                    GammaHunter_StartAction(o, 2, 1);
                    did = 1;
                }
            }
        } else if (o->timer2 > 360 / gFrameStep) {
            GammaHunter_StartAction(o, 1, 6);
            did = 1;
        }
    } else if (o->inWater == 0 && how == 1) {
        if (o->targetAngle < 0x2000 && o->targetAngle > -0x2000) {
            to = *(Vec3 *)who->pos;
            to.y = o->pos[1];
            Coll_IsBlockedOnGrid0(o->pos, (f32 *)&to, 0x20FFFF, 0, &hit);
            if (hit & 0x48) {
                GammaHunter_StartAction(o, 1, 6);
                did = 1;
            }
        }
    } else if (o->inWater == 0) {
        if (o->timer2 > 120 / gFrameStep && !(o->targetDist <= 200.0f) && (random_number(1) & 1)) {
            GammaHunter_StartAction(o, 1, 6);
            did = 1;
        }
    } else if (o->inWater == 0 && how == 0 && o->wallFlags != 0) {
        if (!(flAbs(who->pos[1] - o->pos[1]) < 50.0f) && o->targetAngle < 0x2000 && o->targetAngle > -0x2000) {
            GammaHunter_StartAction(o, 1, 6);
            did = 1;
        }
    }
    return did;
}
