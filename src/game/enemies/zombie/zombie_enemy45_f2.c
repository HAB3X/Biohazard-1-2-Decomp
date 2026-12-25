/* FILE 2 ONLY | game > enemies > zombie > zombie_enemy45_f2.c */
/* Zombie (type 1).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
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
#include "actor_f2.h"
#include "actord.h"
#include "actorm.h"
#include "enemy.h"
#include "ver.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_zombie_decls.h"
#include "game_enemies_types.h"
#include "game_enemies_zombie_types.h"
#include "src/engine/memory_cards/save_work.h"
#include "regis_licker.h"
#include "thanatos.h"
#include "enums/act_zombie.h"
#include "zombie_enemy45_f2_decls.h"

void Enemy45_SetStep(Thing *t, s32 act, s32 step);
void Enemy45_GoOnWithMotion();
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Enemy_EndAction(Thing *t);
void Nav_GetNodePos(u8 *route, u8 node);
void Enemy_SendChangedMessage(Thing *t, s32 a);
s8 flGetHierarchySI(const f32 *pos, s8 group);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Enemy45_GoIdle();
void Enemy45_ChooseNextStep();
void Enemy_SetFullColour();
void Enemy_EnterAction(Thing *t, s32 act,
    s32 step);
u8 Enemy_TurnYawLimited(Actor *t, s16 turn, s16 step);
void move_actor_by_rotated_offset(Actor *t, f32 x, f32 *pos, void *table);

extern u8 D_0071CD50[];
extern u8 D_007267C8[];
extern u8 D_0071A054[];
s32 Enemy_IsRunByThisMachine(Thing *t);
void Enemy45_SetStepTimers();

/* File 2's Thing, as far as the pushes go (File 1 has them 0x20 bytes earlier; thing.h's File 2 layout puts them 8
   bytes too low). */
typedef struct {
    u8 unk0[0xD18];
    ThingPush pushA; /* 0xD18 */
    ThingPush pushB; /* 0xD2A */
    u8 unkD3C;
    s8 unkD3D;
} EnemyPushes;

void Model_SetPartRotation(EnemyPushes *t, u8 arg, ThingPush *k);
s32 pick_random_available_motion(Thing *t, void *list);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);

typedef struct {
    u8 pad0[0xC60];
    Vec3 nav;
} NavView;
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
s32 Geom_HeadingTo(const f32 *a, const f32 *b);

/* The members of a File 2 thing that thing.h places elsewhere. */
typedef struct {
    u8 pad0[0xC48];
    u8 owner; /* 0xC48 */
    u8 padC49[0xC5C - 0xC49];
    f32 speed; /* 0xC5C */
    u8 route[12]; /* 0xC60: the route point, three floats */
    u8 padC6C[0xDB0 - 0xC6C];
} ZombieEnemyF2Route;
void Enemy_SaveOldActionAndEnd(Thing *t);

/* One byte of a table of 0x60-byte rows. */

void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);


/* File 2 only. */
/* Plays motion 3, turns the actor half a turn and plays motion 4, then moves it to action 1, substate 2.
   Where it sits: row 2 of D_0071CC50, step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PlayHalfTurn(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        Enemy45_GoOnWithMotion(t, 3, 0);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->rot[1] += -0x8000;
            Enemy45_GoOnWithMotion(t, 4, 0);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            Enemy45_SetStep(t, 1, 2);
        }
        break;
    }
}

/* Plays motion 7 with bit 0 of the byte at 0x115 cleared, then sets it again and moves the actor to action 1,
   substate 2.
   Where it sits: row 2 of D_0071CC50, step 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PlayShortMotion7(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        Enemy45_GoOnWithMotion(t, 7, 0);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            Enemy45_SetStep(t, 1, 2);
        }
        break;
    }
}

/* Shows the actor and binds its cached target, plays one of two motions, then routes the actor by its health when
   the animation ends.
   Where it sits: row 3 of D_0071CC50, step 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_Hurt(Thing *t) {
    t->visible = 1; /* drawn */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
        if (t->hitWhere == 0) {
            Enemy45_GoOnWithMotion(t, 0xB, 0);
        } else {
            Enemy45_GoOnWithMotion(t, 0xC, 0);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                Enemy45_SetStep(t, 4, 0);
            } else if (Enemy_TakeNoticedTarget(t, 0x1B)) {
                Enemy45_ChooseNextStep(t);
            } else {
                Enemy45_GoIdle(t);
            }
        }
        break;
    }
}

