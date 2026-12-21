/* FILE 1 ONLY | game > enemies > leechman > leechman_steps_f1.c */
/* Leechman (type 27), File 1 only: the steps and actions of the leechman. File 2's parts list holds no leechman, so
 * this code is built for File 1 alone. Not proven: whether File 2 has no leechman or the build lacks it.
 *
 * Its actions (D_006D6F20, called by Leechman_Update) are 0 Init, 1 moving, 2 attacking, 3 hurt, 4 down and 5 hidden.
 * One function runs each action and calls the step in act[1] from a table:
 *   Action 1: 0 IdleStep, 1 ListenStep, 2 TurnWhileIdleStep, 3 WalkAlongRouteStep, 4 WaitStep, 6 TurnInPlaceStep,
 *     7 LungeStep, 10 TakeItemStep, 12 LeaveRoomStep, 15 GlideStep (steps 5, 8, 9, 11, 13 and 14 are not decompiled).
 *   Action 2 (Leechman_Attack): 1 GrabAttackStep (steps 0, 2 and 3 are not decompiled).
 *   Action 3 (Leechman_Hurt): 0 Flinch.
 *   Action 4 (Leechman_Down): 0 LieDownStep, 1 GetUpStep, 2 LieStillStep, 3 GetUpAfterLieStillStep, 4 HoldTurnedStep,
 *     5 PlayTurnedMotionStep, 6 HoldTurnedOtherWayStep, 7 PlayTurnedOtherWayMotionStep.
 *   Action 5 (Leechman_Hidden): 0 StayHidden, 2 WaitToEmergeStep, 3 EmergeAtSpawnPoint, 4 HideForAWhileStep.
 * It can leave its room and come out again in another one, at one of the points D_006FC040 has for it. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "leechman.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "zonerec.h"
#include "effect.h"
#include "relation.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"
#include "hit_shapes.h"

extern u8 gFrameStep;
u8 Leechman_FindTargetOrItem(Thing *t);
void Leechman_NoticeTarget(Thing *t);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void remove_type3200_and_route_operation_four_candidate(u8 a);
void Effect_SetupMotionTracks(Thing *t, s32 motion, f32 start,
                                                                              f32 blend);
extern void (*jtbl_006D6F90[])(Thing *t);
extern void (*jtbl_23A890)(Thing *t);

void Enemy_ForgetTargets(Thing *t);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
extern void (*jtbl_006D6F80[])(Thing *t);
extern void (*jtbl_006D6FB0[])(Thing *t);
extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;
extern s8 gRoomLeechmanPointCounts[];
extern f32 *D_006FC040[];

/* The members of the phase counters' task and of the enemy it belongs to that object.h does not name yet. */
typedef struct PhaseView {
    u8 pad0[0x28];
    struct PhaseView *unk28;
    u8 pad2C[0xD24 - 0x2C];
    f32 unkD24;
    f32 unkD28;
} PhaseView;

/* Plays its first idle motion, then chooses its next idle step when the motion ends or a target appears.
   File 1 only. */
void Leechman_ListenStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 1, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            Leechman_ChooseIdleStep(t);
        } else if (Leechman_FindTargetOrItem(t)) {
            Leechman_NoticeTarget(t);
        }
        break;
    }
}

/* Waits in idle; when its wait ends it chooses between attacking, approaching and waiting again.
   File 1 only. */
