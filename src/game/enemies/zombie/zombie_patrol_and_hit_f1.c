/* FILE 1 ONLY | game > enemies > zombie > zombie_patrol_and_hit_f1.c */
/* Zombie (type 1), File 1 only: the patrol loop (Zombie_PatrolLoop), the
   first pieces of the grabs (Zombie_GrabAStart), the recovery from a hit (Zombie_RecoverFromHit,
   Zombie_ReactByHitSide), the lying waits, the choice of its next step of action 1 (Zombie_ChooseWalkStepBySlope and
   others) and the door waits.

   When the game runs them: each piece runs every frame the zombie is in it. Times: a count set as N / gFrameStep is
   N 60ths of a second (gFrameStep is 2 in normal play, which runs 30 frames a second); a plain count lowered by 1 a
   frame counts 30 a second. Distances are game units; angles 0x10000 a full turn.

   The "Runs every frame it is in" lines give each function's place in the enemy's tables: act[0] is the action,
   act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"; docs/enemies/zombie.md
   lists them in words). Steps and pieces are numbered from 0; tables kept in File 1's main program (gZombieRushPieces
   and the like) are named where they are used. The contact flag (bit 0 of contactFlags, parts[33]) off lets its blows
   touch a player; on, they touch no one. Door states (Switch_GetStatus) are listed in zombie_enemy45_f2.c's top
   comment: 1 and 6 the way is open, 4 an ordinary shut door, 5 a door it waits at, 2 and 3 shut by the room's flags.
   Door lock states come from Coll_DoorLockAhead: 1 is a door it can open.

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

/* A File 1 zombie patrols: it walks on along its route, turning toward its goal, while its patrol time runs (3 to 6
   seconds); when that is up it ends the move. With a target (enemy flag 0x800) it goes on to the next piece
   (Zombie_PatrolRecheck); on a slope it switches to the slope walk (action 1, step 2 uphill, 3 downhill). You see it
   walk its round.
   Runs every frame it is in action 1 (Zombie_Move), step 10 (Zombie_Patrol), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PatrolLoop(Thing *t) {
    Enemy_UpdateRouteGoal(t, 1, t->unkB9D); /* move its goal along its route (unkB9D: its route group) */
    Enemy_TurnTowardPoint(t, t->goalPos, t->turnSpeed);
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) { /* its patrol time (3 to 6 seconds, from Zombie_SetWait) is up */
        Enemy_SaveOldActionAndEnd(t);
        return;
    }
    if (t->enemyFlags & 0x800) { /* enemy flag 0x800: it has a target: on to piece 3 */
        t->act[2]++; /* on to the next piece */
        return;
    }
    if (t->unkD45 == 1) {
        Enemy_EnterAction(t, 1, 2); /* to Zombie_WalkSlopePlus */
    } else if (t->unkD45 == -1) {
        Enemy_EnterAction(t, 1, 3); /* to Zombie_WalkSlopeMinus */
    }
}

/* A File 1 zombie on patrol that has a target walks on, turning toward its route goal, until its patrol motion ends;
   then it starts wandering toward the target (Zombie_StartWander, its kind's choice), or with no target left goes
   back to patrolling (piece 2). On a slope it switches to the slope walk (action 1, step 2 uphill, 3 downhill).
   Runs every frame it is in action 1 (Zombie_Move), step 10 (Zombie_Patrol), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PatrolRecheck(Thing *t) {
    Enemy_UpdateRouteGoal(t, 1, t->unkB9D); /* move its goal along its route (unkB9D: its route group) */
    Enemy_TurnTowardPoint(t, t->goalPos, t->turnSpeed);
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) { /* 1: the motion has ended */
        if (t->enemyFlags & 0x800) { /* it has a target: start wandering toward it */
            Zombie_StartWander(t);
            return;
        }
        t->act[2] = 2; /* no target: back to patrolling */
        return;
    }
    if (t->unkD45 == 1) {
        Enemy_EnterAction(t, 1, 2); /* to Zombie_WalkSlopePlus */
    } else if (t->unkD45 == -1) {
        Enemy_EnterAction(t, 1, 3); /* to Zombie_WalkSlopeMinus */
    }
}