/* Runs the handler for the actor's current phase, then sets its flags (unk54A to 0xF, 0x200 in
   unkC94) and its byte 0x32 to 0xFF.
   Where it sits: row 4 of D_0071CC50, step 1.
   Pieces: the 13 in D_0071CDE0 (type_45_steps_f2.c, numbered there).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_RunUnhittablePhase(Thing *t) {
    D_0071CDE0[t->act[2]](t);
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x200;
    t->noFloor = 0;
}

/* Turns the actor to its door heading (next phase when done) and moves it toward the door's standing place.
   Where it sits: row 4 of D_0071CC50, step 1 (Zombie_RunUnhittablePhase), piece 1; row 7 of D_0071CC50, step 0
   (dispatch_step_5E77B0), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_TurnToDoor(Thing *t) {
    t->moveFlags = 4;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    if (Enemy_TurnYawLimited(&t->actor, t->standHeading - t->rot[1], 0x800)) {
        t->act[2]++; /* on to the next piece */
    }
    move_actor_by_rotated_offset(&t->actor, 5.0f, t->standPos, D_0071CD50);
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, moves to the next phase and
   starts motion 0.
   Where it sits: row 4 of D_0071CC50, step 1 (Zombie_RunUnhittablePhase), piece 5; row 7 of D_0071CC50, step 0
   (dispatch_step_5E77B0), piece 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_DoorWaitStart(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->act[2]++; /* on to the next piece */
    Enemy45_GoOnWithMotion(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Sets the actor's flags, ticks its animation and moves it to its next piece by the state of its door (0xAD0).
   Where it sits: row 4 of D_0071CC50, step 1 (Zombie_RunUnhittablePhase), piece 6; row 7 of D_0071CC50, step 0
   (dispatch_step_5E77B0), piece 6.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitForDoor(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    switch (Switch_GetStatus((u8)t->doorId)) {
    case 1:
    case 6:
        t->act[2] = 3;
        break;
    case 4:
        t->act[2]++; /* on to the next piece */
        break;
    case 5:
        break;
    }
}

/* Sets the actor's flags, steps the animation and, when a countdown ends, jumps to phase 3.
   Where it sits: row 4 of D_0071CC50, step 1 (Zombie_RunUnhittablePhase), piece 8; row 7 of D_0071CC50, step 0
   (dispatch_step_5E77B0), piece 8.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_CountdownToPhase3(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        t->act[2] = 3;
    }
}

/* Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, moves to the next phase and
   starts motion 0.
   Where it sits: row 4 of D_0071CC50, step 1 (Zombie_RunUnhittablePhase), piece 9; row 7 of D_0071CC50, step 0
   (dispatch_step_5E77B0), piece 9.
   Games: File 2 only.
   Versions: Japanese. */
void func_005E7E20(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->act[2]++; /* on to the next piece */
    Enemy45_GoOnWithMotion(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Sets the actor's flags, ticks its animation and moves it to its next step by the state of its door (0xAD0).
   Where it sits: row 4 of D_0071CC50, step 1 (Zombie_RunUnhittablePhase), piece 10; row 7 of D_0071CC50, step 0
   (dispatch_step_5E77B0), piece 10.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_DoorRecheck(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    switch (Switch_GetStatus((u8)t->doorId)) {
    case 1:
    case 6:
        t->act[2] = 3;
        break;
    case 5:
        break;
    case 4:
    default:
        t->act[2] = 0xB;
        break;
    }
}

/* Shows the actor, starts motion 1 and a 40-frame wait and sends its route from the nearest node, then moves it on when
   the wait ends.
   Where it sits: row 10 of D_0071CC50, step 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_ReturnWalking(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->timer1 = 0x28;
        Enemy45_GoOnWithMotion(t, 1, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        FIELD(t, u8, 0xC48) = 0;
        Nav_GetNodePos((u8 *)t + 0xC60, (u8)flGetHierarchySI(t->pos, -1));
        Enemy_SendChangedMessage(t, 0x1E);
        Enemy_SetFullColour(t);
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy45_GoIdle(t);
        }
        break;
    }
}

/* Shows the actor, plays motion 0xD and sends its route from the nearest node, then moves it on when the motion
   ends.
   Where it sits: row 10 of D_0071CC50, step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_AppearAndRoute(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Enemy45_GoOnWithMotion(t, 0xD, 0);
        FIELD(t, u8, 0xC48) = 0;
        Nav_GetNodePos((u8 *)t + 0xC60, (u8)flGetHierarchySI(t->pos, -1));
        Enemy_SendChangedMessage(t, 0x1E);
        Enemy_SetFullColour(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy45_GoIdle(t);
        }
        break;
    }
}

/* Saves the actor's action and moves it to action 1, substate 0 or 3, by whether its room owner is this player.
   Called by Enemy45_Idle and Enemy45_WalkRoute.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_GoWatchTarget(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!Enemy_IsRunByThisMachine(t)) {
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 0;
        Enemy45_SetStepTimers(t);
    } else {
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 3;
        Enemy45_SetStepTimers(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Saves the actor's action and substate, enters a new action and substate and sets its control value (0x20 in
   action 10, 1 otherwise).
   Called by Enemy45_AttackFirst, Enemy45_AttackSecond, Enemy45_ComeOutOfDoor and 12 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_SetStep(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy45_SetStepTimers(t);
    if ((u8)act == 10) {
        t->tellOthers = 0x20;
    } else {
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Applies t's two pushes; they last only one frame unless 0xD3D is set.
   Called only from code still in assembly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_ApplyPushes(EnemyPushes *t) {
    if (t->pushA.v != 0) {
        Model_SetPartRotation(t, t->pushA.arg, &t->pushA);
    }
    if (t->pushB.v != 0) {
        Model_SetPartRotation(t, t->pushB.arg, &t->pushB);
    }
    if (t->unkD3D == 0) {
        t->pushA.v = 0;
        t->pushB.v = 0;
    }
}

/* Starts the actor's approach: heads for the target, or for a route point when something blocks the line to it, and
   plays motion 2 for a turn of a quarter or more, motion 3 otherwise.
   Runs every frame it is in action 1 (Zombie_Move), step 13 (Zombie_ChaseAround), piece 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChaseAroundStart(Thing *t) {
    Vec3 from;
    Vec3 to;
    s32 hit;
    Thing *p;
    s32 d;
    s16 diff;
    s32 col;
    s32 row;

    p = t->target;
    t->act[2]++; /* on to the next piece */
    ((ZombieEnemyF2Route *)t)->speed = 1.5f;
    from = *(Vec3 *)t->pos;
    to = *(Vec3 *)p->pos;
    from.y += 20.0f;
    to.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
        t->hasGoal = 1;
        t->nextNode = Nav_NextPoint(&((NavView *)t)->nav, (Vec3 *)p->pos, (Vec3 *)t->pos);
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the route point
           again, by address: through the view the compiler keeps one copy and the bytes differ. */
        d = Geom_HeadingTo(t->pos, (f32 *)((u8 *)t + 0xC60));
    } else {
        t->hasGoal = 0;
        d = t->targetAngle + t->rot[1] + D_006E5330[t->timer0];
    }
    t->timer2 = d;
    diff = t->timer2 - t->rot[1];
    if (diff >= 0x4000 || diff < -0x3FFF) {
        Zombie_SetMotionBlend(t, 2, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->unkC37 = 0;
    } else {
        Zombie_SetMotionBlend(t, 3, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->unkC37 = 1;
    }
    col = (t->timer1 >> 8) & 7;
    row = t->unkBA7;
    t->timer0 = gZombieChaseMotions[col + row * 8];
    t->timer1 = (u8)t->timer1;
}

/* When the actor's animation reaches its end, hands the actor on to its next action.
   Runs every frame it is in action 1 (Zombie_Move), step 18 (Zombie_ApproachObstacle), piece 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_EndWhenMotionDone(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        Enemy_EndAction(t);
    }
}

/* Moves the actor to its next piece and sets its timer at 0x10 to a second.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_SecondGrab), piece 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SecondGrabStart(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->timer2 = 60 / gFrameStep;
    a->unkC9E = 1;
}

/* When the animation reaches its end, moves to the next phase and starts motion 0x29 with a count of 4.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_SecondGrab), piece 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_NextPhaseMotion29(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 4;
        Zombie_SetMotionBlend(t, 0x29, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Moves the actor to its next piece and sets its timer at 0x10 to a second.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 2 (Zombie_ThirdGrab), piece 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ThirdGrabStart(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->timer2 = 60 / gFrameStep;
}

/* When the animation reaches its end, moves to the next phase and starts motion 0x25 with a count of 4.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 2 (Zombie_ThirdGrab), piece 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_NextPhaseMotion25(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 4;
        Zombie_SetMotionBlend(t, 0x25, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 6 (Zombie_HalfTurnGrab), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnGrabHalfTurn(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->rot[1] += -0x8000;
        Zombie_SetMotion(t, 0x41, 0);
    }
}

/* Moves the actor to its next piece and sets its timer at 0x10 to a second.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 8 (Zombie_PlacedGrab), piece 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PlacedGrabStart(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->timer2 = 60 / gFrameStep;
}

/* Starts one of two turning motions by whether the target lies behind the actor.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 9 (Zombie_TurnAttack), piece 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAttackStart(Thing *t) {
    s16 yaw;

    t->timer2 = t->targetAngle + t->rot[1];
    yaw = t->targetAngle;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x40, 0);
    } else {
        t->act[2] += 3;
        Zombie_SetMotionBlend(t, 0x1A, 0);
    }
    t->parts[33] &= 0xFE;
    t->enemyFlags &= ~0x20;
}

/* When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 9 (Zombie_TurnAttack), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAttackHalfTurn(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->rot[1] += -0x8000;
        Zombie_SetMotion(t, 0x41, 0);
    }
}

/* When the animation (run at 1.5 speed) reaches its end, sets the actor's stop bit and restores its start state.
   Held in row 1 of D_00249DD0.
   Games: File 2 only.
   Versions: Japanese. */
void func_0067C150(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        Enemy_SaveOldActionAndEnd(t);
    }
}

/* Runs the step from jtbl_00726BE0: func_0067C1C0, func_0067C260, f2_func_0067C2D0, Zombie_TurnToSavedFacingFast and
   Zombie_FinishMotionFast.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 12.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void f2_func_0067C1A0(Thing *t) {
    jtbl_00726BE0[t->act[2]](t);
}

/* Zombie_TurnAttackStart with motion 0x1B for the near turn: saves the heading to turn to, then starts motion 0x40
   (far turn, next step) or 27 (three steps on).
   Games: File 2 only.
   Versions: Japanese. */
void func_0067C1C0(Thing *t) {
    s16 yaw;

    t->timer2 = t->targetAngle + t->rot[1];
    yaw = t->targetAngle;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x40, 0);
    } else {
        t->act[2] += 3;
        Zombie_SetMotionBlend(t, 0x1B, 0);
    }
    t->parts[33] &= 0xFE;
    t->enemyFlags &= ~0x20;
}

/* When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41.
   Games: File 2 only.
   Versions: Japanese. */
void func_0067C260(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->rot[1] += -0x8000;
        Zombie_SetMotion(t, 0x41, 0);
    }
}

/* Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1B.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void f2_func_0067C2D0(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (t->layers[0].frame >= 12.0f) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x1B, 0);
    }
}

/* Starts motion 0x3F, then routes the actor to its authority handler when the animation ends.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 6.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PlayMotion3FThenEnd(Thing *t) {
    t->moveFlags = 0xD;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] |= 1;
        Zombie_SetMotionBlend(t, 0x3F, 0);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EndAction(t);
        }
        break;
    }
}

/* Runs the actor's handler for its current substate and marks it with flag 0x100.
   Runs every frame it is in action 5.
   Steps: the 50 in D_007266B0 (step_tables_f2.c, numbered there).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitToAppear(Thing *t) {
    D_007266B0[t->act[1]](t);
    t->enemyFlags |= 0x100;
}

/* Hides the actor: its flags at 0x546 become 0x1F, its bytes 0x32 and 0xBBD 0xFF and 1, and bits 0, 3 and 9 of 0xCB0
   are set.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 17.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StayHidden(ActorF2 *a) {
    a->visible = 0; /* not drawn */
    a->moveFlags = 0x1F;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->noFloor = 1; /* it is not put on the floor */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->enemyFlags |= 8;
}

/* Hidden wait: after the row's seconds it shows the actor on motion 0x2F at a random frame (0 to 69); when its
   timer ends it enters state 1/0xC.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 26.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitHiddenThenLieStill(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 6;
        t->visible = 0; /* not drawn */
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Zombie_SetMotionFromFrame(t, 0x2F, 0, (f32)(random_number(1) % 70));
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_ClearAndSendEvent(t, 0);
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0xC;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Shows the actor in motion 0x13 until its enemy set is triggered, then counts down the set's wait and moves it to
   action 1, substate 0x22.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 38.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_LieThenStart(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Zombie_SetMotion(t, 0x13, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x22;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Shows the actor in motion 0x12 until its enemy set is triggered, then counts down the set's wait and moves it to
   action 1, substate 0x23.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 39.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_LieThenStartOtherPose(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Zombie_SetMotion(t, 0x12, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x23;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Plays motion 0 and switches Zombie_PickHeadTurn's per-frame work on and off with pad button 0x100; switching it off
   runs func_00688410 and starts motion 2, then 0.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 41.
   Games: File 2 only.
   Versions: Japanese. */
void func_006829C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = 0;
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (gMenuPad.pressed & 0x100) {
            if ((t->timer1 ^= 1) == 0) {
                func_00688410(t);
                Zombie_SetMotion(t, 2, 0);
                Zombie_SetMotion(t, 0, 0);
            }
        }
        if (t->timer1 != 0) {
            Zombie_PickHeadTurn(t, 1);
        }
        break;
    }
}

/* Turns the actor to the heading at 0xAC8 (next phase when done) and moves it toward the point at 0xD60.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 1; action 7
   (Zombie_UseDoor), step 3 (Zombie_GoThroughDoor), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WalkToDoorSpot(Thing *t) {
    t->moveFlags = 4;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    if (Enemy_TurnYawLimited(&t->actor, t->standHeading - t->rot[1], 0x800)) {
        t->act[2]++; /* on to the next piece */
    }
    move_actor_by_rotated_offset(&t->actor, 5.0f, (f32 *)((u8 *)t + 0xD60), D_007267C8);
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* Sets the actor's control value to 14, moves to the next phase and starts motion 0.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 5; action 7
   (Zombie_UseDoor), step 3 (Zombie_GoThroughDoor), piece 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_DoorWaitStart(Thing *t) {
    t->moveFlags = 0xE;
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Ticks the actor's animation and moves it to its next piece by the state of its door (0xAD0).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 6; action 7
   (Zombie_UseDoor), step 3 (Zombie_GoThroughDoor), piece 6.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitForDoorB(Thing *t) {
    t->moveFlags = 0xE;
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    switch (Switch_GetStatus((u8)t->doorId)) {
    case 1:
    case 6:
        t->act[2] = 3;
        break;
    case 4:
        t->act[2]++; /* on to the next piece */
        break;
    case 5:
        break;
    }
}

/* Sets the actor's flags, steps the animation and, when a countdown ends, jumps to phase 3.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 8; action 7
   (Zombie_UseDoor), step 3 (Zombie_GoThroughDoor), piece 8.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_CountdownToPhase3B(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        t->act[2] = 3;
    }
}

/* Moves to the next phase and starts motion 0x32.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 9; action 7
   (Zombie_UseDoor), step 3 (Zombie_GoThroughDoor), piece 9.
   Games: File 2 only.
   Versions: Japanese. */
void func_006830A0(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0x32, 0);
}

/* Moves to the next phase and starts motion 0.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInByDoor), piece 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_DoorStandStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Moves the enemy to its next step by the state of the door its enemy set names (D_0071A054).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInByDoor), piece 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_EntryDoorCheck(Thing *t) {
    switch (Switch_GetStatus(D_0071A054[t->set * 0x60])) {
    case 1:
    case 6:
        t->act[2] = 0xB;
        break;
    case 4:
        t->act[2] = 5;
        break;
    case 5:
        break;
    }
}

/* Moves to the next phase, sets a 30-frame countdown, selects the scene matrix program and starts motion 0.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInByDoor), piece 5.
   Games: File 2 only.
   Versions: Japanese. */
void func_00683DB0(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->f2_unkD92 = 1;
    t->timer1 = 0x1E;
    Actor_StartDoorModelProgram(t, (u8)t->doorModel);
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Steps the animation and, when a countdown runs out, jumps to phase 11.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInByDoor), piece 6.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_CountdownToPhase11(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        t->act[2] = 0xB;
    }
}