void Leechman_WaitStep(Thing *t) {
    FIELD(t, s16, VER(0xD2E, 0xD46))++;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (--t->timer1 < 0) {
            Leechman_ChooseAction(t);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 0xA:
        t->act[2]++;
        Leechman_PlayMotion(t, 0xB, 0.0f);
        break;
    case 0xB:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}

/* Action 1, step 5. Chases its target along route nodes until the wait ends, the target is within 100, or room 0x20's
   door triggers.
   File 1 only. */
void Leechman_ChaseTarget(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;
    DrawObjFull *target = t->target;

    if (target == NULL) {
        return;
    }
    l->chaseTime++;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (target->status & 2) {
            Leechman_PlayMotion(t, 3, 0.0f);
        } else {
            Leechman_PlayMotion(t, 2, 0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        if (t->prevAct[0] != 1 || t->prevAct[1] != 5) {
            Enemy_UpdateChaseGoal(t, 0);
        } else {
            Enemy_UpdateChaseGoal(t, 1);
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            Leechman_ChooseAction(t);
        } else if (t->targetDist < 100.0f) {
            Leechman_ChooseAction(t);
        } else if (Leechman_IsFacingDoor((DrawObjFull *)t) != 0) {
            Leechman_StartAction(t, 1, 13);
        } else if (!(t->motionTracks[0].frame <= t->motionTracks[0].unk8)) {
            t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], t->turnSpeed);
            Enemy_UpdateChaseGoal(t, 1);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        break;
    }
}

/* Starts motion 4 and turns the actor 273 (1.5 degrees) per 60th of a second, then chooses its next move when the
   animation ends.
   File 1 only. */
void Leechman_TurnInPlaceStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 4, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->unk9A = gFrameStep * 0x111;
        break;
    case 1:
        t->rot[1] += t->unk9A;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            Leechman_ChooseAction(t);
        }
        break;
    }
}

/* Plays one motion (probably an attack) and, when it ends, chooses between attacking, approaching and waiting.
   File 1 only. */
void Leechman_LungeStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 9, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            Leechman_ChooseAction(t);
        }
        break;
    }
}

/* Action 1, step 8. Runs along route nodes toward the nearest floor item until within 100 or its minute runs out.
   File 1 only. */
void Leechman_ChaseItem(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;
    f32 dx;
    f32 dz;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 3, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->pickup = ItemObj_FindNearestPickup(t->pos, &l->itemPos.x);
        if (t->pickup == 0) {
            Leechman_ChooseIdleStep(t);
            return;
        }
        l->itemPos = gRoomItems[t->pickup].posVec;
        if (l->timedItem != t->pickup) {
            t->timer2 = 3600 / gFrameStep;
            l->timedItem = t->pickup;
        }
        t->node = 0xFF;
        t->nextNode = Nav_NextPoint(t->goalPos, &l->itemPos.x, t->pos);
        if (t->nextNode != 0xFF) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        }
        break;
    case 1:
        if (--t->timer2 < 0) {
            remove_type3200_and_route_operation_four_candidate(t->pickup);
            Leechman_ChooseIdleStep(t);
            return;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        dx = l->itemPos.x - t->pos[0];
        dz = l->itemPos.z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) < 100.0f) {
            Leechman_StartAction(t, 1, 9);
            return;
        }
        if (Leechman_IsFacingDoor((DrawObjFull *)t) != 0) {
            Leechman_StartAction(t, 1, 13);
            return;
        }
        if (t->nextNode != 0xFF && t->node != t->nextNode) {
            dx = t->goalPos[0] - t->pos[0];
            dz = t->goalPos[2] - t->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) < 50.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(t->goalPos, &l->itemPos.x, t->pos);
                if (t->nextNode != 0xFF) {
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
                }
            }
        } else {
            t->goalPosVec = l->itemPos;
        }
        t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], t->turnSpeed);
        break;
    }
}

/* Action 1, step 9. Turns toward the nearest floor item in motion 35, then holds motion 36 for 40 seconds.
   File 1 only. */
void Leechman_ReachItem(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 35, 0.0f);
        t->pickup = ItemObj_FindNearestPickup(t->pos, &l->itemPos.x);
        l->itemPos = gRoomItems[t->pickup].posVec;
        if (is_session_offline() == 1) {
            t->weight = 100;
        }
        break;
    case 1:
        t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, &l->itemPos.x) - t->rot[1], t->turnSpeed);
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        t->rot[1] = func_00346C50(t->pos, &l->itemPos.x);
        Leechman_PlayMotion(t, 36, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->timer1 = 2400 / gFrameStep;
        break;
    case 3:
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 1, 10);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}

