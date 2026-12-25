/* FILE 1 ONLY | game > enemies > zombie > zombie_chase_and_grab_hold_f1.c */
/* Zombie (type 1), File 1 only: the chase loops, the walks to a point or mark, how a grab holds its target
   (Zombie_GrabAWaitForHold, Zombie_GrabAHoldClose and their B and C twins), the bite effect (Zombie_ShowBiteEffect),
   the death step (Zombie_StepBackAndDie) and the choice of the next action by kind (Zombie_ChooseActionKind4,
   Zombie_ChooseActionKind5).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "zombie_script_f1.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "zombie_home.h"
#include "gamma_hunter_f1.h"
#include "partner_ai.h"
#include "actor_motion_step.h"
#include "game_enemies_targeting_decls.h"
#include "game_enemies_zombie_decls.h"
#include "shared_decls.h"
#include "game_enemies_types.h"
#include "game_enemies_zombie_types.h"
#include "gamma_hunter.h"
#include "room_model_turn.h"
#include "game_enemies_zombie_file_types.h"
#include "enums/act_zombie.h"


extern ChaseActorSpeed gEnemySpeeds[];

void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
void Enemy_EndAction(Thing *t);
void Enemy_EnterAction(Thing *t, s32 act, s32 step);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
s32 Zombie_CanChaseTarget(Thing *t);
s32 Zombie_ChooseActionByTargetHeight(Thing *t);

extern Row60S D_0071A04E[];
extern u8 gFrameStep;
void Enemy_ForgetTargets(Thing *t);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);
s32 Enemy_IsRunByThisMachine(Thing *t);
extern u8 gFrameStep;

typedef struct {
    u8 pad[0xC44];
    f32 x;
    f32 y;
    f32 z;
} DestView;

typedef struct {
    u8 pad[0xD6C];
    f32 x;
    f32 y;
    f32 z;
} RegionView;

typedef struct {
    u8 pad[0xD48];
    f32 x;
    f32 y;
    f32 z;
} ChaseGoalView;

f32 Math_SafeSqrt(f32 x);
s32 Coll_DoorLockAhead(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
s32 Enemy_TurnYawLimited(Actor *t, s16 turn, s16 step);
f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);
void Actor_RotateVector(Thing *t, f32 *in, f32 *out, s32 flip);



void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Vec3_Sub();
void Enemy_StartAction1ByOnline(Thing *t);



void Enemy_StartReactionTimerAtStep(Thing *t, s32 step);


typedef struct {
    u8 pad[0xC];
    s16 count;
} CountView;


s32 Enemy_GetTargetAngle(Thing *t, DrawObjFull *other);
extern I60 D_0071A040[];
extern I60 D_0071A048[];

typedef struct {
    u8 pad0[0x10];
    s16 publishTimer;
    u8 pad12[0x115 - 0x12];
    u8 unk115;
    u8 pad116[0xAB8 - 0x116];
    u8 unkAB8;
    u8 unkAB9;
    u8 padABA[0xAC8 - 0xABA];
    s32 heading;
    u8 padACC[0xB98 - 0xACC];
    u8 slot;
    u8 padB99[0xC82 - 0xB99];
    s8 unkC82;
    u8 padC83[0xD48 - 0xC83];
    f32 anchor[3];
} PoseActor;


extern PlayerRow D_0071A054[];
void Char_StartDoorOrPose(u8 a, s32 b, Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);


s32 Enemy_Notices(f32 range, Thing *t, Thing *target, s32 flags, u8 kind);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_ResetColour(Thing *t);
void Enemy_SaveOldActionAndEnd(Thing *t);
extern u16 gOptionsScenario[];
extern EnemySet gEnemySets[];

/* Chases its target while its first motion plays; leaves the chase when the target is near and ahead, when it has
   no target or when it comes to a slope; otherwise starts the next motion when its motion ends.
   Runs every frame it is in action 1 (Zombie_Move), step 4 (Zombie_Chase), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseEntryLoop(Thing *t) {
    s16 err;
    s16 lim;
    s8 r;
    u8 idx;

    idx = t->speedRow;
    r = Actor_AdvanceMotionTracks(t, t->unkC40 * gEnemySpeeds[idx].mult);
    Enemy_UpdateChaseGoal(t, 1);
    Enemy_TurnTowardPoint(t, t->goalPos, t->turnSpeed);
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        lim = (u32)t->sightAngle >> 1;
        err = t->targetAngle;
        if (err >= -lim && err <= lim && t->targetDist < 100.0f) {
            Enemy_EndAction(t);
            return;
        }
        if (!(t->enemyFlags & 0x800)) {
            Enemy_EndAction(t);
            return;
        }
        if (t->unkD45 == 1) {
            Enemy_EnterAction(t, 1, 7); /* to Zombie_ChaseSlopePlus */
            return;
        }
        if (t->unkD45 == -1) {
            Enemy_EnterAction(t, 1, 8); /* to Zombie_ChaseSlopeMinus */
            return;
        }
        if (r == 1) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, FIELD(t, s16, 0xD62), 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
    }
}