/* Moves to the next phase and starts motion 0x32.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInByDoor), piece 7.
   Games: File 2 only.
   Versions: Japanese. */
void func_00683E60(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0x32, 0);
}

/* Steps the animation and, when a countdown ends, enters state 1.
   Held in row 1 of D_00249DE8.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_AppearAtDoorWait(Thing *t) {
    t->moveFlags = 0xC;
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        Enemy_EnterAction(t, 1, 1);
    }
}

/* Puts the actor in action 1, step 23.
   Held in row 3 of gZombieChoosersAfterAction, gZombieChoosersAfterMove and gZombieChoosersOnWander, which
   Enemy_EndAction, Enemy_SaveOldActionAndEnd and Zombie_StartWander runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChooseFollowRoute(ActorF2 *a) {
    a->act[0] = ZOMBIE_ACT_MOVE;
    a->act[1] = 0x17;
}

/* Saves the actor's previous state and enters state 1 with parameter 4.
   Held in row 4 of gZombieChoosersOnWander, which Zombie_StartWander runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChooseChase(Thing *t) {
    Enemy_EnterAction(t, 1, 4);
}

/* Picks the actor's next substate at random from one of two lists and plays a sound.
   Called by Zombie_EnterHitReaction, Zombie_EnterHitReactionByKind and Zombie_StartHurtStep.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PickStagger(Thing *t) {
    List2 a;
    List2 b;
    s32 r;
    s32 d;
    s32 v;

    if (t->hitWhere == 0) {
        a = D_0023AE58;
        r = pick_random_available_motion(t, &a);
    } else {
        b = D_0023AE5C;
        r = pick_random_available_motion(t, &b);
    }
    switch (r) {
    case 0x140:
        d = 4;
        v = 0;
        break;
    case 0x141:
        d = 4;
        v = 1;
        break;
    default:
        t->act[0] = ZOMBIE_ACT_MOVE;
        d = 0;
        v = 0;
        break;
    }
    t->act[1] = d;
    t->act[3] = v;
    if (t->parts[74] == 0) {
        request_spatial_actor_sound_bank12(t, 0xA, 0);
    }
}

/* Starts the hit reaction (action 3) after a hit, at the step that suits its kind and how hard it was hit; returns
   1 for a hit on a kind 2 zombie, which also sets its mode.
   File 2 starts step 6 or 8 for kinds 6 and 9, and its flinch motions are 2 to 5.
   Called by Zombie_ReactToHit.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Zombie_EnterHitReactionByKind(Thing *t) {
    s32 handled = 0;

    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        t->act[1] = 6;
    } else if (t->unk4 == 9) {
        t->act[1] = 8;
    } else {
        switch (t->parts2[0]) {
        case 0:
            Zombie_PickFlinchMotion(t);
            /* File 2 flinch motions are 2 to 5; match: written as a range of three and then 5 */
            if ((u32)(t->motion - 2) <= 2 || t->motion == 5) {
                if (random_number(1) % 100 > 0x14) {
                    t->act[3] |= 0x10;
                }
            }
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            Zombie_PickStagger(t);
            if (t->act[3] != 0) {
                t->posture = 1;
            } else {
                t->posture = 2;
            }
            handled = 1;
            break;
        }
    }
    return handled;
}

