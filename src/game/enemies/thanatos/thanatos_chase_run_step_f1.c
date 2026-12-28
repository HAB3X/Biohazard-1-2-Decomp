/* FILE 1 ONLY | game > enemies > thanatos > thanatos_chase_run_step_f1.c */
/* Thanatos's chase at a run in File 1. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"
#include "thanatos_chase_run_step_f1_decls.h"
#include "enums/act_thanatos.h"


/* Action 6, step 1: Thanatos runs after its target, with an attack planned (act[3]). Runs once a frame. The parts, in
   act[2]:
   - 0 (255: a fresh start, which plans the attack and tells the other players): start the run, or part 3 when the
     target is behind it;
   - 1: run. Another player in reach becomes the target and is leapt at; Thanatos_ShouldLeaveForTarget sends it to
     roam (action 1, step 4) instead; and once the planned attack reaches (filter_kind_by_distance), attacks 1 and 2 go
     to part 2, attack 3 to part 5;
   - 2: stop running, then roam (action 1, step 0);
   - 3, 4: turn half round, then run;
   - 5: run on to the next frame of the stride it can leap from (14, 30 or 44), then leap with a cry (sound 51);
   - 6: the leap carries it forward from frame 36, slower and slower, until its motion's event ends it
     (Thanatos_ChooseNext).
   In parts 0, 1 and 5 it steers as the walk step does.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_ChaseRunStep(Thing *t) {
    ThanatosRecord *r = (ThanatosRecord *)t;
    f32 dist;

    switch (t->act[2]) {
    case 0xFF:
        t->act[3] = D_0023B2D0[random_number(1) & 7];
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        t->onRoute = 0;
        if (Enemy_IsInView((Actor *)t, &r->goal.x, 0x7FF8) == 0) {
            t->act[2] = 3;
            t->contactFlags |= 1; /* left out of hits and collision */
            Thanatos_SetMotion(t, THANATOS_MOTION_TURN_ROUND, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks((Actor *)t);
            return;
        }
        if (D_00707EA6[3] != (u16)t->layers[0].motion) {
            or_primary_motion_track_flags_82((DrawObjFull *)t);
            Thanatos_SetMotion(t, THANATOS_MOTION_RUN, 0, 0.0f, 10.0f);
        }
        t->contactFlags = 0;
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
            if (t->targetIndex != gSharedLoopCounter
                && Enemy_NoticesIfRunHere(t, &gPlayers[gSharedLoopCounter],
                       CHASE_STRIKE_ANGLE, 0, CHASE_STRIKE_RANGE)) {
                gThanatosTarget = (Thing *)&gPlayers[gSharedLoopCounter];
                t->target = gThanatosTarget;
                t->targetIndex = gSharedLoopCounter;
                t->act[2] = 5;
                return;
            }
        }
        if (Thanatos_ShouldLeaveForTarget(t)) {
            t->act[0] = THANATOS_ACT_ROAM;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        switch ((u8)filter_kind_by_distance(t, t->act[3])) {
        case 1:
        case 2:
            t->act[2] = 2;
            Thanatos_SetMotion(t, THANATOS_MOTION_RUN_STOP, 0, 0.0f, 5.0f);
            Actor_ClearTrackRestartMarks((Actor *)t);
            t->contactFlags |= 1; /* left out of hits and collision */
            return;
        case 3:
            t->act[2] = 5;
            break;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[0] = THANATOS_ACT_ROAM;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        return;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 4 / gFrameStep;
            Thanatos_SetMotion(t, THANATOS_MOTION_RUN, 0, 0.0f, 10.0f);
        }
        return;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= -0x8000; /* half a turn: the motion has turned its body round */
            t->contactFlags = 0;
        }
        return;
    case 5: {
        u16 frame;

        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        frame = (u16)(u32)t->layers[0].frame & 0x7FFE;
        if (frame == 14 || frame == 30 || frame == 44) {
            t->act[2]++;
            t->contactFlags |= 1; /* left out of hits and collision */
            r->leap[2] = 6.0f;
            t->accel[2] = -0.3f;
            request_spatial_actor_sound_bank12((DrawObjFull *)t, 51, 0);
            Thanatos_SetMotion(t, THANATOS_MOTION_LEAP, 0, 16.0f, 10.0f);
            Actor_ClearTrackRestartMarks((Actor *)t);
            return;
        }
        break;
    }
    case 6:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (t->motionTracks[0].event & 0x40) {
            Thanatos_ChooseNext(t);
            return;
        }
        if (t->layers[0].frame >= 36.0f) {
            if (r->leap[2] > 0.0f) {
                t->rootMove[2] += r->leap[2];
                r->leap[2] += t->accel[2];
            }
        }
        return;
    }
    if (Thanatos_IsPathToTargetBlocked(t, gThanatosTarget->kind)) {
        if (t->onRoute != 0) {
            if (--t->timer1 <= 0 || r->stuckFrames >= CHASE_STUCK_FRAMES) {
                dist = 0.0f;
            } else {
                gThanatosDx = r->goal.x - t->pos[0];
                gThanatosDz = r->goal.z - t->pos[2];
                dist = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
            }
        } else {
            dist = 0.0f;
        }
        if (dist <= CHASE_NODE_NEAR) {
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
            t->turnSpeed, 0x6AA4, 1);
    }
}