/* The end of a File 1 zombie's chase round an obstacle: when its motion ends it ends the action (Enemy_EndAction picks
   the next). gZombieChaseAroundPieces holds it as piece 5 of step 13; the name comes from step 14's (going to a
   point), which ends the same way.
   Runs every frame it is in action 1 (Zombie_Move), step 13 (Zombie_ChaseAround), piece 5.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoToPointFinish(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
        Enemy_EndAction(t);
    }
}

/* Starts a File 1 zombie going uphill to the point its chase round an obstacle picked: it heads straight for its
   goal, or for the next route point when a wall is in the way, and starts its uphill walk (0xC when it was already
   walking, unkC37 set; else 0xB). Then the next piece (Zombie_GoSlopePlusLoop).
   Runs once, as piece 0 of action 1, step 15 (gZombieGoSlopePlusPieces, in File 1's main program).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoSlopePlusStart(Thing *t) {
    PatrolDestView *v = (PatrolDestView *)t;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++; /* on to the next piece */
    /* a wall between it and its goal (on a line 20 units up; 0x20FFFF: the kinds of wall it tests): head for the
       next route point on the way round, else straight for the goal */
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    if (t->unkC37 != 0) { /* it was walking: its uphill walk 0xC; else 0xB */
        Zombie_SetMotionBlend(t, 0xC, 0);
    } else {
        Zombie_SetMotionBlend(t, 0xB, 0);
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* The same as Zombie_GoSlopePlusStart downhill: straight for its goal or round a wall, in its downhill walk (0xE when
   it was already walking, else 0xD). Then the next piece (Zombie_GoSlopeMinusLoop).
   Runs once, as piece 0 of action 1, step 16 (gZombieGoSlopeMinusPieces, in File 1's main program).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoSlopeMinusStart(Thing *t) {
    PatrolDestView *v = (PatrolDestView *)t;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++; /* on to the next piece */
    /* the same wall check as Zombie_GoSlopePlusStart */
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    if (t->unkC37 != 0) { /* it was walking: its downhill walk 0xE; else 0xD */
        Zombie_SetMotionBlend(t, 0xE, 0);
    } else {
        Zombie_SetMotionBlend(t, 0xD, 0);
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* A File 1 zombie at a door it can open (lock state 1): at the end of each loop of its motion it may grab or attack
   its target instead. Otherwise it looks 150 units ahead, 110 up: once the door is no longer there (it opened), its
   contact goes off and it starts motion 0x59 and goes on to the next piece; while it is, it steps 5 units a frame
   toward its goal (the spot by the door), stopping within 40 units. You see it push at the door until it gives.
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

    /* at the end of each loop of its motion (2) it may grab or attack its target instead; otherwise: */
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) != 2 ||
        Zombie_CanChaseTarget(t) == 0 ||
        Zombie_ChooseActionByTargetHeight(t) == 0) {
        /* look 150 units ahead, 110 up, for the door in lock state 1 */
        off[0] = 0.0f;
        off[1] = 110.0f;
        off[2] = 150.0f;
        if (Coll_DoorLockAhead(t, off, t->rot[1], hit, normal) != 1) { /* gone (it opened): on, contact off */
            t->act[2]++; /* on to the next piece */
            t->parts[33] |= 1; /* contact off */
            Zombie_SetMotionBlend(t, 0x59, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        } else { /* still there: step 5 units a frame toward its goal, stopping within 40 */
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

/* The end of a File 1 zombie's walk up to a door: when its motion ends it ends the action (Enemy_EndAction picks the
   next). You see it go on through.
   Runs every frame it is in action 1 (Zombie_Move), step 18 (Zombie_ApproachObstacle), piece 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ApproachObstacleFinish(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
        Enemy_EndAction(t);
    }
}

/* A File 1 zombie walks back to its home spot (the place kept at 0xD6C, where it started), turning toward it; on the
   way it may grab or attack its target instead. Within 50 units of home it ends the move. You see it wander back.
   Runs every frame it is in action 1, step 20 (gZombieReturnHomePieces, in File 1's main program), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ReturnHomeLoop(Thing *t) {
    PatrolHomeView *v = (PatrolHomeView *)t;
    f32 dx;
    f32 dz;

    v->goal = v->home; /* its goal is its home spot (kept at 0xD6C) */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    Enemy_TurnTowardPoint(t, &v->goal.x, t->turnSpeed);
    /* unless it grabs or attacks its target now: home when within 50 units */
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        dx = v->goal.x - t->pos[0];
        dz = v->goal.z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            Enemy_SaveOldActionAndEnd(t);
        }
    }
}

/* The end of a scripted File 1 zombie's stop at its mark: when its last motion ends it ends the action, and its kind
   picks the next move (its script goes on).
   Runs every frame it is in action 1 (Zombie_Move), step 22 (Zombie_ActAtMark), piece 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ActAtMarkDone(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
        Enemy_EndAction(t);
    }
}

/* A File 1 zombie lies still on the floor (its lying motion 0x33, held on its frame at speed 0) until a target comes
   within 100 x params[5] units (at least 100); then it waits params[6] seconds more, still lying, tells the other
   players, and gets up (action 4, step 3, Zombie_GetUpNoBlend). Nothing can hit it while it lies. You see a body on
   the floor rise as you come near.
   Runs every frame it is in action 1 (Zombie_Move), step 34.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieUntilTargetNear(Thing *t) {
    f32 reach;

    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    case 0: /* piece 0: its lying motion */
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x33, 0);
        break;
    case 1: /* piece 1: lie still until a target comes within 100 x params[5] units (at least 100) */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (t->enemyFlags & 0x800) {
            reach = 100.0f * (f32)(u32)t->params[5];
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (t->targetDist <= reach) {
                t->act[2]++; /* on to the next piece */
                t->timer1 = (t->params[6] * 0x3C) / gFrameStep; /* params[6] seconds */
                Enemy_ClearAndSendEvent(t, 0); /* tell the others */
            }
        }
        break;
    case 2: /* piece 2: still lying for that wait, then get up */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 3); /* to Zombie_GetUpNoBlend */
        }
        break;
    }
}