/* Chases, looping its motion: steers to its goal; when near the goal and facing it, or when its state changes, it
   picks what to do next; otherwise it picks the turning step from the direction flag and times the cycle out.
   Runs every frame it is in action 1 (Zombie_Move), step 4 (Zombie_Chase), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseLoopTimeout(Thing *t) {
    s16 err;
    s16 lim;
    s8 r;
    u8 idx;

    idx = t->speedRow;
    r = Actor_AdvanceMotionTracks(t, FIELD(t, f32, 0xC40) * gEnemySpeeds[idx].mult);
    Enemy_UpdateChaseGoal(t, 1);
    Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + 0xC44), t->turnSpeed);
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        lim = FIELD(t, u32, 0xC8C) >> 1;
        err = t->targetAngle;
        if (err >= -lim && err <= lim && t->targetDist < 100.0f) {
            Enemy_EndAction(t);
            return;
        }
        if (!(t->enemyFlags & 0x800)) {
            if (FIELD(t, s16, 0xD62) != 5) {
                Enemy_EnterAction(t, 1, 5); /* to Zombie_Rush */
                return;
            }
            Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
            return;
        }
        if (t->o_unkD45 == 1) {
            Enemy_EnterAction(t, 1, 7); /* to Zombie_ChaseSlopePlus */
            return;
        }
        if (t->o_unkD45 == -1) {
            Enemy_EnterAction(t, 1, 8); /* to Zombie_ChaseSlopeMinus */
            return;
        }
        if (r == 1) {
            if (--t->timer1 <= 0) {
                Enemy_EndAction(t);
            }
        }
    }
}

/* Action 1, step 14: walks to its destination, turning to it; within 50 game units it picks what to do next, otherwise
   on a slope it starts the slope step (0xF or 16).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoToPointLoop(Thing *t) {
    f32 dx;
    f32 dz;
    s8 d;

    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + 0xC44), t->turnSpeed);
        dx = ((DestView *)t)->x - t->pos[0];
        dz = ((DestView *)t)->z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            Enemy_EndAction(t);
            return;
        }
        d = t->unkD45;
        if (d == 1) {
            Enemy_EnterAction(t, 1, 0xF);
        } else if (d == -1) {
            Enemy_EnterAction(t, 1, 0x10);
        }
    }
}

/* Like Zombie_GoToPointLoop, but probes ahead first and starts the approach step (action 1 step 18,
   Zombie_ApproachObstacle) when the probe finds something.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkToBarrierOrPoint(Thing *t) {
    f32 dx;
    f32 dz;
    f32 dist;
    f32 hit[3];
    f32 normal[3];
    f32 off[3];

    Actor_AdvanceMotionTracks(t, D_00239D80); /* move the animation on by one frame */
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + 0xC44), t->turnSpeed);
        dx = ((DestView *)t)->x - t->pos[0];
        dz = ((DestView *)t)->z - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        off[0] = 0.0f;
        off[1] = 110.0f;
        off[2] = 100.0f;
        if (Coll_DoorLockAhead(t, off, t->rot[1], hit, normal) == 1) {
            Enemy_EnterAction(t, 1, 0x12);
            return;
        }
        if (dist <= 50.0f) {
            Enemy_EndAction(t);
        }
    }
}

