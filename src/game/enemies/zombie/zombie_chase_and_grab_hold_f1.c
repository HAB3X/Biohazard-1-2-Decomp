/* FILE 1 ONLY | game > enemies > zombie > zombie_chase_and_grab_hold_f1.c */
/* Zombie (type 1), File 1 only: the chase loops, the walks to a point or mark, how a grab holds its target
   (Zombie_GrabAWaitForHold, Zombie_GrabAHoldClose and their B and C twins), the bite effect (Zombie_ShowBiteEffect),
   the death step (Zombie_StepBackAndDie) and the choice of the next action by kind (Zombie_ChooseActionKind4,
   Zombie_ChooseActionKind5).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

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

/* Chases its target while its first motion plays (at its speed times unkC40, its motion speed); leaves the chase
   when the target is near (within 100 game units) and in front of it (inside half its view each side), when it has
   no target (enemy mark 0x800 off) or when it comes to a slope (unkD45, the slope under it); otherwise, when its
   motion ends, starts the motion it chases with (the field at 0xD62).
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

/* Chases, looping its motion: steers to its goal. When the target is near (within 100 game units) and in front of it
   (inside half its view each side), it picks what to do next; with no target any more (enemy mark 0x800 off) it rushes
   on (step 5) or idles. On a slope (unkD45, the slope under it: 1 up, -1 down) it takes the slope chase; else, when its
   plays of the motion run out, it ends the chase. The fields read here by their place in the record: 0xC40 its motion
   speed (unkC40), 0xC44 its goal, 0xC8C its view (sightAngle), 0xD62 the motion it chases with.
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

/* Action 1, step 14: walks to its destination (the place at 0xC44), turning to it; within 50 game units it picks what
   to do next, otherwise on a slope (unkD45) it starts the slope step (15 uphill, 16 downhill).
   Runs every frame it is in that step's walking piece; you see it walk to a place.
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

/* Like Zombie_GoToPointLoop, but first looks for a locked door 100 game units ahead at a height of 110
   (Coll_DoorLockAhead) and starts the approach step (action 1 step 18, Zombie_ApproachObstacle) when it finds one.
   It walks at its type's speed (D_00239D80).
   Runs every frame it is in that walking piece; you see it walk up to a door that blocks it.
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

/* The same walk as Zombie_GoToPointLoop (to the place at 0xC44), used while the zombie walks to its mark: it walks on
   unless its motion has reached its second part and it can act on its target (both tests must pass to stop it).
   Runs every frame it is in that walking piece of action 1, step 21 (Zombie_WalkToMark); you see it walk to its spot.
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

/* Action 1, step 22: turns to the heading of its region (kept in timer2, which this step uses for a heading, not a
   time) and starts its next motion (0x69) when the turn is done, then moves 5 game units a frame toward its
   destination until it is within 5. The byte at 0xC82 (skipRootMotion) is set: its animation does not move it.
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

/* Action 1, step 29: the zombie walks after the character linked to it (the pointer at 0x24 of its record). With no
   such character, or when that character's status (the word at 0xBA0) no longer has the 0x20000000 mark, it ends the
   action and chooses again. Else it looks 120 game units ahead at a height of 110 (Coll_DoorLockAhead): unless a door
   lock is there (answer 2), it goes on to piece 4, its attack off (mark 1 of parts[33] on), with motion 0x59. With
   the lock there it keeps stepping 10 game units a frame towards its goal (the place at 0xC44).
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

/* Action 2, step 0, piece 1: waits for its target to be held (the target's motionKind 0xB0, the held pose), then
   starts its grab motion (0x3E) and works out the move (kept in unkCC and unkD4) to its place 70 game units in front
   of the target (D_006E5428 turned the way it faces, from the target); piece 2 makes that move over 5 frames (timer0).
   The held character's grab byte (unkB1C[2]) becomes 0x62 and the byte at 0xCEF is cleared (not known yet). When its
   wait (timer2) runs out first it gives up (Enemy_StartAction1ByOnline).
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

/* Action 2, step 0: moves a fifth of the way to its place beside its target each frame (the move kept in unkCC and
   unkD4), for five frames, while its motion plays, then starts the next motion (0x5E, piece 3). Grab answer 6 sends it
   to piece 6 with motion 0x40 at once.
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

/* Action 2, step 0: keeps beside its target at the close hold place (35 game units in front of it, D_006E5460) and
   plays its holding motions (0x5D and 0x5E by turns, timer1 more times). By the grab answer (grabAnswer, set as the
   held player struggles; what each answer stands for in the game has not been checked): 5, piece 6 with motion 0x41
   and a wait of 0x8A (138 frames, about 4.6 seconds); 3, on to piece 4 with motion 0x4C, turned to the target; 4 or 6,
   piece 6 with motion 0x40. When its holding plays run out, piece 6 with motion 0x40, and the held character's grab
   byte (unkB1C[2]) becomes 0x63.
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

/* Action 2, step 0: keeps beside its target at the far hold place (14 game units in front of it, D_006E5470) and
   plays its holding motions. By the grab answer (as in Zombie_GrabAHoldClose): 4, 5 and 6 each end the hold their own
   way (a wait of 0x6A, 106 frames, about 3.5 seconds, for one of them); the held character's grab byte (unkB1C[2])
   becomes 2 at the end.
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

/* Action 2, step 1, piece 1: the second grab (as Zombie_GrabAWaitForHold, with its own motion and place): waits for
   its target to be held (motionKind 0xB0, the held pose), then starts its grab motion and works out the move (kept in
   unkCC and unkD4) to its place 85 game units in front of the target (D_006E5490); the held character's grab byte
   (unkB1C[2]) becomes 0x62 and the byte at 0xCEF is cleared. When its wait runs out first it gives up.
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

/* Action 2, step 1: moves a fifth of the way to its place beside its target each frame (the move kept in unkCC and
   unkD4), for five frames, while its motion plays, then starts the next motion. Grab answer 6 sends it to piece 6
   with motion 0x44 at once.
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

/* Action 2, step 1: keeps beside its target at the close hold place (35 game units in front of it, D_006E54C0) and
   plays its holding motions, as Zombie_GrabAHoldClose does; by the grab answer (grabAnswer: 3, 4, 5 or 6, set as the
   held player struggles) it moves on, one answer with a wait of 0x66 (102 frames, 3.4 seconds). When its holding
   plays run out the held character's grab byte (unkB1C[2]) becomes 0x63.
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

/* Action 2, step 1: keeps beside its target at the far hold place (14 game units in front of it, D_006E54D0) and
   plays its holding motions, as Zombie_GrabAHoldFar does; grab answers 4, 5 and 6 end the hold (one with a wait of
   0x6C, 108 frames, 3.6 seconds); the held character's grab byte (unkB1C[2]) becomes 2 at the end.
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
    /* its head bone (14 with the other body, else 21): the model's list of bone matrices starts at byte 0x820, one
       pointer (4 bytes) a bone; the matrix's last row is the bone's place */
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