/* The same as Zombie_LieUntilTargetNear in its other lying motion (0x32, held still): it lies until a target comes
   within 100 x params[5] units, waits params[6] seconds, then gets up by the get-up for that pose (action 4, step 1,
   Zombie_GetUpPoseA).
   Runs every frame it is in action 1 (Zombie_Move), step 35.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieUntilTargetNearOtherPose(Thing *t) {
    f32 reach;

    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    case 0: /* piece 0: its other lying motion */
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x32, 0);
        break;
    case 1: /* piece 1: lie still until a target comes within 100 x params[5] units (at least 100) */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (t->enemyFlags & 0x800) {
            reach = 100.0f * (f32)(u32)t->params[5];
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (t->targetDist <= reach) {
                t->act[2]++; /* on to the next piece */
                t->timer1 = (t->params[6] * 0x3C) / gFrameStep; /* params[6] seconds */
                Enemy_ClearAndSendEvent(t, 0); /* tell the others */
            }
        }
        break;
    case 2: /* piece 2: still lying for that wait, then get up */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 1); /* to Zombie_GetUpPoseA */
        }
        break;
    }
}

/* Starts a File 1 zombie's first kind of grab: a one-second timer (timer2) for its reach; then the next piece. You
   see it reach for you.
   Runs once, as piece 0 of action 2 (Zombie_RunGrab), step 0 (Zombie_GrabA).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabAStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer2 = 60 / gFrameStep;
}

/* In a File 1 zombie's half-turn grab, after it swings round: when the one it touches is caught (grabAnswer 1) and
   can be its target, it grabs with its grab sound: its first kind of hold (action 2, step 0) or its second (step 1),
   by its byte at 0xB1F. Otherwise it turns toward the heading kept in timer2 (1/32 of a turn a frame), going on to
   the next piece when it faces it. When its motion ends first it pauses (action 1, step 6). You see it grab you.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 6 (Zombie_HalfTurnGrab), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HalfTurnGrabFace(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        Enemy_EnterAction(t, 1, 6); /* to Zombie_Pause */
        return;
    }
    if (t->grabAnswer == 1) { /* grabAnswer 1: the one it touched is caught */
        if (Enemy_TakeTouchedAsTarget(t) != 0) {
            request_spatial_actor_sound_bank12(t, 0xE, 0); /* its grab sound */
            if (FIELD(t, u8, 0xB1F) == 0) { /* its byte at 0xB1F (the side, 0 or 1) picks the first or second hold */
                Enemy_EnterAction(t, 2, 0); /* to Zombie_GrabA */
                return;
            }
            Enemy_EnterAction(t, 2, 1); /* to Zombie_GrabB */
        }
    } else if (Enemy_TurnYawLimited(&t->actor, t->timer2 - t->rot[1], 0x800) != 0) { /* 1/32 of a turn a frame */
        t->act[2]++; /* on to the next piece */
    }
}