/* The same walk as Zombie_GoToPointLoop, run while its motion is not in its second state or the tests for acting on
   its target fail.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkToMarkLoop(Thing *t) {
    f32 dx;
    f32 dz;

    if (Actor_AdvanceMotionTracks(t, 1.0f) != 2 || Zombie_CanChaseTarget(t) == 0 ||
        Zombie_ChooseActionByTargetHeight(t) == 0) {
        Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + 0xC44), t->turnSpeed);
        dx = ((DestView *)t)->x - t->pos[0];
        dz = ((DestView *)t)->z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            Enemy_EndAction(t);
        }
    }
}

/* Action 1, step 22: turns to the heading of its region and starts its next motion when the turn is done, then
   moves five units a frame toward its destination until it is within five units.
   Runs every frame it is in action 1 (Zombie_Move), step 22 (Zombie_ActAtMark), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ActAtMarkTurn(Thing *t) {
    f32 dx;
    f32 dz;
    s16 yaw;

    FIELD(t, s8, 0xC82) = 1;
    if (Enemy_TurnYawLimited(&t->actor, t->timer2 - t->rot[1], 0x100) != 0) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x69, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
    dx = ((RegionView *)t)->x - t->pos[0];
    dz = ((RegionView *)t)->z - t->pos[2];
    if (!(Math_SafeSqrt(dx * dx + dz * dz) <= 5.0f)) {
        yaw = Geom_HeadingTo(t->pos, (f32 *)((u8 *)t + 0xD6C));
        t->pos[0] = t->pos[0] + 5.0f * Angle_Sin16(yaw);
        t->pos[2] = t->pos[2] + 5.0f * Angle_Cos16(yaw);
    }
}

/* Action 1, step 29: while its linked partner keeps its flag set it probes ahead and walks toward its goal;
   otherwise it starts its next motion. With no partner it picks what to do next.
   Runs every frame it is in action 1 (Zombie_Move), step 29 (Zombie_GoToTargetNode), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoToTargetNodeProbe(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    f32 off[3];
    Thing *other;

    other = *(Thing **)((u8 *)t + 0x24);
    FIELD(t, s8, 0xC82) = 1;
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (other == NULL) {
        Enemy_EndAction(t);
        return;
    }
    if (!(FIELD(other, s32, 0xBA0) & 0x20000000)) {
        Enemy_EndAction(t);
        return;
    }
    off[0] = 0.0f;
    off[1] = 110.0f;
    off[2] = 120.0f;
    if (Coll_DoorLockAhead(t, off, t->rot[1], hit, normal) != 2) {
        t->act[2]++; /* on to the next piece */
        t->parts[33] |= 1;
        Zombie_SetMotionBlend(t, 0x59, 0);
        return;
    }
    Zombie_StepTowardPoint(t, (f32 *)((u8 *)t + 0xC44), 10.0f);
}

