/* FILE 1 ONLY | game > enemies > zombie > zombie_patrol_and_hit_f1.c */
/* Zombie (type 1), File 1 only: the patrol loop (Zombie_PatrolLoop), the
   first pieces of the grabs (Zombie_GrabAStart), the recovery from a hit (Zombie_RecoverFromHit,
   Zombie_ReactByHitSide), the lying waits, the choice of its next step of action 1 (Zombie_ChooseWalkStepBySlope and
   others) and the door waits.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "zombie_zone_f1.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "item.h"
#include "options.h"
#include "game.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "thanatos.h"
#include "game_enemies_zombie_decls.h"
#include "hit_shapes_decls.h"
#include "game_enemies_zombie_file_types.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "game_enemies_licker_decls.h"
#include "game_enemies_thanatos_decls.h"
#include "enums/act_zombie.h"



void Enemy_SaveOldActionAndEnd(Thing *t);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
void Enemy_EnterAction(Thing *t, s32 act, s32 step);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);

extern u8 D_0071A054[];
extern u8 D_0071A06E[];



void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_ResetColour(Thing *t);

extern u8 gFrameStep;

void Zombie_StartWander(Thing *t);
void Enemy_EndAction(Thing *t);
void Enemy_StartAction1ByOnline(Thing *t);
s32 Zombie_CanChaseTarget(Thing *t);
s32 Zombie_ChooseActionByTargetHeight(Thing *t);
s32 Coll_DoorLockAhead(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);

typedef struct {
    u8 pad0[0xC44];
    f32 goal[3];
} PatrolGoalView;

/* The actor's walk to a destination: its position, the next point on the way and the destination. */
typedef struct {
    u8 pad0[0x38];
    Vec3 pos;
    u8 pad1[0xC44 - 0x44];
    Vec3 next;
    u8 pad2[0xC9B - 0xC50];
    s8 node;
    u8 pad3[0xD6C - 0xC9C];
    Vec3 goal;
} PatrolDestView;

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);

typedef struct {
    u8 pad0[0xC44];
    Vec3 goal;
    u8 padC50[0xD6C - 0xC50];
    Vec3 home;
} PatrolHomeView;

void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
s32 Enemy_TurnYawLimited(Actor *t, s16 turn, s16 step);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);
s32 Zombie_IsDeadToRespawn(Thing *t);
void Zombie_AlignPoseToSlope(Thing *t, s8 reverse);
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);

/* The part of an actor that selects its rectangle: a list number (negative for none) and the index in that list. */
typedef struct {
    u8 pad0[0xBA7];
    u8 rectIndex; /* 0xBA7 */
    u8 padBA8[0xD79 - 0xBA8];
    s8 rectList;  /* 0xD79 */
} ActorRectRef;

typedef struct {
    u8 pad[0xB98];
    u8 route;
} PatrolRouteView;
void *EnemySet_FindRouteList(void *rec);
void EnemySet_AdvanceRouteCursor(void *rec, void *seq);
void Enemy_PickRoutePoint(void *out, s32 node, s32 scen);

/* Action 1, step 10 (patrol): turns toward its route goal while it walks and picks what to do next when its wait
   ends or it comes to a slope.
   Runs every frame it is in action 1 (Zombie_Move), step 10 (Zombie_Patrol), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PatrolLoop(Thing *t) {
    Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
    Enemy_TurnTowardPoint(t, t->goalPos, t->turnSpeed);
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        Enemy_SaveOldActionAndEnd(t);
        return;
    }
    if (t->enemyFlags & 0x800) {
        t->act[2]++; /* on to the next piece */
        return;
    }
    if (t->unkD45 == 1) {
        Enemy_EnterAction(t, 1, 2); /* to Zombie_WalkSlopePlus */
    } else if (t->unkD45 == -1) {
        Enemy_EnterAction(t, 1, 3); /* to Zombie_WalkSlopeMinus */
    }
}

/* Action 1, step 10 (patrol): turns toward its route goal while its patrol motion plays, then picks what to do
   next when it ends.
   Runs every frame it is in action 1 (Zombie_Move), step 10 (Zombie_Patrol), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PatrolRecheck(Thing *t) {
    Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
    Enemy_TurnTowardPoint(t, t->goalPos, t->turnSpeed);
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
            return;
        }
        t->act[2] = 2;
        return;
    }
    if (t->unkD45 == 1) {
        Enemy_EnterAction(t, 1, 2); /* to Zombie_WalkSlopePlus */
    } else if (t->unkD45 == -1) {
        Enemy_EnterAction(t, 1, 3); /* to Zombie_WalkSlopeMinus */
    }
}

