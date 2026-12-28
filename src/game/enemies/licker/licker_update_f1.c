/* FILE 1 ONLY | game > enemies > licker > licker_update_f1.c */
/* The licker's update each frame in File 1. */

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
#include "camera.h"
#include "ctrl.h"
#include "message.h"
#include "map_state.h"
#include "enemy.h"
#include "job.h"
#include "savedtarget.h"
#include "licker_update_f1_decls.h"
#include "enums/act_licker.h"
#include "enums/scenario.h"
#include "surface_walker.h"
#include "enemy_knock.h"
#include "knockback.h"


/* match: level 4 keeps the licker's pointer and the hit byte in the original's saved registers; at the file's own level
   7 instructions differ. */
#pragma optimization_level 4
/* Runs the licker for one frame, in this order: its target's distance and direction; a hit it took; the step it is in;
   its movement, unless the step placed it itself (skipRootMotion); in Hellfire the pitch of the slope under it; shaking
   from blows; and moving over to another surface when it walks into one (on the floor or ceiling) or past the edge of
   its wall. Then it is kept under the ceiling and, on a wall, 50 units off the floor and the ceiling, its matrix is
   built, and the other players are told what changed.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_Update(Thing *t) {
    SurfaceWalker *w = (SurfaceWalker *)t;
    DrawObjFull *target;
    u8 hit;

    w->floorY = t->floorY;
    if (t->prevAct[0] == 0 && t->act[0] != 0) {
        w->ceiling = D_0047092C[0];
        if (t->posture == SURFACE_CEILING) {
            t->pos[1] = w->ceiling;
        }
    }
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(LickerAngles4 *)t->prevRot = *(LickerAngles4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = Licker_GetHeadingToPoint(t, target->pos) - t->rot[1];
    }
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        hit = Licker_TakeHit(t);
        if (hit != 0) {
            if (hit == 1) {
                Licker_SetStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    gLickerActions[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        Licker_ApplyMotionMovement((DrawObjFull *)t);
    } else {
        memset(t->vel, 0, sizeof(t->vel));
    }
    if (gOptionsScenario[0] == SCENARIO_HELLFIRE) {
        Licker_PitchToSlope(t);
    }
    if (t->posture == SURFACE_WALL) {
        t->moveFlags |= 4; /* for this frame: nothing can hit it */
    }
    Enemy_AddToHittableList(t);
    Enemy_RunKnockbacks(t, D_006DBC98, ENEMY_KNOCKS(t));
    if (t->posture != SURFACE_FLOOR) {
        t->noFloor = 1;
    }
    if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION) {
        /* The steps it can change surface in.
           match: listed as in the original, though 9 and under takes in most; without the extra ones the code is 9
           instructions shorter. */
        if (t->act[1] == 1 || t->act[1] == 17 || t->act[1] == 5 || t->act[1] <= 6 || t->act[1] == 7 ||
            t->act[1] <= 9 || t->act[1] == 11 || t->act[1] == 12) {
            if (t->act[2] != 0) {
                /* Just after a change of surface, the sideways crawls (motions 10 and 11) do not count while
                   they carry it back. */
                if (!(t->prevAct[1] == LICKER_STEP_CHANGE_SURFACE &&
                        ((t->motion == 10 && !(t->rootMove[0] < 0.0f)) ||
                            (t->motion == 11 && t->rootMove[0] <= 0.0f)))) {
                    switch (t->posture) {
                    case SURFACE_FLOOR:
                        Licker_StepOntoWallAhead(t);
                        break;
                    case SURFACE_WALL:
                        Licker_FollowSurfaceEdge(t);
                        break;
                    case SURFACE_CEILING:
                        Licker_StepOntoWallAhead(t);
                        break;
                    }
                }
            }
        }
    }
    if (t->posture == SURFACE_CEILING && t->pos[1] > w->ceiling) {
        t->pos[1] = w->ceiling;
    }
    if (t->act[1] != LICKER_STEP_CHANGE_SURFACE) {
        if (t->posture == SURFACE_WALL) {
            if (t->pos[1] < 50.0f + w->floorY) {
                t->pos[1] = 50.0f + w->floorY;
            } else if (t->pos[1] > w->ceiling - 50.0f) {
                t->pos[1] = w->ceiling - 50.0f;
            }
        }
        Licker_BuildMatrixAndMove(t);
    }
    Enemy_SendChangedMessage(t, t->tellOthers);
    /* match: the answer changes nothing, but the original asks; without the test 6 instructions differ, and
       without the call the code is 3 instructions shorter. */
    if (is_session_submode_1_or_2() == 1) {
        return;
    }
}
#pragma optimization_level reset