/* The end of a File 1 zombie's turn-and-attack: when its motion ends its contact goes off and it goes back to moving
   about (Enemy_StartAction1ByOnline, still in assembly, picks the step). You see the blow finish.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 9 (Zombie_TurnAttack), piece 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnAttackFinish(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->parts[33] |= 1; /* contact off */
        Enemy_StartAction1ByOnline(t);
    }
}

/* The end of a File 1 zombie's swipe: its motion plays at 1.5 times normal speed; when it ends its contact goes off
   and it ends the move (Enemy_SaveOldActionAndEnd picks the next). Despite its name it is not part of the turn-and-
   swipe: the swipe's table (gZombieSwipePieces, in File 1's main program) holds it as piece 1; File 2's copy is
   func_0067C150. You see the swipe finish.
   Runs every frame it is in action 2, step 11 (the swipe), piece 1.
   Name: worked out from what it does (an older reading; the table shows it ends the plain swipe).
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnSwipeEnd(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.5f) > 0) { /* 1.5 times normal speed */
        t->parts[33] |= 1; /* contact off */
        Enemy_SaveOldActionAndEnd(t);
    }
}

/* The end of a File 1 zombie's turn-and-swipe: its motion plays at 1.5 times normal speed; when it ends its contact
   goes off and it goes back to moving about (Enemy_StartAction1ByOnline, still in assembly, picks the step).
   gZombieTurnSwipePieces holds it as piece 4; File 2's copy is Zombie_FinishMotionFast. You see the swipe finish.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 12 (Zombie_TurnSwipe), piece 4.
   Name: worked out from what it does (an older reading; the table shows it ends the turn-and-swipe).
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_SwipeFinish(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.5f) > 0) { /* 1.5 times normal speed */
        t->parts[33] |= 1; /* contact off */
        Enemy_StartAction1ByOnline(t);
    }
}

/* Action 3, step 2: a File 1 zombie hit lightly falls: it plays its fall motion 0x29 from frame 16 (on a slope it
   lies along it from frame 100), then goes down: to come back elsewhere when it is dead and its set brings it back
   (action 4, step 11), else to lie until it gets up (action 4, step 2). Players' aim and partners skip it. You see
   it fall to the floor.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_RecoverFromHit(Thing *t) {

    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gEnemySets[t->set].dead &= 0xF7; /* its set's tint mark (bit 8) off: a later hit tints its model again */
    switch (t->act[2]) {
    case 0: /* piece 0: its fall motion 0x29, from frame 16 */
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionFromFrame(t, 0x29, 0, 16.0f);
        break;
    case 1: /* piece 1: when it ends, down: to come back elsewhere (step 11) or to lie until it gets up (step 2) */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (Zombie_IsDeadToRespawn(t) != 0) {
                Enemy_EnterAction(t, 4, 0xB);
                break;
            }
            Enemy_EnterAction(t, 4, 2); /* to Zombie_LieThenGetUp */
            break;
        }
        if (t->unkD45 != 0 && !(t->layers[0].frame <= 100.0f)) { /* on a slope, from frame 100: lie along it */
            Zombie_AlignPoseToSlope(t, 1);
        }
        break;
    }
}