/* Action 1, step 14: when its motion ends, picks what to do next.
   Runs every frame it is in action 1 (Zombie_Move), step 13 (Zombie_ChaseAround), piece 5.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoToPointFinish(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        Enemy_EndAction(t);
    }
}

/* Action 1, step 15, piece 0: checks whether the way to its goal is blocked, picks its next point and starts
   one of two walking motions.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoSlopePlusStart(Thing *t) {
    PatrolDestView *v = (PatrolDestView *)t;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++; /* on to the next piece */
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    if (t->unkC37 != 0) {
        Zombie_SetMotionBlend(t, 0xC, 0);
    } else {
        Zombie_SetMotionBlend(t, 0xB, 0);
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 16, piece 0: checks whether the way to its goal is blocked, picks its next point and starts
   one of two other walking motions.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoSlopeMinusStart(Thing *t) {
    PatrolDestView *v = (PatrolDestView *)t;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++; /* on to the next piece */
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    if (t->unkC37 != 0) {
        Zombie_SetMotionBlend(t, 0xE, 0);
    } else {
        Zombie_SetMotionBlend(t, 0xD, 0);
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 18: plays its approach motion and probes ahead: with nothing there it starts the next motion,
   with something there it walks five units a frame toward the stored goal until it is within 40 game units of it.
   Runs every frame it is in action 1 (Zombie_Move), step 18 (Zombie_ApproachObstacle), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ApproachObstacleProbe(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    f32 off[3];
    f32 dx;
    f32 dz;
    s16 yaw;

    if (Actor_AdvanceMotionTracks(t, 1.0f) != 2 ||
        Zombie_CanChaseTarget(t) == 0 ||
        Zombie_ChooseActionByTargetHeight(t) == 0) {
        off[0] = 0.0f;
        off[1] = 110.0f;
        off[2] = 150.0f;
        if (Coll_DoorLockAhead(t, off, t->rot[1], hit, normal) != 1) {
            t->act[2]++; /* on to the next piece */
            t->parts[33] |= 1;
            Zombie_SetMotionBlend(t, 0x59, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        } else {
            dx = ((PatrolGoalView *)t)->goal[0] - t->pos[0];
            dz = ((PatrolGoalView *)t)->goal[2] - t->pos[2];
            if (!(Math_SafeSqrt(dx * dx + dz * dz) < 40.0f)) {
                yaw = Geom_HeadingTo(t->pos, ((PatrolGoalView *)t)->goal);
                t->pos[0] += 5.0f * Angle_Sin16(yaw);
                t->pos[2] += 5.0f * Angle_Cos16(yaw);
            }
        }
    }
}

/* Action 1, step 18: when its motion ends, picks what to do next.
   Runs every frame it is in action 1 (Zombie_Move), step 18 (Zombie_ApproachObstacle), piece 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ApproachObstacleFinish(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        Enemy_EndAction(t);
    }
}

/* Action 1, step 20: sets its home as its goal, steps its motion and turns toward it, and ends when it is there.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ReturnHomeLoop(Thing *t) {
    PatrolHomeView *v = (PatrolHomeView *)t;
    f32 dx;
    f32 dz;

    v->goal = v->home;
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    Enemy_TurnTowardPoint(t, &v->goal.x, t->turnSpeed);
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        dx = v->goal.x - t->pos[0];
        dz = v->goal.z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            Enemy_SaveOldActionAndEnd(t);
        }
    }
}

/* Action 1, step 22: when its get-up motion ends, picks what to do next.
   Runs every frame it is in action 1 (Zombie_Move), step 22 (Zombie_ActAtMark), piece 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ActAtMarkDone(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        Enemy_EndAction(t);
    }
}

/* Plays its lying motion and waits for a target to come near; then, after a wait, it gets up (action 4).
   Runs every frame it is in action 1 (Zombie_Move), step 34.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieUntilTargetNear(Thing *t) {
    f32 reach;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x33, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 0.0f); /* move the animation on by one frame */
        if (t->enemyFlags & 0x800) {
            reach = 100.0f * (f32)(u32)t->params[5];
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (t->targetDist <= reach) {
                t->act[2]++; /* on to the next piece */
                t->timer1 = (t->params[6] * 0x3C) / gFrameStep;
                Enemy_ClearAndSendEvent(t, 0);
            }
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 0.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 3); /* to Zombie_GetUpNoBlend */
        }
        break;
    }
}

/* Plays its other lying motion and waits for a target to come near; then, after a wait, it gets up (action 4).
   Runs every frame it is in action 1 (Zombie_Move), step 35.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieUntilTargetNearOtherPose(Thing *t) {
    f32 reach;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x32, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 0.0f); /* move the animation on by one frame */
        if (t->enemyFlags & 0x800) {
            reach = 100.0f * (f32)(u32)t->params[5];
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (t->targetDist <= reach) {
                t->act[2]++; /* on to the next piece */
                t->timer1 = (t->params[6] * 0x3C) / gFrameStep;
                Enemy_ClearAndSendEvent(t, 0);
            }
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 0.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 1); /* to Zombie_GetUpPoseA */
        }
        break;
    }
}