/* Starts motion 0x25 and takes the nearest pickup away, then chooses an idle substate when the animation ends.
   File 1 only. */
void Leechman_TakeItemStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 0x25, 0.0f);
        /* match: the first access written as an integer address, so the later read does not share its address */
        *(u8 *)((s32)t + VER(0xC38, 0xC56)) = ItemObj_FindNearestPickup(t->pos, &FIELD(t, f32, VER(0xD00, 0xD18)));
        remove_type3200_and_route_operation_four_candidate(t->pickup);
        if (is_session_offline() == 1) {
            t->unk199 = get_actor_weight((DrawObjFull *)t);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            Leechman_ChooseIdleStep(t);
        }
        break;
    }
}

/* Action 1, step 11. Walks along route nodes to the nearest room point and enters step 12 within 10 units.
   File 1 only. */
void Leechman_WalkToPoint(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;
    f32 dx;
    f32 dz;
    f32 dist;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 2, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        Leechman_FindNearestRoomPoint((DrawObjFull *)t, &l->pointPos.x);
        t->node = 0xFF;
        t->nextNode = Nav_NextPoint(t->goalPos, &l->pointPos.x, t->pos);
        if (t->nextNode != 0xFF) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        }
        l->chaseTime = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        dx = l->pointPos.x - t->pos[0];
        dz = l->pointPos.z - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        if (dist < 10.0f) {
            t->moveFlags |= 1;
            Leechman_StartAction(t, 1, 12);
            return;
        }
        if (t->nextNode != 0xFF && t->node != t->nextNode) {
            dx = t->goalPos[0] - t->pos[0];
            dz = t->goalPos[2] - t->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) < 50.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(t->goalPos, &l->pointPos.x, t->pos);
                if (t->nextNode != 0xFF) {
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
                }
            }
        } else {
            t->goalPosVec = l->pointPos;
            if (dist < 40.0f) {
                t->moveFlags |= 1;
            }
        }
        t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], t->turnSpeed);
        break;
    }
}

/* Sets the actor's 0xC37 byte, shows it on the first step and runs the handler for its sub-action from
   jtbl_006D6F80.
   File 1 only. */
void Leechman_Attack(Thing *t) {
    t->unkC37 = 1;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    jtbl_006D6F80[t->act[1]](t);
}

/* Action 2, step 0. Swings with motion 12 or 13 by targetAngle, turning through frame 28, and sets timer0 when done.
   File 1 only. */
void Leechman_SwipeTarget(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->contactFlags &= ~1;
        if (t->targetAngle < 0) {
            Leechman_PlayMotion(t, 12, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x4A, 1);
        } else {
            Leechman_PlayMotion(t, 13, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x4B, 1);
        }
        break;
    case 1:
        if (t->motionTracks[0].frame <= 28.0f) {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed);
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1;
            Leechman_ChooseAction(t);
            t->timer0 = 150 / gFrameStep;
        }
        if (Enemy_HasTouchedCharacter(t) != 0) {
            if (t->motion == 12) {
                t->unkC37 |= 8;
            } else {
                t->unkC37 |= 0x10;
            }
        } else if (t->motionTracks[0].frame == 44.0f) {
            if (t->motion == 12) {
                t->unkC37 |= 2;
            } else {
                t->unkC37 |= 4;
            }
        }
        break;
    }
}

/* Sets bit 0x10 of the actor's set record and its 0xC37 byte, shows it on the first step and runs the reaction handler
   for its sub-action.
   File 1 only. */
void Leechman_Hurt(Thing *t) {
    gEnemySetsDead[t->set * 0x60] |= 0x10;
    t->unkC37 = 1;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    (&jtbl_23A890)[t->act[1]](t);
}