/* Action 3, step 3: a File 1 zombie hit harder staggers for the side it was hit on (motion 0x21 or 0x22, by its byte
   at 0xB1F), then falls (motion 0x29; on a slope it lies along it from frame 100), then goes down as
   Zombie_RecoverFromHit does (action 4, step 11 to come back elsewhere, else step 2). You see it stagger and fall.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ReactByHitSide(Thing *t) {

    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gEnemySets[t->set].dead &= 0xF7; /* its set's tint mark (bit 8) off: a later hit tints its model again */
    switch (t->act[2]) {
    case 0: /* piece 0: the stagger for the side it was hit on (byte 0xB1F): 0x21 or 0x22 */
        t->act[2]++; /* on to the next piece */
        if (FIELD(t, u8, 0xB1F) == 0) {
            Zombie_SetMotionBlend(t, 0x21, 0);
            break;
        }
        Zombie_SetMotionBlend(t, 0x22, 0);
        break;
    case 1: /* piece 1: then its fall motion 0x29 */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x29, 0);
        }
        break;
    case 2: /* piece 2: when it ends, down: to come back elsewhere (step 11) or to lie until it gets up (step 2) */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (Zombie_IsDeadToRespawn(t) != 0) {
                Enemy_EnterAction(t, 4, 0xB);
                break;
            }
            Enemy_EnterAction(t, 4, 2); /* to Zombie_LieThenGetUp */
            break;
        }
        if (t->unkD45 != 0 && !(t->layers[0].frame <= 100.0f)) { /* on a slope, from frame 100: lie along it */
            Zombie_AlignPoseToSlope(t, 1);
        }
        break;
    }
}

/* For the action 5 steps File 1 leaves empty in its table: ends the action at once (Enemy_EndAction, zombie_state.c),
   so a zombie set up with one of them just starts moving about.
   Runs in action 5 (Zombie_RunSpecialStep), steps 30, 31 and 40 to 54.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_EndActionStep(Thing *t) {
    Enemy_EndAction(t);
}

/* A File 1 zombie shown lying, held still in its lying motion 0x33 (speed 0), until its enemy set is released (a
   room script lets the set in); it waits the set's seconds more, then goes on to action 1, step 34
   (Zombie_LieUntilTargetNear), where it keeps lying until a target comes near. Nothing can hit it meanwhile.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 38.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieThenStart(Thing *t) {
    s16 delay;

    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    case 0: /* piece 0: shown, in its lying motion 0x33 */
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Zombie_SetMotion(t, 0x33, 0);
        break;
    case 1: /* piece 1: held still until its set is released; then the set's seconds */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
        }
        break;
    case 2: /* piece 2: still held, then lie until a target comes near (action 1, step 34) */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x22;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* The same as Zombie_LieThenStart in its other lying motion, 0x32: held still until its set is released, then the
   set's seconds, then action 1, step 35 (Zombie_LieUntilTargetNearOtherPose), still lying until a target comes near.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 39.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieThenStartOtherPose(Thing *t) {
    s16 delay;

    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    case 0: /* piece 0: shown, in its other lying motion 0x32 */
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Zombie_SetMotion(t, 0x32, 0);
        break;
    case 1: /* piece 1: held still until its set is released; then the set's seconds */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
        }
        break;
    case 2: /* piece 2: still held, then lie until a target comes near (action 1, step 35) */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x23;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* A File 1 zombie at a door checks the door each frame: the way open (1 or 6), it leaves by the door (piece 3,
   Zombie_LeaveByDoor), walking (motion 8) for 2 seconds, out of reach; shut (2, 3 or 4), it starts motion 0x57 and
   goes to piece 6 (Zombie_StartSidestepWhenDone, it steps aside); no door or a door it waits at (0, 5), it keeps
   waiting. You see it try the door.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 9.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitAtDoorByStatus(Thing *t) {
    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    switch (Switch_GetStatus((u8)t->doorId)) {
    case 0: /* no such door, or a door it waits at: keep waiting */
    case 5:
        break;
    case 1: /* the way is open: leave by it (piece 3, Zombie_LeaveByDoor), walking for 2 seconds */
    case 6:
        t->act[2] = 3;
        FIELD(t, s8, 0xD7A) = 1; /* the byte at 0xD7A (not known yet) */
        t->timer1 = 0x78 / gFrameStep;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 2: /* shut by the room's flags, or an ordinary shut door: piece 6 (Zombie_StartSidestepWhenDone) */
    case 3:
    case 4:
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x57, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* A File 1 zombie about to come in by its set's door checks the door: open (1 or 6), it walks in (piece 1, motion 8,
   with a shadow, for one of eight walk-in times) as the door's switch moves; an ordinary door (4), the door opens
   while it waits a second (piece 3); a door it waits at (5), it keeps waiting. You see it come through the door.
   Runs every frame it is in action 7, step 4 (Zombie_ComeInDoor) or 6 (Zombie_ComeInLinkedDoor), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_EnterDoorStepByStatus(Thing *t) {

    switch (Switch_GetStatus(D_0071A054[t->set * 0x60])) { /* its set's door (byte 0x24) */
    case 1: /* open: walk in (piece 1), with a shadow, for one of eight walk-in times (D_006E56E0, by its set's
               halfword at 0x3E), while the door's switch moves */
    case 6:
        t->act[2] = 1;
        t->shadow = 1;
        FIELD(t, s8, 0xD7A) = 1; /* the byte at 0xD7A (not known yet) */
        t->timer1 = D_006E56E0[*(s16 *)(D_0071A06E + t->set * 0x60)];
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Switch_SetUpFromZone(t, D_0071A054[t->set * 0x60]);
        break;
    case 4: /* an ordinary door: it opens (the door model moves) while the zombie waits a second (piece 3) */
        t->act[2] = 3;
        FIELD(t, s8, 0xD7A) = 1;
        t->timer1 = 0x1E;
        Actor_StartDoorModelProgram(t, (u8)t->doorModel);
        break;
    case 5: /* a door it waits at: try again next frame */
        break;
    }
}

/* A File 1 zombie coming in waits while its door opens (timer1, one second), then walks in (piece 1, motion 8, with a
   shadow, for one of eight walk-in times: D_006E56E0, by its set's halfword at 0x3E) as the door's switch moves
   (Switch_SetUpFromZone).
   Runs every frame it is in action 7, step 4 (Zombie_ComeInDoor) or 6 (Zombie_ComeInLinkedDoor), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitThenWalkOn(Thing *t) {

    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) { /* the second is up: walk in (piece 1), with a shadow, for its walk-in time */
        t->act[2] = 1;
        t->shadow = 1;
        t->timer1 = D_006E56E0[*(s16 *)(D_0071A06E + t->set * 0x60)];
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Switch_SetUpFromZone(t, D_0071A054[t->set * 0x60]);
    }
}