/* Action 2, step 0, piece 0: sets a wait of one second and goes on to piece 1.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 0 (Zombie_GrabA), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabAStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer2 = 60 / gFrameStep;
}

/* Action 2, step 6, piece 3: turns to its heading; when it touches a target it grabs it with its grab sound and
   starts the first or second kind of hold, and when its motion ends it goes on to action 1 step 6 (Zombie_Pause).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 6 (Zombie_HalfTurnGrab), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HalfTurnGrabFace(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        Enemy_EnterAction(t, 1, 6); /* to Zombie_Pause */
        return;
    }
    if (t->grabAnswer == 1) {
        if (Enemy_TakeTouchedAsTarget(t) != 0) {
            request_spatial_actor_sound_bank12(t, 0xE, 0);
            if (FIELD(t, u8, 0xB1F) == 0) {
                Enemy_EnterAction(t, 2, 0); /* to Zombie_GrabA */
                return;
            }
            Enemy_EnterAction(t, 2, 1); /* to Zombie_GrabB */
        }
    } else if (Enemy_TurnYawLimited(&t->actor, t->timer2 - t->rot[1], 0x800) != 0) {
        t->act[2]++; /* on to the next piece */
    }
}

/* Action 2, step 9, piece 4: when its motion ends, sets one of its part flags and picks what to do next for the
   kind of game being played.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 9 (Zombie_TurnAttack), piece 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnAttackFinish(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->parts[33] |= 1;
        Enemy_StartAction1ByOnline(t);
    }
}

/* Action 2, step 12, piece 4: when its motion ends (it plays at 1.5 times speed), sets one of its part flags
   and goes back to its start state.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnSwipeEnd(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        Enemy_SaveOldActionAndEnd(t);
    }
}

/* Action 2, step 11, piece 1: when its motion ends, sets one of its part flags and picks what to do next for
   the kind of game being played.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 12 (Zombie_TurnSwipe), piece 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_SwipeFinish(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        Enemy_StartAction1ByOnline(t);
    }
}

/* Action 3 (hit reaction): plays its recovery motion, then sends it to action 4 (down) by its health when the
   motion ends.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_RecoverFromHit(Thing *t) {

    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gEnemySets[t->set].dead &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionFromFrame(t, 0x29, 0, 16.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (Zombie_IsDeadToRespawn(t) != 0) {
                Enemy_EnterAction(t, 4, 0xB);
                break;
            }
            Enemy_EnterAction(t, 4, 2); /* to Zombie_LieThenGetUp */
            break;
        }
        if (t->unkD45 != 0 && !(t->layers[0].frame <= 100.0f)) {
            Zombie_AlignPoseToSlope(t, 1);
        }
        break;
    }
}

/* Action 3 (hit reaction): plays the stagger motion for the side it was hit on, then the recovery motion, and sends
   it to action 4 (down) by its health.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ReactByHitSide(Thing *t) {

    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gEnemySets[t->set].dead &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (FIELD(t, u8, 0xB1F) == 0) {
            Zombie_SetMotionBlend(t, 0x21, 0);
            break;
        }
        Zombie_SetMotionBlend(t, 0x22, 0);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x29, 0);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (Zombie_IsDeadToRespawn(t) != 0) {
                Enemy_EnterAction(t, 4, 0xB);
                break;
            }
            Enemy_EnterAction(t, 4, 2); /* to Zombie_LieThenGetUp */
            break;
        }
        if (t->unkD45 != 0 && !(t->layers[0].frame <= 100.0f)) {
            Zombie_AlignPoseToSlope(t, 1);
        }
        break;
    }
}