/* Action 2, step 0, piece 1: waits for its target to be held, then starts its grab motion at a spot beside it;
   gives up after its wait.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 0 (Zombie_GrabA), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabAWaitForHold(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off;

    if (other->motionKind == 0xB0) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x3E, 0);
        off = D_006E5428;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        Vec3_Add(&off.x, (f32 *)other->pos, &off.x);
        Vec3_Sub((Vec3 *)&t->unkCC, &off, (Vec3 *)t->pos);
        t->timer0 = 5;
        other->unkB1C[2] = 0x62;
        FIELD(t, s8, 0xCEF) = 0;
        return;
    }
    if (--t->timer2 <= 0) {
        Enemy_StartAction1ByOnline(t);
    }
}

/* Action 2, step 0: moves a fifth of the way to its place beside its target each frame, for five frames, while its
   motion plays, then starts the next motion.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 0 (Zombie_GrabA), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabASnapToTarget(Thing *t) {
    CountView *v = (CountView *)t;

    if (v->count > 0) {
        v->count--;
        t->pos[0] += t->unkCC / 5.0f;
        t->pos[2] += t->unkD4 / 5.0f;
    }
    t->skipRootMotion = 0;
    if (t->grabAnswer == 6) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x40, 0);
        return;
    }
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 4;
        t->timer2 = 0;
        Zombie_SetMotionBlend(t, 0x5E, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Action 2, step 0: keeps beside its target at the close hold place and plays the motions that go with how the
   target is held.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 0 (Zombie_GrabA), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabAHoldClose(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E5460;
    u8 link;

    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    link = t->grabAnswer;
    if (link == 5) {
        t->act[2] = 6;
        t->timer2 = 0x8A;
        Zombie_SetMotionBlend(t, 0x41, 0);
    } else if (link == 3) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x4C, 0);
        t->rot[1] += (s16)Enemy_GetTargetAngle(t, other);
    } else if (link == 4 || link == 6) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x40, 0);
    } else if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        if (--t->timer1 < 0) {
            t->act[2] = 6;
            Zombie_SetMotionBlend(t, 0x40, 0);
            other->unkB1C[2] = 0x63;
        } else {
            if (t->timer1 & 1) {
                Zombie_SetMotionBlend(t, 0x5D, 0);
            } else {
                Zombie_SetMotionBlend(t, 0x5E, 0);
            }
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
    }
}

/* Action 2, step 0: keeps beside its target at the far hold place and plays the motions that go with how the target
   is held.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 0 (Zombie_GrabA), piece 5.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabAHoldFar(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E5470;
    u8 link;

    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    link = t->grabAnswer;
    if (link == 5) {
        t->act[2] = 6;
        t->timer2 = 0x6A;
        Zombie_SetMotionBlend(t, 0x4F, 0);
    } else if (link == 4) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x4E, 0);
    } else if (link == 6) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x52, 0);
    } else if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
        if (--t->timer1 < 0) {
            t->act[2] = 7;
            other->unkB1C[2] = 2;
            Zombie_SetMotionBlend(t, 0x50, 0);
        } else {
            if (t->timer1 & 1) {
                Zombie_SetMotionBlend(t, 0x5F, 0);
            } else {
                Zombie_SetMotionBlend(t, 0x60, 0);
            }
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
    }
}

/* Action 2, step 1, piece 1: waits for its target to be held, then starts its grab motion at a spot beside it;
   gives up after its wait.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_GrabB), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabBWaitForHold(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off;

    if (other->motionKind == 0xB0) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x42, 0);
        off = D_006E5490;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        Vec3_Add(&off.x, (f32 *)other->pos, &off.x);
        Vec3_Sub((Vec3 *)&t->unkCC, &off, (Vec3 *)t->pos);
        t->timer0 = 5;
        other->unkB1C[2] = 0x62;
        FIELD(t, s8, 0xCEF) = 0;
        return;
    }
    if (--t->timer2 <= 0) {
        Enemy_StartAction1ByOnline(t);
    }
}

/* Action 2, step 1: moves a fifth of the way to its place beside its target each frame, for five frames, while its
   motion plays, then starts the next motion.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_GrabB), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabBSnapToTarget(Thing *t) {
    CountView *v = (CountView *)t;

    if (v->count > 0) {
        v->count--;
        t->pos[0] += t->unkCC / 5.0f;
        t->pos[2] += t->unkD4 / 5.0f;
    }
    if (t->grabAnswer == 6) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x44, 0);
        return;
    }
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 4;
        t->timer2 = 0;
        Zombie_SetMotionBlend(t, 0x65, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Action 2, step 1: keeps beside its target at the close hold place and plays the motions that go with how the
   target is held.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_GrabB), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabBHoldClose(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E54C0;
    u8 link;

    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    link = t->grabAnswer;
    if (link == 5) {
        t->act[2] = 6;
        t->timer2 = 0x66;
        Zombie_SetMotionBlend(t, 0x45, 0);
    } else if (link == 3) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x53, 0);
        t->rot[1] += (s16)Enemy_GetTargetAngle(t, other);
    } else if (link == 4 || link == 6) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x44, 0);
    } else if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        if (--t->timer1 < 0) {
            t->act[2] = 6;
            other->unkB1C[2] = 0x63;
            Zombie_SetMotionBlend(t, 0x44, 0);
        } else if (t->timer1 & 1) {
            Zombie_SetMotionBlend(t, 0x64, 0);
        } else {
            Zombie_SetMotionBlend(t, 0x65, 0);
        }
    }
}

/* Action 2, step 1: keeps beside its target at the far hold place and plays the motions that go with how the target
   is held.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_GrabB), piece 5.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabBHoldFar(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E54D0;
    u8 link;

    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    link = t->grabAnswer;
    if (link == 5) {
        t->act[2] = 6;
        t->timer2 = 0x6C;
        Zombie_SetMotionBlend(t, 0x4F, 0);
    } else if (link == 4) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x4E, 0);
    } else if (link == 6) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x52, 0);
    } else if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
        if (--t->timer1 < 0) {
            t->act[2] = 7;
            other->unkB1C[2] = 2;
            Zombie_SetMotionBlend(t, 0x50, 0);
        } else {
            if (t->timer1 & 1) {
                Zombie_SetMotionBlend(t, 0x5F, 0);
            } else {
                Zombie_SetMotionBlend(t, 0x60, 0);
            }
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
    }
}

/* Shows the bite effect at the zombie's mouth: 10 game units in front of it, facing back at it.
   Called by Zombie_FadeOutAfterMotions, Zombie_GrabABite, Zombie_GrabBBite and 3 others.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ShowBiteEffect(Thing *t) {
    f32 pos[3];
    f32 rotated[3];
    f32 fwd[3];
    s16 euler[3];
    Mat44 m;
    s32 flip;
    u8 node;
    s16 yaw;

    flip = t->unkB9B & 1;
    node = flip != 0 ? 0xE : 0x15;
    m = **(Mat44 **)((node << 2) + (s32)(u8 *)t->model + 0x820);
    pos[0] = m.m[3][0];
    pos[1] = m.m[3][1];
    pos[2] = m.m[3][2];
    fwd[2] = 10.0f;
    fwd[0] = 0.0f;
    fwd[1] = 0.0f;
    Actor_RotateVector(t, fwd, rotated, flip);
    pos[0] += rotated[0];
    pos[1] += rotated[1];
    pos[2] += rotated[2];
    euler[0] = 0;
    yaw = t->rot[1] - 0x8000;
    euler[2] = 0;
    euler[1] = yaw;
    Effect_StartContactEffect0(pos, euler);
}

/* Action 2, step 2, piece 1: waits for its target to be held, then starts its grab motion and moves to a spot
   beside it; gives up after its wait.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 2 (Zombie_GrabC), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabCWaitForHold(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E5508;

    if (other->motionKind == 0xB0) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x48, 0);
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = other->pos[0] + off.x;
        t->pos[2] = other->pos[2] + off.z;
        other->unkB1C[2] = 0x62;
        FIELD(t, s8, 0xCEF) = 0;
        return;
    }
    if (--t->timer2 <= 0) {
        Enemy_EnterAction(t, 1, 0x19);
    }
}

/* Action 2, step 8, piece 1: waits for its target to be held, then starts its grab motion at a spot beside it;
   gives up after its wait and goes to step 7.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 8 (Zombie_PlacedGrab), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PlacedGrabWait(Thing *t) {
    Vec3 v;
    Thing *p;
    s16 n;

    p = t->target;
    if (p->motionKind == 0xB0) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x6F, 0);
        v = D_006E5568;
        flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = v.x + D_0071A040[t->set].v;
        t->pos[2] = v.z + D_0071A048[t->set].v;
        FIELD(p, s8, 0xB1E) = 0x62;
        return;
    }
    n = t->timer2 - 1;
    t->timer2 = n;
    if (n <= 0) {
        Enemy_EnterAction(t, 2, 7); /* to Zombie_HopToSetPlace */
    }
}