/* A File 1 zombie coming in by a door plays its motion out, then goes on to the next piece (Zombie_WaitForDoorSwitch)
   standing (motion 0).
   Runs every frame it is in action 7, step 4 (Zombie_ComeInDoor) or 6 (Zombie_ComeInLinkedDoor), piece 6.
   Name: worked out from what it does (the "phase" is its next piece).
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_NextPhaseWhenDone(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0, 0);
    }
}

/* A File 1 zombie comes back into the room walking: it is shown in its walk (motion 0xA), back in play (the other
   players are told, event 0x1E), its colour reset, and a scripted zombie (kind 1) starts its script from the top.
   After four plays of the walk it goes to action 4, step 12 (Zombie_GetUpBlend), which ends by idling. Nothing can
   hit it as it comes in. You see it walk back in.
   Runs every frame it is in action 10 (Zombie_ReenterRoom), step 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ComeInFourCycles(Thing *t) {

    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8; /* flag 8 (not known yet) */
    switch (t->act[2]) {
    case 0: /* piece 0: shown, back in play (event 0x1E to the others), walking (motion 0xA) four times */
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Enemy_ClearAndSendEvent(t, 1);
        t->timer1 = 4;
        Zombie_SetMotion(t, 0xA, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->unk4 == 1) { /* a scripted zombie starts its script again from the top */
            t->unkD58 = 0;
            gEnemySets[t->set].scriptStep = 0;
        }
        Enemy_ResetColour(t);
        break;
    case 1: /* piece 1: count the walks; after the fourth, action 4, step 12 (Zombie_GetUpBlend, then idling) */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (--t->timer1 <= 0) {
                Enemy_EnterAction(t, 4, 0xC);
            }
        }
        break;
    }
}