/* A step that only ends the current action (see the end-action function in zombie_state.c).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), steps 30, 31, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50,
   51, 52, 53 and 54.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_EndActionStep(Thing *t) {
    Enemy_EndAction(t);
}

/* Plays its lying motion, waits for its enemy set to become active and then for its timer, then starts walking
   (action 1 step 34, Zombie_LieUntilTargetNear).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 38.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieThenStart(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Zombie_SetMotion(t, 0x33, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 0.0f); /* move the animation on by one frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 0.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x22;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Plays its other lying motion, waits for its enemy set to become active and then for its timer, then starts
   walking (action 1 step 35, Zombie_LieUntilTargetNearOtherPose).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 39.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieThenStartOtherPose(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Zombie_SetMotion(t, 0x32, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 0.0f); /* move the animation on by one frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 0.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x23;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 7 (door): steps its motion and, by the state of its door, starts waiting or the motion for what happened.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 9.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitAtDoorByStatus(Thing *t) {
    t->moveFlags = 5;
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    switch (Switch_GetStatus((u8)t->doorId)) {
    case 0:
    case 5:
        break;
    case 1:
    case 6:
        t->act[2] = 3;
        FIELD(t, s8, 0xD7A) = 1;
        t->timer1 = 0x78 / gFrameStep;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 2:
    case 3:
    case 4:
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x57, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* Action 7 (door): moves to a waiting step or a result step by the state of its door.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInDoor), piece 2; action 7 (Zombie_UseDoor),
   step 6 (Zombie_ComeInLinkedDoor), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_EnterDoorStepByStatus(Thing *t) {

    switch (Switch_GetStatus(D_0071A054[t->set * 0x60])) {
    case 1:
    case 6:
        t->act[2] = 1;
        t->shadow = 1;
        FIELD(t, s8, 0xD7A) = 1;
        t->timer1 = D_006E56E0[*(s16 *)(D_0071A06E + t->set * 0x60)];
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Switch_SetUpFromZone(t, D_0071A054[t->set * 0x60]);
        break;
    case 4:
        t->act[2] = 3;
        FIELD(t, s8, 0xD7A) = 1;
        t->timer1 = 0x1E;
        Actor_StartDoorModelProgram(t, (u8)t->doorModel);
        break;
    case 5:
        break;
    }
}

/* Action 7: steps its motion and counts a wait down; when it ends, goes to piece 1 and starts its walking motion.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInDoor), piece 3; action 7 (Zombie_UseDoor),
   step 6 (Zombie_ComeInLinkedDoor), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitThenWalkOn(Thing *t) {

    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        t->act[2] = 1;
        t->shadow = 1;
        t->timer1 = D_006E56E0[*(s16 *)(D_0071A06E + t->set * 0x60)];
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Switch_SetUpFromZone(t, D_0071A054[t->set * 0x60]);
    }
}

/* Action 7: when its motion ends, goes on to the next piece and starts its idle motion.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInDoor), piece 6; action 7 (Zombie_UseDoor),
   step 6 (Zombie_ComeInLinkedDoor), piece 6.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_NextPhaseWhenDone(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0, 0);
    }
}

/* Plays its walking motion four times in view of the players, then gets up (action 4 step 12, Zombie_GetUpBlend).
   Runs every frame it is in action 10 (Zombie_ReenterRoom), step 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ComeInFourCycles(Thing *t) {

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
        t->timer1 = 4;
        Zombie_SetMotion(t, 0xA, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            gEnemySets[t->set].scriptStep = 0;
        }
        Enemy_ResetColour(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            if (--t->timer1 <= 0) {
                Enemy_EnterAction(t, 4, 0xC);
            }
        }
        break;
    }
}

/* Picks its next step of action 1: walks up to something solid it finds 120 game units ahead (step 18); otherwise at
   random idles (step 0) or walks, on a slope the slope step, on flat ground the plain route walk (step 1).
   Held in row 0 of gZombieChoosersAfterMove, which Enemy_SaveOldActionAndEnd runs.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChooseWalkStepBySlope(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    Vec3 off;
    s8 slope;

    off.x = 0.0f;
    off.y = 110.0f;
    off.z = 120.0f;
    if (Coll_DoorLockAhead(t, &off.x, t->rot[1], hit, normal) == 1) {
        Enemy_EnterAction(t, 1, 0x12);
        return;
    }
    if (random_number(1) & 1) {
        t->nextStep = 0;
    } else {
        slope = t->unkD45;
        if (slope == 1) {
            t->nextStep = 2;
        } else if (slope == -1) {
            t->nextStep = 3;
        } else {
            t->nextStep = 1;
        }
    }
    t->act[0] = ZOMBIE_ACT_MOVE;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Starts following its route without stopping (action 1 step 23, Zombie_FollowRoute).
   Held in row 3 of gZombieChoosersAfterAction, gZombieChoosersAfterMove and gZombieChoosersOnWander, which
   Enemy_EndAction, Enemy_SaveOldActionAndEnd and Zombie_StartWander runs.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_EnterFollowRoute(Thing *t) {
    t->act[0] = ZOMBIE_ACT_MOVE;
    t->act[1] = 0x17;
}

/* Picks its first step of action 1 at random (or by its slope) and tells the other players.
   Held in row 4 of gZombieChoosersAfterMove, which Enemy_SaveOldActionAndEnd runs.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChooseStepRandomly(Thing *t) {
    s8 slope;

    if (random_number(1) & 1) {
        t->nextStep = 0;
    } else {
        slope = t->unkD45;
        if (slope == 1) {
            t->nextStep = 2;
        } else if (slope == -1) {
            t->nextStep = 3;
        } else {
            t->nextStep = 1;
        }
    }
    t->act[0] = ZOMBIE_ACT_MOVE;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Picks its next step of action 1: walks up to something solid it finds 120 game units ahead (step 18); otherwise at
   random idles (step 0) or walks, on a slope the slope step, on flat ground the patrol (step 10).
   Held in row 8 of gZombieChoosersAfterMove, which Enemy_SaveOldActionAndEnd runs.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChoosePatrolStepBySlope(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    Vec3 off;
    s8 slope;

    off.x = 0.0f;
    off.y = 110.0f;
    off.z = 120.0f;
    if (Coll_DoorLockAhead(t, &off.x, t->rot[1], hit, normal) == 1) {
        Enemy_EnterAction(t, 1, 0x12);
        return;
    }
    if (random_number(1) & 1) {
        t->nextStep = 0;
    } else {
        slope = t->unkD45;
        if (slope == 1) {
            t->nextStep = 2;
        } else if (slope == -1) {
            t->nextStep = 3;
        } else {
            t->nextStep = 0xA;
        }
    }
    t->act[0] = ZOMBIE_ACT_MOVE;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Starts going for its target (action 1 step 4, Zombie_Chase).
   Held in row 4 of gZombieChoosersOnWander, which Zombie_StartWander runs.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_EnterGoToTarget(Thing *t) {
    Enemy_EnterAction(t, 1, 4); /* to Zombie_Chase */
}