/* Moves the zombie four units back along its facing while its motion plays; when it ends the zombie dies: its enemy
   set is marked dead and it goes to the down action (4, 8).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 8 (Zombie_PlacedGrab), piece 5.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_StepBackAndDie(Thing *t) {
    Vec3 off;

    t->skipRootMotion = 0;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    off = D_006E5598;
    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] += off.x;
    t->pos[2] += off.z;
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        Enemy_StartReactionTimerAtStep(t, 8);
        gEnemySets[t->set].dead = 1;
        Enemy_EnterAction(t, 4, 8); /* to Zombie_Reappear */
    }
}

/* Action 4 (down): lies in its waiting motion; when its enemy set's timer runs out it gets up (action 4 step 3,
   Zombie_GetUpNoBlend). A zombie with no health left waits until its set is ready to respawn, then comes back with full
   health.
   Runs every frame it is in action 4 (Zombie_Downed), step 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieThenGetUp(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags = 4;
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    gEnemySets[t->set].dead &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        Enemy_ForgetTargets(t);
        if (t->act[3] != 0) {
            Zombie_SetMotionBlend(t, 0x33, 0);
        } else {
            Zombie_SetMotion(t, 0x33, 0);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->hp <= 0) {
            t->act[2] = 3;
        }
        break;
    case 1:
        if (t->timer1 >= 0) {
            t->timer1--;
        }
        if (Enemy_IsRunByThisMachine(t) && t->timer1 < 0) {
            gEnemySets[t->set].dead = 0;
            Enemy_EnterAction(t, 4, 3); /* to Zombie_GetUpNoBlend */
        } else {
            if (--t->timer0 < 0) {
                t->act[2] = 2;
            }
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        return;
    case 2:
        if (t->timer1 >= 0) {
            t->timer1--;
        }
        if (Enemy_IsRunByThisMachine(t)) {
            if (t->timer1 < 0) {
                gEnemySets[t->set].dead = 0;
                Enemy_EnterAction(t, 4, 3); /* to Zombie_GetUpNoBlend */
                Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
                break;
            }
        }
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        }
        break;
    case 3:
        if (Enemy_IsRunByThisMachine(t)) {
            if (gEnemySetTimer[t->set] == 0xFF) {
                gEnemySets[t->set].dead = 0;
                t->hp = D_0071A04E[t->set].v;
                t->prevAct[0] = t->act[0];
                t->prevAct[1] = t->act[1];
                t->act[0] = ZOMBIE_ACT_DOWNED;
                t->act[1] = 3;
                t->act[2] = 0;
                Zombie_SetWait(t);
                Enemy_SetEventCode(t, 3);
            }
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 5:
        t->act[2] = 3;
        Zombie_SetMotionBlend(t, 0x33, 0);
        t->posture = 1;
        break;
    case 6:
        t->act[2] = 1;
        t->timer1 = Enemy_RollWaitByDifficulty(t, t->unkC2A);
        t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        Zombie_SetMotionBlend(t, 0x33, 0);
        t->posture = 1;
        break;
    }
}