/* What a File 1 kind 0 zombie does next when a move ends: a door in lock state 1 within 120 units ahead (looked for
   110 up) sends it to walk up to it (action 1, step 18); otherwise, at random, it idles (step 0) or walks: the slope
   walk on a slope (step 2 uphill, 3 downhill), else its route walk (step 1). It sets the step's wait and tells the
   other players (Enemy_SetEventCode, code 0).
   Row 0 of gZombieChoosersAfterMove, which Enemy_SaveOldActionAndEnd runs.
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

/* What a File 1 kind 3 zombie does next: it follows its route without stopping (action 1, step 23,
   Zombie_FollowRoute).
   Row 3 of gZombieChoosersAfterAction, gZombieChoosersAfterMove and gZombieChoosersOnWander, which Enemy_EndAction,
   Enemy_SaveOldActionAndEnd and Zombie_StartWander run.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_EnterFollowRoute(Thing *t) {
    t->act[0] = ZOMBIE_ACT_MOVE;
    t->act[1] = 0x17;
}

/* What a File 1 kind 4 zombie does next when a move ends: at random it idles (action 1, step 0) or walks (the slope
   walk on a slope, else its route walk); it sets the step's wait and tells the other players (Enemy_SetEventCode,
   code 0: the message for a new move).
   Row 4 of gZombieChoosersAfterMove, which Enemy_SaveOldActionAndEnd runs.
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

/* What a File 1 kind 8 zombie does next when a move ends: as Zombie_ChooseWalkStepBySlope (a door it can open ahead,
   step 18; else idle or walk at random), but on flat floor it patrols (step 10) instead of walking its route. It
   sets the step's wait and tells the other players (Enemy_SetEventCode, code 0).
   Row 8 of gZombieChoosersAfterMove, which Enemy_SaveOldActionAndEnd runs.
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

/* What a File 1 kind 4 zombie does when it starts wandering: it chases its target (action 1, step 4, Zombie_Chase).
   Row 4 of gZombieChoosersOnWander, which Zombie_StartWander runs.
   Name: worked out from what it does (the step it starts is the chase).
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_EnterGoToTarget(Thing *t) {
    Enemy_EnterAction(t, 1, 4); /* to Zombie_Chase */
}

/* 1 when the character `t` stands inside the floor rectangle the zombie keeps to (one of the room's lists of
   rectangles, D_006E5040, by its rectList and rectIndex); a zombie with none (rectList below 0) answers 1 for
   anyone; else 0. Zombie_ChooseNextAction uses it so the zombie only goes for targets inside its area.
   Called by Zombie_ChooseNextAction.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Zombie_IsTargetInZone(ActorRectRef *a, Thing *t) {
    XzRect *r;
    f32 x0, z0, x1, z1;
    s32 list = a->rectList;

    if (list >= 0) { /* rectList (0xD79): which of the room's rectangle lists (D_006E5040); below 0, none */
        r = D_006E5040[(s8)list];
        /* rectIndex (0xBA7): which rectangle in that list (8 bytes each). Code note: the sum is written with the
           offset first, as the original adds it, so the original rebuilds exactly. */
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

/* Sends a File 1 zombie through a door into another room: a scripted zombie (kind 1) sets its set's scenario event
   flag; its set moves on along its route list; the other players are told (message 0x23) where it comes out, with
   one of eight offsets at random; and it waits by the door (action 7, step 2, Zombie_DoorDelay). It also reads the
   first point of route node `node` into pt, which nothing uses afterwards.
   Called by Zombie_LeaveByDoor and Zombie_WaitSlopeAndCrossDoor.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_FinishRouteToDoor(Thing *t, s8 node, void *desc) {
    PatrolRouteView *v = (PatrolRouteView *)t;
    Vec3 pt;
    void *seq;

    if (FIELD(t, u8, 4) == 1) { /* a scripted zombie (kind 1): set its set's scenario event flag */
        Enemy_SetScenarioEventFlag(v->route, 1);
    }
    seq = EnemySet_FindRouteList(&gEnemySets[v->route]); /* its set moves on along its route list */
    if (seq != 0) {
        EnemySet_AdvanceRouteCursor(&gEnemySets[v->route], seq);
    }
    Enemy_PickRoutePoint(&pt, node, FIELD(t, s8, 0x1E2)); /* read into pt, which nothing uses afterwards */
    EnemySet_MoveThroughLinkAndTell(t, desc, 0x23, random_number(1) & 7); /* 0x23: the message for a door move */
    Enemy_EnterAction(t, 7, 2); /* to Zombie_DoorDelay */
}
