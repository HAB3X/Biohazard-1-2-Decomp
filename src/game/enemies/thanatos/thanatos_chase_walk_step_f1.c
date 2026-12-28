/* FILE 1 ONLY | game > enemies > thanatos > thanatos_chase_walk_step_f1.c */
/* Thanatos's chase at a walk in File 1. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"
#include "thanatos_chase_walk_step_f1_decls.h"
#include "enums/act_thanatos.h"


/* Action 6, step 0: Thanatos walks after its target. Runs once a frame. The parts, in act[2]:
   - 0 (255: a fresh start, which tells the other players): start the walk, or part 2 when the target is behind it;
   - 1: walk. It breaks into a run (step 1), with a randomly chosen attack planned (act[3]), at the first frame of its
     stride a run can start from, once the target is over 300 units away (func_006C21E0). It chooses again when its
     interest in the target drops under 250, attacks a target in reach, and goes to roam (action 1, step 4) when
     Thanatos_ShouldLeaveForTarget says so;
   - 2, 3: turn half round, then walk.
   It heads straight for the target. While something blocks the way it goes by the room's route points instead, and
   takes the next one when it is within 100 units of the last, has not got on for 30 frames, or 10 seconds have passed.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_ChaseWalkStep(Thing *t) {
    ThanatosRecord *r = (ThanatosRecord *)t;
    f32 runFrame;

    t->contactFlags |= 1; /* left out of hits and collision while it walks */
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        t->onRoute = 0;
        if (Enemy_IsInView((Actor *)t, &r->goal.x, 0x7FF8) == 0) {
            t->act[2] = 2;
            Thanatos_SetMotion(t, THANATOS_MOTION_TURN_ROUND, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks((Actor *)t);
            return;
        }
        if (D_00707EA6[0] != (u16)t->layers[0].motion) {
            Thanatos_SetMotion(t, THANATOS_MOTION_WALK, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        runFrame = (f32)func_006C21E0(t);
        if (runFrame) {
            t->act[1] = 1;
            or_primary_motion_track_flags_82((DrawObjFull *)t);
            Thanatos_SetMotion(t, THANATOS_MOTION_RUN, 0, runFrame, 10.0f);
            t->act[3] = D_0023B2D0[random_number(1) & 7];
            t->contactFlags = 0;
            return;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (t->interest[0][t->targetIndex] < 250) {
            Thanatos_ChooseNext(t);
            return;
        }
        if (Enemy_NoticesIfRunHere(t, gThanatosTarget, CHASE_STRIKE_ANGLE, 0, CHASE_STRIKE_RANGE)) {
            Thanatos_PickAttack(t);
            return;
        }
        if (Thanatos_ShouldLeaveForTarget(t)) {
            t->act[0] = THANATOS_ACT_ROAM;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 4 / gFrameStep;
            Thanatos_SetMotion(t, THANATOS_MOTION_WALK, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= -0x8000; /* half a turn: the motion has turned its body round */
        }
        return;
    }
    if (Thanatos_IsPathToTargetBlocked(t, gThanatosTarget->kind)) {
        if (t->onRoute != 0) {
            if (--t->timer1 <= 0 || r->stuckFrames >= CHASE_STUCK_FRAMES) {
                gThanatosDistance = 0.0f;
            } else {
                gThanatosDx = r->goal.x - t->pos[0];
                gThanatosDz = r->goal.z - t->pos[2];
                gThanatosDistance = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
            }
        } else {
            gThanatosDistance = 0.0f;
        }
        if (gThanatosDistance <= CHASE_NODE_NEAR) {
            t->node = t->nextNode;
            t->nextNode = Nav_NextPointInSight(t, t->targetIndex, &r->goal.x, gThanatosTarget->pos, t->pos);
            t->timer1 = CHASE_NODE_TICKS / gFrameStep;
        }
        t->onRoute = 1;
    } else {
        t->onRoute = 0;
        gThanatosDx = r->goal.x - t->pos[0];
        gThanatosDz = r->goal.z - t->pos[2];
        if (Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz) <= CHASE_NODE_NEAR) {
            t->node = t->nextNode;
            t->nextNode = Nav_NextPointInSight(t, t->targetIndex, &r->goal.x, gThanatosTarget->pos, t->pos);
            t->timer1 = CHASE_NODE_TICKS / gFrameStep;
        }
        r->goal.x = gThanatosTarget->pos[0];
        r->goal.z = gThanatosTarget->pos[2];
    }
    if (t->targetHidden != 0) {
        t->rot[1] += Enemy_TurnTowardPos(t, &r->goal,
            t->turnSpeed2, 0xE38, 0);
    } else {
        t->rot[1] += Enemy_TurnTowardPos(t, &r->goal,
            t->turnSpeed, 0x6AA4, t->unkC84);
    }
}