/* Action 3, step 0: flinches with one of two motions (by the side it was hit on), then goes back to moving: action 1,
   step 4, in its sub-phase 10.
   File 1 only. */
void Leechman_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(
            t, (FIELD(t, u8, 0xB1F) & 1) + 0x17, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            Leechman_StartAction(t, 1, 4);
            t->act[2] = 0xA;
        }
        break;
    }
}

/* Action 4, being down: clears its unkC37 byte (meaning not known), shows the leechman on its first step and runs
   the step it is in.
   File 1 only. */
void Leechman_Down(Thing *t) {
    t->unkC37 = 0;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    jtbl_006D6F90[t->act[1]](t);
}

/* Action 4, step 0: lies down, switching between holding still and moving at random times, until its wait ends;
   then goes to action 4, step 1.
   File 1 only. */
void Leechman_LieDownStep(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 0x1F, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        Enemy_ForgetTargets(t);
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        t->timer3 = (random_number(1) % 30 + 30) / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 4, 1);
        } else {
            if (--t->timer3 < 0) {
                t->act[2] = 2;
            }
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
        break;
    case 2:
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 4, 1);
        } else if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer3 = (random_number(1) % 120 + 60) / gFrameStep;
        }
        break;
    case 5:
        t->act[2] = 1;
        Leechman_PlayMotion(t, 0x1F, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->unk12 = (random_number(1) % 30 + 30) / gFrameStep;
        break;
    }
}

/* Lies in one motion, holding it still for a second or so, running it once and holding it again for a few seconds,
   until its timer ends; then goes to action 4, step 3.
   File 1 only. */
void Leechman_LieStillStep(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 0x20, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        Enemy_ForgetTargets(t);
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        t->timer3 = (random_number(1) % 30 + 30) / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 4, 3);
        } else if (--t->timer3 < 0) {
            t->act[2] = 2;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
        break;
    case 2:
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 4, 3);
        } else if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer3 = (random_number(1) % 120 + 60) / gFrameStep;
        }
        break;
    case 5:
        t->act[2] = 1;
        Leechman_PlayMotion(t, 0x20, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->unk12 = (random_number(1) % 30 + 30) / gFrameStep;
        break;
    }
}

/* Action 5, hidden: takes the leechman out of play and runs the step it is in.
   File 1 only. */
void Leechman_Hidden(Thing *t) {
    t->unkC37 = 0;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x301;
    jtbl_006D6FB0[t->act[1]](t);
}

/* Hides the enemy, and on its first frame stops its movement.
   File 1 only. */
void Leechman_StayHidden(Thing *t) {
    t->moveFlags |= 0x1F;
    t->visible = 0;
    t->unkC82 = 1;
    if (t->act[2] == 0) {
        t->act[2]++;
        t->rootMove[2] = 0;
        t->rootMove[1] = 0;
        t->rootMove[0] = 0;
    }
}

/* Action 5, step 1. Waits hidden above EnemySet.place, then enters with motion 5 and idles.
   File 1 only. */
void Leechman_EnterAtPlace(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;
    ReenterDelays delays;

    t->moveFlags |= 0xC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->unkC82 = 1;
        t->moveFlags |= 3;
        t->timer1 = 60 / gFrameStep;
        if (gRoomLeechmanPointCounts[t->room] > 0) {
            Leechman_GetSpawnPoint(
                t->pos, (u8)t->room, gEnemySets[t->set].place);
            t->pos[1] += 221.0f;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x35);
        } else {
            t->act[2] = 0xFF;
        }
        l->wait = 3600 / gFrameStep;
        if (l->unkD33 == 0) {
            func_00542390(t);
        }
        break;
    case 1:
        t->unkC82 = 1;
        t->moveFlags |= 3;
        if (--t->timer1 < 0) {
            delays = D_0023A8A0;
            t->act[2]++;
            t->timer1 = delays.frames[Room_StartPairCurveOnce(
                (s8)t->room, gEnemySets[t->set].place)];
        }
        break;
    case 2:
        t->unkC82 = 1;
        t->moveFlags |= 3;
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->visible = 1;
            Leechman_PlayMotion(t, 5, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            Leechman_ChooseIdleStep(t);
        }
        break;
    }
}