/* Action 2, step 2, piece 1: waits for its target to be held (the target's motionKind 0xB0, the held pose), then
   starts its grab motion and moves to its place by the target (16 game units to the side and 88 in front,
   D_006E5508); the held character's grab byte (unkB1C[2]) is set and the byte at 0xCEF cleared. When its wait runs
   out first it gives up: it lies and waits (action 1, step 25, 0x19).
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

/* Action 2, step 8, piece 1: waits for its target to be held (the target's motionKind 0xB0, the held pose), then
   starts its grab motion (0x6F) standing at its enemy set's place (D_0071A040 and D_0071A048, the set's x and z) plus
   42 game units in front (D_006E5568, turned the way it faces), and marks the held character's grab byte (the byte at
   0xB1E) with 0x62. When its wait (timer2) runs out first, it goes back to its post (step 7).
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

/* Moves the zombie 4 game units back a frame (D_006E5598) along its facing while its motion plays; when it ends the
   zombie dies: its reaction timer starts at step 8 (Enemy_StartReactionTimerAtStep), its enemy set is marked dead,
   and it goes to down step 8 (Zombie_Reappear, which brings it back later).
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

/* Action 4 (down): lies in its waiting motion; when its own wait (timer1) runs out it gets up (action 4 step 3,
   Zombie_GetUpNoBlend). A zombie with no health left waits until its enemy set's timer reads 0xFF (gEnemySetTimer:
   ready to come back), then comes back with the health its set's record keeps (D_0071A04E). Between plays it rests 1
   to 3 seconds ((a random 0 to 119, plus 60) sixtieths, divided by gFrameStep).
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

/* Action 7 (door): turns toward the stored heading and moves 5 game units a frame toward the stored point (the place
   at 0xD48) until it is within 5 game units, while its motion plays on. The field at 0x54A is set to 4 and the byte
   at 0xC82 (skipRootMotion) to 1: its animation does not move it (what 0x54A is for is not known yet).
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

/* Action 7 (door): holds its pose, tells the other players where it is every 2 seconds (0x3C, 60 frames at 30 a
   second; this count is not divided by gFrameStep) and moves on when the door opens (its state, Switch_GetStatus, is
   1, 5 or 6, or the door zone answers with door action 7). unkC82 (skipRootMotion) is set: its animation does not move
   it; unkAB8, unkAB9 and unk115 are door bytes whose use is not known yet.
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

/* Shows the zombie and plays three motions in turn (getting up, motion 0x36; its fast walk, motion 8; and motion
   0x68, which has not been checked), then goes to action 4, step 12 (0xC, Zombie_GetUpBlend). A kind 1 zombie (unk4)
   that follows a room script starts it over (unkD58 and its set's scriptStep 0); unkC37 0 is its normal walk.
   Runs every frame it is in action 10 (Zombie_ReenterRoom), step 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_AppearSequence(Thing *t) {
    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8; /* the 8 enemy mark on (not known yet) */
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