/* Action 7 (door): turns toward the stored heading and moves five units a frame toward the stored point until it is
   within five units, then steps its motion.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkToDoorSpot(Thing *t) {
    f32 dx;
    f32 dz;
    s16 yaw;

    FIELD(t, s16, 0x54A) = 4;
    FIELD(t, s8, 0xC82) = 1;
    if (Enemy_TurnYawLimited(&t->actor, t->standHeading - t->rot[1], 0x80) != 0) {
        t->act[2]++; /* on to the next piece */
    }
    dx = ((ChaseGoalView *)t)->x - t->pos[0];
    dz = ((ChaseGoalView *)t)->z - t->pos[2];
    if (!(Math_SafeSqrt(dx * dx + dz * dz) <= 5.0f)) {
        yaw = Geom_HeadingTo(t->pos, (f32 *)((u8 *)t + 0xD48));
        t->pos[0] = t->pos[0] + 5.0f * Angle_Sin16(yaw);
        t->pos[2] = t->pos[2] + 5.0f * Angle_Cos16(yaw);
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* Action 7 (door): holds its pose, tells the other players where it is every 60 frames and moves on when the door
   interaction ends.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInDoor), piece 5; action 7 (Zombie_UseDoor),
   step 6 (Zombie_ComeInLinkedDoor), piece 5.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitInDoorway(Thing *t) {
    PoseActor *actor = (PoseActor *)t;
    s32 status;
    s16 left;

    actor->unkC82 = 1;
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    actor->unkAB8 = 0;
    actor->unkAB9 = 0;
    Char_StartDoorOrPose(1, *(u8 *)&D_0071A054[actor->slot], t);
    t->rot[1] = actor->heading;
    *(Vec3 *)t->pos = *(Vec3 *)actor->anchor;
    if (actor->publishTimer >= 0x3D) {
        actor->publishTimer = 0x3C;
    }
    left = actor->publishTimer - 1;
    actor->publishTimer = left;
    if (left <= 0) {
        actor->publishTimer = 0x3C;
        Enemy_SendChangedMessage(t, 0x22);
    }
    status = Switch_GetStatus(
        *(u8 *)&D_0071A054[actor->slot]);
    if (status == 1 || status == 6 || status == 5) {
        t->act[2]++; /* on to the next piece */
        actor->unk115 |= 1;
        Zombie_SetMotionBlend(t, 0x59, 0);
        return;
    }
    if (actor->unkAB8 != 0) {
        switch (actor->unkAB9) {
        case 7:
            t->act[2]++; /* on to the next piece */
            actor->unk115 |= 1;
            Zombie_SetMotionBlend(t, 0x59, 0);
            break;
        }
    }
}