/* Whether the actor is in action 3 at step 2, 3, 4, 5, 7 or 9 (File 2 numbers its steps one higher from step 5 on).
   Called by Zombie_IsNotInHitOrDownStep and Zombie_ReactToHit.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static s32 Zombie_IsInHitStep(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 3) {
        return 1;
    }
    if (t->act[1] == 4) {
        return 1;
    }
    if (t->act[1] == 5) {
        return 1;
    }
    if (t->act[1] == 7) {
        return 1;
    }
    return t->act[1] == 9;
}

/* 1 when the zombie has no health left and its enemy set's respawn byte is 1: it will fade out and come back at a
   respawn point instead of lying where it fell. A second copy of Zombie_IsDeadToRespawnF2.
   Called by Enemy_Wither, Zombie_FallAction, Zombie_FallActionFromStart and Zombie_ThrownOff.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Zombie_IsDeadToRespawnB(Thing *t) {
    if (t->hp > 0) {
        return 0;
    }
    return gEnemySets[t->set].respawn == 1;
}

/* Sets the actor's four bytes at 0xCE4 to 0xFF.
   Called by Zombie_EntranceGetUp, Zombie_EntranceWait, Zombie_FadeOutAfterMotions and 4 others.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void reset_four_target_bytes_to_ff(ActorF2 *a) {
    a->unkCE6 = 0xFF;
    a->unkCE5 = 0xFF;
    a->unkCE4 = 0xFF;
    a->unkCE7 = 0xFF;
}

/* Whether the actor is neither in one of those action 3 steps nor in action 4 at step 0, 2 or 7 to 11.
   Called by Zombie_ReactToHit.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Zombie_IsNotInHitOrDownStep(Thing *t) {
    if (Zombie_IsInHitStep(t)) {
        return 0;
    }
    if (t->act[0] == ZOMBIE_ACT_DOWNED) {
        if (t->act[1] == 0) {
            return 0;
        }
        if (t->act[1] == 2) {
            return 0;
        }
        if (t->act[1] == 7) {
            return 0;
        }
        if (t->act[1] == 8) {
            return 0;
        }
        if (t->act[1] == 9) {
            return 0;
        }
        if (t->act[1] == 10) {
            return 0;
        }
        if (t->act[1] == 11) {
            return 0;
        }
    }
    return 1;
}

/* Puts the actor in action 1, step 37.
   Held in row 1 of gEnemySlideStarts, which Enemy_StartSlideToSavedPose runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StartStep25(ActorF2 *a) {
    a->act[0] = ZOMBIE_ACT_MOVE;
    a->act[1] = 0x25;
    a->act[2] = 0;
}