/* Shows the zombie walking in (its fast walk, motion 8) for 3 seconds (180 sixtieths), then ends the action and lets
   it choose anew (Enemy_SaveOldActionAndEnd). In scenario 1 (Outbreak), room 1, variant 1 (the three numbers of
   gOptionsScenario all 1) it plays the whole walk and the last motion instead and goes to action 4 step 12
   (Zombie_GetUpBlend).
   Runs every frame it is in action 10 (Zombie_ReenterRoom), step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_AppearTimedOrSkip(Thing *t) {
    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8; /* the 8 enemy mark on (not known yet) */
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

/* Picks the next step of action 1 for a zombie on a marked route: head for its route point (step 21,
   Zombie_WalkToMark), or
   act there (step 22, Zombie_ActAtMark) within 50 game units of it; off the route, by how interested it is in its
   target and how far away that is.
   Held in row 2 of gZombieChoosersAfterAction, gZombieChoosersAfterMove and gZombieChoosersOnWander, which
   Enemy_EndAction, Enemy_SaveOldActionAndEnd and Zombie_StartWander run.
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
   run.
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

/* Picks a step of action 1: lie and wait (step 25, 0x19) when its interest in its target is low, otherwise the
   reaching chase (step 27, 0x1B) or step 28 (Zombie_LieAfterGrab) by whether the target is more than 150 game units
   away; the tests for acting on its target
   may take over.
   Held in row 9 of gZombieChoosersAfterAction and gZombieChoosersOnWander, which Enemy_EndAction and Zombie_StartWander
   run.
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
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 0xFA0) { /* interest 4000 (it builds up to 8191) */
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

/* Sets the scenario event flag that belongs to this zombie's enemy set, for this player: the flag number comes from
   the tables D_006E57D0 and D_006E57E0, by the set's unk29 number. It runs as the zombie leaves through a door.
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

/* Chooses what a home-keeping zombie (kind 7) does next. When it can chase its target and notices it within 150 game
   units (Enemy_Notices, a view of 0x10000, all round, and unkD55), it lunges (action 2, step 12, 0xC). Else, inside its
   home circle (D_006E5380, its row picked by unkBA7: a centre and a radius): with a target it is keen on (interest,
   unkBF8, 4000 or more; it builds up to 8191) more than 150 game units away it goes direct (step 19, 0x13), nearer it
   pauses (step 6); with no such target it idles (step 0). Outside the circle it goes home (step 20, 0x14,
   Zombie_ReturnHome).
   Runs when a kind 7 zombie's action ends or it starts to wander (row 7 of gZombieChoosersOnWander and
   gZombieChoosersAfterAction).
   Name: worked out from what it does (first given by a fan's label list).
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