/* Shows the zombie and plays three motions in turn (get up, walk, and the last one), then goes to action 4, step
   0xC.
   Runs every frame it is in action 10 (Zombie_ReenterRoom), step 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_AppearSequence(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Enemy_ClearAndSendEvent(t, 1);
        Zombie_SetMotion(t, 0x36, 0);
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            gEnemySets[t->set].scriptStep = 0;
        }
        t->unkC37 = 0;
        Enemy_ResetColour(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x68, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EnterAction(t, 4, 0xC);
        }
        break;
    }
}

/* Shows the zombie walking for about three seconds and then puts it back in its start state; when the first three
   scenario values are all 1 it plays the whole walk and the last motion instead and goes to action 4 step 12
   (Zombie_GetUpBlend).
   Runs every frame it is in action 10 (Zombie_ReenterRoom), step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_AppearTimedOrSkip(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Enemy_ClearAndSendEvent(t, 1);
        if (gOptionsScenario[0] == 1 && gOptionsScenario[1] == 1 && gOptionsScenario[2] == 1) {
            t->act[2] = 2;
            Zombie_SetMotion(t, 8, 0);
        } else {
            t->timer1 = 180 / gFrameStep;
            Zombie_SetMotion(t, 8, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            gEnemySets[t->set].scriptStep = 0;
        }
        t->unkC37 = 0;
        Enemy_ResetColour(t);
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x68, 0);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EnterAction(t, 4, 0xC);
        }
        break;
    }
}

/* Picks the next step of action 1 for a zombie on a marked route: head for its route point (step 21), or step
   0x16 within 50 game units of it; off the route, by how interested it is in its target and how far away that is.
   Held in row 2 of gZombieChoosersAfterAction, gZombieChoosersAfterMove and gZombieChoosersOnWander, which
   Enemy_EndAction, Enemy_SaveOldActionAndEnd and Zombie_StartWander runs.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChooseMarkStep(Thing *t) {
    Thing *target = t->target;
    ZombieMark *row;
    f32 dx;
    f32 dz;
    f32 dist;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (Zombie_CanChaseTarget(t) == 0 ||
        Zombie_ChooseActionByTargetHeight(t) == 0) {
        if (t->unkD5B != 0) {
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: the row address
               is table + index * 10 with the table first; &D[a][b] adds them the other way. */
            row = (ZombieMark *)((s32)gZombieMarks[t->unkD58] + t->params[3] * 10);
            dx = row->x - t->pos[0];
            dz = row->z - t->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
                t->act[0] = ZOMBIE_ACT_MOVE;
                t->act[1] = 0x16;
            } else {
                t->act[0] = ZOMBIE_ACT_MOVE;
                t->act[1] = 0x15;
            }
        } else {
            dx = target->pos[0] - t->pos[0];
            dz = target->pos[2] - t->pos[2];
            dist = Math_SafeSqrt(dx * dx + dz * dz);
            if (target != NULL && t->interest[(u8)t->targetIsNpc][t->targetIndex] >= 0xFA0) {
                if (!(dist <= 150.0f)) {
                    t->act[0] = ZOMBIE_ACT_MOVE;
                    t->act[1] = 4;
                } else {
                    t->act[0] = ZOMBIE_ACT_MOVE;
                    t->act[1] = 6;
                }
            } else {
                t->act[0] = ZOMBIE_ACT_MOVE;
                t->act[1] = 0xA;
            }
        }
        Zombie_SetWait(t);
        Enemy_SetEventCode(t, 0);
    }
}