/* Tells whether the thing stands inside the zone rectangle the zombie selected from the room's list; a zombie with
   none selected accepts everything.
   Called by Zombie_ChooseNextAction.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Zombie_IsTargetInZone(ActorRectRef *a, Thing *t) {
    XzRect *r;
    f32 x0, z0, x1, z1;
    s32 list = a->rectList;

    if (list >= 0) {
        r = D_006E5040[(s8)list];
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the integer sum
           keeps the offset as the left operand of the addu; the cast re-extends the list byte */
        r = (XzRect *)((a->rectIndex << 3) + (u32)r);
        x0 = r->x0;
        z0 = r->z0;
        x1 = r->x1;
        z1 = r->z1;
        if (t->pos[0] < x0 || t->pos[0] > x1 || t->pos[2] < z0 || t->pos[2] > z1) {
            return 0;
        }
    }
    return 1;
}

/* Advances its route (marking its enemy set for kind 1), picks the first route point for the node, tells the other
   players a random door transition and goes to action 7 step 2 (Zombie_DoorDelay).
   Called by Zombie_LeaveByDoor and Zombie_WaitSlopeAndCrossDoor.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_FinishRouteToDoor(Thing *t, s8 node, void *desc) {
    PatrolRouteView *v = (PatrolRouteView *)t;
    Vec3 pt;
    void *seq;

    if (FIELD(t, u8, 4) == 1) {
        Enemy_SetScenarioEventFlag(v->route, 1);
    }
    seq = EnemySet_FindRouteList(&gEnemySets[v->route]);
    if (seq != 0) {
        EnemySet_AdvanceRouteCursor(&gEnemySets[v->route], seq);
    }
    Enemy_PickRoutePoint(&pt, node, FIELD(t, s8, 0x1E2));
    EnemySet_MoveThroughLinkAndTell(t, desc, 0x23, random_number(1) & 7);
    Enemy_EnterAction(t, 7, 2); /* to Zombie_DoorDelay */
}