/* Goes for the actor's target, or starts action 1, step 7 when the target has status 2; nothing in step 8 or without
   a target.
   File 1 only. */
void Leechman_NoticeTarget(Thing *t) {
    DrawObjFull *target = t->target;

    if (target == NULL) {
        return;
    }
    switch (t->act[1]) {
    case 8:
        return;
    }
    FIELD(t, s16, VER(0xD2E, 0xD46)) = 0;
    if (!(target->status & 2)) {
        Leechman_ChooseAction(t);
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = 1;
    t->act[1] = 7;
    t->act[2] = 0;
    t->act[3] = 0;
    t->tellOthers = 1;
}

/* In action 1, step 2, picks at random which way it turns (0 or 1).
   File 1 only. */
void Leechman_RollTurnSide(DrawObjFull *o) {
    if (o->act[0] == 1) {
        /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
        switch (o->act[1]) {
        case 2:
            o->act[3] = (u16)random_number(1) & 1;
            break;
        }
    }
}

/* Starts the first motion the leechman plays for its current action and step.
   File 1 only. */
void Leechman_SetStartMotion(Thing *t) {
    if (t->act[0] == 4) {
        switch (t->act[1]) {
        case 0:
            Leechman_PlayMotion(t, 0x1F, 0.0f);
            break;
        case 2:
            Leechman_PlayMotion(t, 0x20, 0.0f);
            break;
        case 4:
            Leechman_PlayMotion(t, 0x21, 0.0f);
            break;
        case 6:
            Leechman_PlayMotion(t, 0x22, 0.0f);
            break;
        default:
            Leechman_PlayMotion(t, 0x1F, 0.0f);
            break;
        }
    } else {
        Effect_SetupMotionTracks(t, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks((DrawObjFull *)t);
}

/* Copies one of the room's points where a leechman can come out; returns 1, or 0 when the room has no such point.
   File 1 only. */
s32 Leechman_GetSpawnPoint(f32 *out, u8 room, s8 index) {
    f32 *src;

    if (index >= 0 && index < gRoomLeechmanPointCounts[room]) {
        src = D_006FC040[room] + index * 3;
        *(Vec3 *)out = *(Vec3 *)src;
        return 1;
    }
    return 0;
}

/* Notes, one bit per player, which active players are in the state the leechman reacts to, and which one entered it
   last.
   File 1 only. */
void Leechman_TrackFlaggedPlayers(DrawObjFull *o) {
    s32 i;
    DrawObjFull *p = gPlayers;

    for (i = 0; i < *(s8 *)&D_0023BE14; i++, p++) {
        if (p->active != 0) {
            if (p->status & 2) {
                if (!(o->unkD30[1] & (1 << i))) {
                    o->fired = i;
                }
                o->unkD30[1] |= 1 << i;
            } else {
                if ((s8)o->fired == i) {
                    *(s8 *)&o->fired = -1;
                }
                o->unkD30[1] &= ~(1 << i);
            }
        }
    }
}

/* Counts two repeating timers down and publishes each as a fraction of its period.
   File 1 only. */
void Leechman_UpdatePulses(DrawObjFull *o) {
    PhaseView *target = ((PhaseView *)o)->unk28;

    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->act[1] = 0;
        o->timer0 = 0x1C2;
        o->timer1 = 0x5A;
        o->visible = 1;
        break;
    case 1:
        if (--o->timer0 < 0) {
            o->timer0 = 0x1C1;
        }
        if (--o->timer1 < 0) {
            o->timer1 = 0x59;
        }
        target->unkD24 = (f32)o->timer0 / 450.0f;
        target->unkD28 = (f32)o->timer1 / 90.0f;
        break;
    }
}