/* Picks the next action for kind 4 zombies: a grab (action 2 step 12, Zombie_TurnSwipe) when it can act on its target
   and notices it within 150 game units, otherwise a step of action 1 by how interested it is in its target and how far
   away that is.
   Held in row 4 of gZombieChoosersAfterAction, which Enemy_EndAction runs.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChooseActionKind4(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;
    f32 dist;

    if (target != NULL) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (Zombie_CanChaseTarget(t) != 0 &&
            Enemy_Notices(150.0f, t, target, 0x10000, t->unkD55) != 0) {
            Enemy_EnterAction(t, 2, 0xC);
            return;
        }
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        if (target != NULL && t->interest[(u8)t->targetIsNpc][t->targetIndex] >= 0xFA0) {
            if (!(dist <= 150.0f)) {
                t->act[0] = ZOMBIE_ACT_MOVE;
                t->act[1] = 4;
            } else {
                t->act[0] = ZOMBIE_ACT_MOVE;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0;
        }
        Zombie_SetWait(t);
        Enemy_SetEventCode(t, 0);
    }
}

/* Picks the next action for kind 5 zombies: a step of action 1 by how interested it is in its target and how far
   away that is, unless the tests for acting on its target take over.
   Held in row 5 of gZombieChoosersAfterAction and gZombieChoosersOnWander, which Enemy_EndAction and Zombie_StartWander
   runs.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChooseActionKind5(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;
    f32 dist;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (Zombie_CanChaseTarget(t) == 0 ||
        Zombie_ChooseActionByTargetHeight(t) == 0) {
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        if (target != NULL && t->interest[(u8)t->targetIsNpc][t->targetIndex] >= 0xFA0) {
            if (!(dist <= 150.0f)) {
                t->act[0] = ZOMBIE_ACT_MOVE;
                t->act[1] = 4;
            } else {
                t->act[0] = ZOMBIE_ACT_MOVE;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0;
        }
        Zombie_SetWait(t);
        Enemy_SetEventCode(t, 0);
    }
}

/* Picks a step of action 1: lie and wait (0x19) when its interest in its target is low, otherwise the reaching
   chase (0x1B) or step 28 by whether the target is more than 150 game units away; the tests for acting on its target
   may take over.
   Held in row 9 of gZombieChoosersAfterAction and gZombieChoosersOnWander, which Enemy_EndAction and Zombie_StartWander
   runs.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChooseChaseStepByDistance(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;

    if (target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 0xFA0) {
        Enemy_EnterAction(t, 1, 0x19);
        return;
    }
    if (Zombie_CanChaseTarget(t) == 0 ||
        Zombie_ChooseActionByTargetHeight(t) == 0) {
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        if (!(Math_SafeSqrt(dx * dx + dz * dz) <= 150.0f)) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x1B;
        } else {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x1C;
        }
        Zombie_SetWait(t);
        Enemy_SetEventCode(t, 0);
    }
}

/* Sets the scenario event flag that belongs to this zombie's enemy set, for this player.
   Called by EnemySet_SendIntoRoom and Zombie_FinishRouteToDoor.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_SetScenarioEventFlag(s32 idx, s32 on) {
    EnemySet *rec = &gEnemySets[idx & 0xFF];
    s8 k = D_006E57D0[rec->room];

    if (k >= 0) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the cast pair
           extends k again before the multiply */
        EvFlag_PutAsOurs(D_006E57E0[rec->unk29 + (s8)(s32)k * 4], on);
    }
}

/* Chooses lunge, return-to-home, or distance-based pursuit after a reset.
   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (category 6 home-circle action choice)
void Zombie_ChooseHomeAction(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;
    f32 r;
    f32 dist;
    f32 targetDist;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (Zombie_CanChaseTarget(t) != 0 &&
        Enemy_Notices(150.0f, t, target, 0x10000, t->unkD55) != 0) {
        Enemy_EnterAction(t, 2, 0xC);
        return;
    }
    dx = (f32)D_006E5380[t->unkBA7].x - t->pos[0];
    dz = (f32)D_006E5380[t->unkBA7].z - t->pos[2];
    r = (f32)D_006E5380[t->unkBA7].radius;
    dist = Math_SafeSqrt(dx * dx + dz * dz);
    targetDist = t->targetDist;
    if (!(r < dist)) {
        if (target != NULL && t->unkBF8[(u8)t->targetIsNpc][t->targetIndex] >= 4000) {
            if (targetDist > 150.0f) {
                t->act[0] = ZOMBIE_ACT_MOVE;
                t->act[1] = 0x13;
            } else {
                t->act[0] = ZOMBIE_ACT_MOVE;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0;
        }
    } else {
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 0x14;
    }
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}
