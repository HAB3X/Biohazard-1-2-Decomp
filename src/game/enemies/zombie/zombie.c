/* BOTH GAMES | game > enemies > zombie > zombie.c */
/* The zombie (enemy type 1): its update for a frame, its set-up, and the steps of its calm, grab, waiting and door
   actions that both games share.

   How to read it: every enemy keeps what it is doing in act[0..3] (docs/GLOSSARY.md, "action"). act[0] is its action,
   act[1] the step of that action, act[2] the piece of that step (where it is inside it). File 1's tables, which the
   comments go by (step_tables_f1.c):
     gZombieActions      0 set-up, 1 moving, 2 grabbing, 3 hurt, 4 down or getting up, 5 waiting for its enemy set,
                         7 at doors, 10 coming back into the room (6, 8, 9 and 11 only play animation 0x64)
     gZombieMoveByKind   action 1, by the kind of zombie (unk4); most kinds then use gZombieMoveSteps
     gZombieGrabSteps, gZombieHurtSteps, gZombieDownSteps, gZombieHiddenSteps, gZombieDoorSteps,
     gZombieReenterSteps the steps of actions 2, 3, 4, 5, 7 and 10
   A step with pieces runs one function per piece from its own two-row table, named gZombie<Step>Pieces.

   When the game runs them: each step and piece function runs every frame the zombie is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

    A zombie's kind is unk4 (the number its room set-up gives it, 0 to 10, which picks its row of the action choosers),
   and enemy mark 0x800 is on while it has a target. Its posture is a body pose: 0 standing; other numbers (1, 2, 6)
   are lying, reaching or waiting poses whose look has not been checked. Its motions here: 5 its walk in File 1 (2 in
   File 2), 8 its fast walk.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "enemy_knock.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "gamedecl.h"
#include "collection_f2.h"
#include "gamma_hunter_f1.h"
#include "zombie_substeps.h"
#include "actor_step.h"
#include "regis_licker.h"
#include "enums/act_zombie.h"
#include "zombie_decls.h"

/* Tells whether an event flag is set (not 0 when it is). Only the low 8 bits of id count.
   Games: Both games.
   Versions: Japanese. */
static inline s32 EvFlag_IsSet(s32 id) {
    u8 flag = id;
    u32 word = gEventFlags[flag >> 5];

    return word & (1 << (flag & 0x1F));
}


typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    s16 v[4];
} Rot4;

typedef struct {
    f32 speed;
    u8 unk4[8];
} ActorSpeed;

extern void (*gZombieActions[])(Thing *t);
extern s8 *D_0023AD30[2];
extern f32 D_00239E7C;          /* -9.8 */
extern void *D_006E0450[6];
extern void *D_006DFD48[3];
extern Vec4f **D_006F4C84[];
extern u8 D_006E4CA0[];
extern u8 D_006E4CC0[];
extern void (*gZombieHiddenSteps[])(Thing *t);
extern Vec3f D_006E5670;        /* a step forward */
extern void (*gZombieMoveSteps[])(Thing *);
extern ActorSpeed gEnemySpeeds[];
extern void (*gZombieWalkRoutePieces[])(Thing *t);
extern void (*gZombieHoldPosePieces[])(Thing *t);
extern void (*gZombieChaseAroundPieces[])(Thing *t);
extern void (*gZombieApproachObstaclePieces[])(Thing *t);
extern void (*gZombieLieWaitPieces[])(Thing *t);
extern void (*gZombieSlowRouteWalkPieces[])(Thing *t);
extern void (*gZombieTurnGrabPieces[])(Thing *t);
extern void (*gZombieHalfTurnGrabPieces[])(Thing *t);
extern void (*gZombieDropPieces[])(Thing *t);
extern void (*gZombieDoorSteps[])(Thing *t);
extern void (*gZombieRushPieces[2])(Thing *t);
extern void (*gZombiePausePieces[2])(Thing *t);
extern void (*gZombieReachForTargetPieces[2])(Thing *t);
extern void (*gZombieLieStillPieces[])(Thing *t);
extern void (*gZombieGoToPointPieces[2])(Thing *t);
extern void (*gZombieGoAroundObstaclePieces[2])(Thing *t);
extern void (*gZombieReturnHomePieces[2])(Thing *t);
extern void (*gZombieFollowRoutePieces[2])(Thing *t);
extern void (*gZombieStandAtPlacementPieces[2])(Thing *t);
extern void (*gZombieReachChasePieces[2])(Thing *t);
extern void (*gZombieGoToTargetNodePieces[])(Thing *t);
extern void (*gZombieLieInWaitPieces[2])(Thing *t);
extern void (*gZombieWalkAfterTargetPieces[2])(Thing *t);
extern void (*gZombieReachGrabPieces[2])(Thing *t);
extern void (*gZombieSwipePieces[2])(Thing *t);
extern void (*gZombieDoorDelayPieces[2])(Thing *t);

void Route_PickPointNearby(void *pos, s32 a, s32 b, s32 c, s32 d);
void Enemy_UpdateTargetRelation(Thing *t, void *target);
s32 Zombie_ReactToHit();
void Zombie_SetWait();
void Enemy_SendChangedMessage(Thing *t, s8 n);
f32 Coll_GetFloorHeight(f32 *p, u8 *kind, s32 want);
void Enemy_Wither(Thing *t);
void Zone_CheckFloorSwitches(Thing *t);
void Char_RotatedDisplacement(Thing *t);
void Enemy_RunKnockbacks();
void Model_SetPartRotation(Thing *t, u8 arg, void *p);
void Enemy_SendScenarioMessageOnce(Thing *t, s32 mode);
void Enemy_SetEventCode(Thing *t, s32 n);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Actor_StartFollowEffect(Thing *t, s8 n);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void create_three_model_works();
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_EnterAction(Thing *t, s32 act,
                                                                                                  s32 step);
void Enemy_AddToHittableList(Thing *t);
void Enemy_DecayKnockDown(Thing *t);
void Zombie_StartWander(Thing *t);
void Enemy_SaveOldActionAndEnd(Thing *t);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
s32 Enemy_TurnYawLimited(Actor *t, s16 turn, s16 step);
s16 Enemy_RollWaitFrames(u8 row);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void Enemy_EndAction(Thing *t);
void Zombie_SendEventOnce(Thing *t);
void Zombie_ApplyPushes(Thing *t);
s32 Zombie_HasAltBody(Thing *t);

/* Picks a point near a zombie's route (a route is a set of points, nodes, joined by paths that enemies walk along).
   It asks Route_PickPointNearby for a point by the room's route point a and the room c, with no second point (-1)
   and the last choice 0; the point goes in pos.
   Called by Thanatos_AdvanceRoute and the enemy set's room moves (EnemySet_MoveThroughLinkAndTell and others) when an
   enemy leaves through a door.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_PickRoutePoint(void *pos, s32 a, s32 c) {
    Route_PickPointNearby(pos, a, -1, c, 0);
}

/* The zombie's frame: it keeps its old position and angles, looks at its target, answers a hit, runs the function
   of its current action, moves, applies pushes and tells the other players what it did; a zombie whose enemy set is
   in another room goes to its out-of-room action.
    File 2 only counts water over floor kind 2, runs Zombie_PickHeadTurn (still in machine code) after the action (with
    1
   while moving) and uses its own tables.
   Runs every frame for each zombie in the room; you see it walk, grab, fall or wait.
   Where it sits: row 2 of D_006D7110 in File 1, and row 2 of D_00719220 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_Update(Thing *t) {
    f32 p[3];
    u8 kind;

    *(Vec3f *)t->prevPos = *(Vec3f *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    /* This frame's marks start afresh: move mark 0x10 only (what it does is not known yet). */
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    Enemy_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    /* A hit that changed what it does: set the new wait and, unless a room script drives it, tell the other players
       (message 0x2D for kind 6, else 0x2A). */
    if (t->hitPending != 0 && Zombie_ReactToHit(t, 0) != 0) {
        Zombie_SetWait(t);
        if (t->scripted == 0) {
            Enemy_SendChangedMessage(t, t->unk4 == 6 ? 0x2D : 0x2A);
        }
    }
    /* Is it standing in water? Look for floor kind 0x81 (water) under a point 200 game units above it. */
    *(Vec3f *)p = *(Vec3f *)t->pos;
    p[1] += 200.0f;
    Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81 && VER(1, t->floorKind == 2)) { /* File 2 also wants floor kind 2 */
        t->standsInWater = 1;
    } else {
        t->standsInWater = 0;
    }
    Enemy_Wither(t);
    t->unkC29 = t->posture; /* keep a copy of its posture (what reads it has not been checked) */
    /* With no health, or with the other body (unkB9B, set by Zombie_Init) and its set-up's params[2] on: the players'
       aim skips it, and partners too once it has no health. Else neither skips it. */
    if (t->hp <= 0 || ((t->unkB9B & 1) && t->params[2] != 0)) {
        t->enemyFlags |= 1;
        if (t->hp > 0) {
            t->enemyFlags &= ~0x200;
        } else {
            t->enemyFlags |= 0x200;
        }
    } else {
        t->enemyFlags &= ~1;
        t->enemyFlags &= ~0x200;
    }
    /* clear the 0x800 (has a target), 0x100 and 8 marks for this frame; kind 6 gets the 0x10 mark (not known yet) */
    t->enemyFlags &= ~0x908;
    if (t->unk4 == 6) {
        t->enemyFlags |= 0x10;
    }
#ifdef VERSION_F2
    gZombieActions[t->act[0]](t);
    if (t->visible == 1) {
        Zone_CheckFloorSwitches(t);
    }
    if (t->act[0] == ZOMBIE_ACT_MOVE) {
        Zombie_PickHeadTurn(t, 1);
    } else {
        Zombie_PickHeadTurn(t, 0);
    }
#else
    gZombieActions[t->act[0]](t);
    if (t->visible == 1) {
        Zone_CheckFloorSwitches(t);
    }
#endif
    /* move by its animation, join the list of things that can be hit, run its knock-backs (its two knock-back bytes,
       unkD1C) and pushes, tell the others what changed, and send its scenario message once */
    if (t->skipRootMotion == 0) {
        Char_RotatedDisplacement(t);
    }
    Enemy_AddToHittableList(t);
    Enemy_RunKnockbacks(t, VER(D_006E4C78, D_007267B8), t->unkD1C);
    Zombie_ApplyPushes(t);
    Enemy_SendChangedMessage(t, t->tellOthers);
    VER(Zombie_SendEventOnce, Zombie_SendEventOnceF2)(t);
    /* Its enemy set has gone to another room: hide it (action 5, step 17, Zombie_HideInPlace). */
    if (t->act[0] != 0 && (t->act[0] != 5 || t->act[1] != 0x11) && gOptions.room != gEnemySets[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 0x11;
        t->act[2] = 0;
        t->act[3] = 0;
    }
}

/* Tells the other players, once, a message about the zombie from the scenario's table (Enemy_SendScenarioMessageOnce
   sends it only the first time). Which message (mode): kinds 0 and 8 with a variant (unkBA7) other than 0 send mode
   2; kind 1 sends mode 1 when the table D_0023AD30 has an entry (0 or more) for its set-up's params[3] in this room,
   and nothing otherwise; every other kind sends mode 0.
   Called every frame by Zombie_Update (File 1).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_SendEventOnce(Thing *t) {
    if ((t->unk4 == 0 || t->unk4 == 8) && t->unkBA7 != 0) {
        Enemy_SendScenarioMessageOnce(t, 2);
        return;
    }
    if (t->unk4 == 1) {
        if (D_0023AD30[t->params[3]][t->room] >= 0) {
            Enemy_SendScenarioMessageOnce(t, 1);
        }
    } else {
        Enemy_SendScenarioMessageOnce(t, 0);
    }
}

/* Sets the zombie up when it appears: its gravity, shadow and collision sphere by its variant, then its first action:
     its enemy set is in another room: hidden (action 5, step 17);
     its enemy set is marked down or dead (marks 1 or 2 of `dead`): down (action 4) at its old step;
     kind 0x63 (99): it becomes kind 0 and starts down, getting up (action 4, step 1);
     a hidden step remembered in unkC2B: action 5 at that step (hidden in steps 15 to 17);
     kind 6: Zombie_ChooseActionKind6 picks;
     kind 9: motion 0x33 and step 0x19 (25, Zombie_LieWait), lying;
     else idling (action 1, step 0).
   match: a goto here, as the original jumps the same way.
   Runs once, on the zombie's first frame.
   Where it sits: action 0 in File 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_Init(Thing *t) {
    u8 k;

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->unkC37 = 0;
    t->knockDown = 0;
    t->noFloor = 1; /* it is not put on the floor */
    /* gravity by its variant of the type (def): 0x50 D_00239E7C, 0x51 -7.5, 0x55 -2.25 game units a frame */
    switch (t->def) {
    case 0x50:
        t->gravity = D_00239E7C;
        break;
    case 0x51:
        t->gravity = -7.5f;
        break;
    case 0x55:
        t->gravity = -2.25f;
        break;
    }
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->unkD45 = 0;
    t->node = 0xFF;
    t->nextNode = 0xFF;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    /* Its shadow (from D_006E0450), hit shape (D_006DFD48) and collision sphere (D_006F4C84, kept in postureQuat and
       copied to this and last frame's sphere, quat and prevQuat). The other body gets bone 14 (0xE) to look at;
       the usual one bone 21 (0x15). unkD55, unk551 and unkBA8 are set too (what they are for is not known yet), and
       the two knock-back pushes' numbers (pushA.arg, pushB.arg). Kind 9 offline and online use other shadows. */
    if (Zombie_HasAltBody(t)) {
        if (t->unk4 == 9) {
            if (is_session_offline() == 1) {
                t->shadowDef = D_006E0450[5];
            } else {
                t->shadowDef = D_006E0450[3];
            }
            t->hitShape = D_006DFD48[1];
            t->prevQuat = t->quat = t->postureQuat = *D_006F4C84[0][0];
        } else {
            t->shadowDef = D_006E0450[1];
            t->hitShape = D_006DFD48[1];
            t->prevQuat = t->quat = t->postureQuat = *D_006F4C84[0][0];
        }
        t->unkB9B = 1;
        t->unkD55 = 0xE;
        t->lookBone = 0xE;
        t->unk551 = 8;
        t->pushA.arg = 3;
        t->pushB.arg = 8;
    } else {
        if (t->unk4 == 6) {
            t->shadowDef = D_006E0450[0];
            t->hitShape = D_006DFD48[2];
            t->prevQuat = t->quat = t->postureQuat = *D_006F4C84[0][0];
        } else if (t->unk4 == 9) {
            if (is_session_offline() == 1) {
                t->shadowDef = D_006E0450[4];
            } else {
                t->shadowDef = D_006E0450[2];
            }
            t->hitShape = D_006DFD48[0];
            t->prevQuat = t->quat = t->postureQuat = *D_006F4C84[0][1];
        } else {
            t->shadowDef = D_006E0450[0];
            t->hitShape = D_006DFD48[0];
            t->prevQuat = t->quat = t->postureQuat = *D_006F4C84[0][0];
        }
        t->unkB9B = 0;
        t->unkD55 = 0x15;
        t->unk551 = 0xA;
        t->lookBone = 0x15;
        t->unkBA8 = 0x18;
        t->pushA.arg = 3;
        t->pushB.arg = 0xA;
    }
    t->unkD2C = 0;
    t->unkD40 = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8); /* its four timers cleared */
    Actor_StartFollowEffect(t, 3);
    if (gOptions.room != gEnemySets[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 0x11;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        Zombie_SetMotion(t, 0, 0);
        return;
    }
    if (gEnemySets[t->set].dead & 3) {
        Zombie_SetMotionBlend(t, D_006E4CA0[t->unkB9E], 0);
        if (gEnemySets[t->set].dead & 1) {
            t->act[2] = 5;
            t->hp = 0; /* no health left */
        } else {
            t->act[2] = 6;
        }
        t->act[0] = ZOMBIE_ACT_DOWNED;
        t->act[1] = t->unkB9E;
        t->act[3] = 0;
        goto done;
    }
    if (VER(t->unk4 == 0x63, 0)) {
        t->unk4 = 0;
        t->act[0] = ZOMBIE_ACT_DOWNED;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
    } else if (VER(k = t->unkC2B, t->unkC2B) != 0) {
#ifdef VERSION_F2
        t->moveFlags = 5;
#endif
        Zombie_SetMotionBlend(t, D_006E4CC0[VER(k, t->unkC2B)], 0);
        t->act[0] = 5;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        if ((u32)(t->unkC2B - 0xF) <= 1 || t->unkC2B == 0x11) {
            t->visible = 0; /* not drawn */
        }
        return;
    } else {
        Zombie_SetMotionBlend(t, 0, 0);
        /* its enemy set's 8 mark of `dead`: set up three model work areas (what they show has not been checked) */
        if (gEnemySets[t->set].dead & 8) {
            create_three_model_works(t, 3);
        }
        t->posture = 0;
        if (t->unk4 == 6) {
            Zombie_ChooseActionKind6(t);
            return;
        }
        if (t->unk4 == 9) {
            Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x19;
            t->act[2] = 0;
            t->act[3] = 0;
            t->posture = 1;
        } else {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        }
    }
    Zombie_SetWait(t);
done:
    Enemy_SetEventCode(t, 0);
}

/* Action 1 (calm), for zombies of kind 6 (row 6 of gZombieMoveByKind in File 1; File 2 uses it for more kinds): runs
   the function of its current step. Runs every frame it is in action 1.
   Steps: the 38 in gZombieMoveSteps (step_tables_f1.c for File 1, step_tables_f2.c for File 2).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_RunMoveStep(Thing *t) {
    gZombieMoveSteps[t->act[1]](t);
}

/* Action 1 (calm), for zombies of kind 7 (kinds 3 and 4 in File 2): runs the function of its current step and keeps
   the zombie off the floor (it is not put on the floor this frame); why these kinds are kept off the floor has not
   been checked. Runs every frame it is in action 1.
   Steps: gZombieMoveSteps, listed at Zombie_RunMoveStep above.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_MoveStepOffFloor(Thing *t) {
    gZombieMoveSteps[t->act[1]](t);
    t->noFloor = 1; /* it is not put on the floor */
}

/* Action 1, step 0, piece 1 (File 2: also steps 21 and 22): plays its idle motion. When its wait, counted in times
   round the motion, runs out, it ends the action and chooses afresh (Enemy_SaveOldActionAndEnd). When it has a target
   (enemy mark 0x800) it goes on to piece 2 with a short wait (Enemy_RollWaitFrames).
   Runs every frame it is in that piece; you see it sway on the spot.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_IdleLoop(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
        if (--t->timer1 < 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
    } else if (t->enemyFlags & 0x800) {
        t->act[2]++; /* on to the next piece */
        *(s16 *)t->unkC = Enemy_RollWaitFrames(t->waitRow);
    }
}

/* Action 1, step 0, piece 2 (File 2: also steps 21 and 22): waits a little (timer0, the two bytes at unkC); then,
   when it still has a target, it starts to wander after it (Zombie_StartWander: its kind's chooser picks the step),
   else back to piece 1.
   Runs every frame it is in that piece.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WaitThenReact(Thing *t) {
    if (--*(s16 *)t->unkC < 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}

/* Action 1, step 1 (walking its route): runs the function of its current piece (gZombieWalkRoutePieces).
   Runs every frame it is in action 1 (Zombie_Move), step 1, in both games.
    File 1: Pieces (gZombieWalkRoutePieces): 0 Zombie_WalkRouteStart, 1 Zombie_WalkRouteTurnTimer, 2
   Zombie_WalkRouteRecheck, 3 Zombie_WalkRouteLoop. File 2: Pieces (gZombieWalkRoutePieces): 0 Zombie_WalkRouteStart, 1
   Zombie_WalkRouteTurnTimer, 2 tick_enemy_wait_step (a short wait, then on), 3 Zombie_WalkRouteLoop.
   You see it shamble along its route.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WalkRoute(Thing *t) {
    gZombieWalkRoutePieces[t->act[2]](t);
}

/* Action 1, step 1, piece 0: starts walking (motion 5 in File 1, 2 in File 2) to the next point of its route
   (unkB9D picks its route group). When its walk time (timer1) is longer than 10 seconds (0x258, 600 sixtieths,
   divided by gFrameStep), it works out the frame on which this walk loop's last play ends (timer2, the two bytes at
   unk10: the walk time less the frames left in the motion, its end frame less the frame it is on), which piece 1
   compares with to try a random walk; otherwise timer2 is -1 (never).
   Runs every frame it is in action 1 (Zombie_Move), step 1 (Zombie_WalkRoute), piece 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WalkRouteStart(Thing *t) {
    s32 rate;
    s16 timer;

    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    Enemy_UpdateRouteGoal(t, 0, (s8)t->unkB9D);
    rate = gFrameStep;
    timer = t->timer1;
    if (0x258 / rate < timer) {
        *(s16 *)t->unk10 = timer - (s16)(s32)(*(f32 *)t->layers[0].unk4 - t->layers[0].frame) / rate - 1;
    } else {
        *(s16 *)t->unk10 = -1;
    }
    t->unkC37 = 0;
}

/* Turns the zombie toward its route goal while it walks; when its walk time ends it picks what to do next. When it
   has a target it goes to piece 2 with a short wait. At the frame piece 0 worked out (timer1 equal to timer2) it may
   start one of its other walks at random (Zombie_PickRandomMotion), played to its end in piece 3.
   Runs every frame of that piece; you see the zombie turn as it walks.
   Where it sits: action 1 (Zombie_Move), step 1 (Zombie_WalkRoute), piece 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WalkRouteTurnTimer(Thing *t) {
    s32 r;

    if (--t->timer1 < 0) {
        Enemy_SaveOldActionAndEnd(t);
    } else {
        Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
        Enemy_TurnTowardPoint(t, (f32 *)t->unkC44, t->turnSpeed);
        if (t->enemyFlags & 0x800) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = Enemy_RollWaitFrames(t->waitRow);
        } else {
#ifndef VERSION_F2
            /* File 1 only: on a slope (unkD45 1 up, -1 down) it takes walk step 2 or 3 instead. */
            if (t->unkD45 == 1) {
                Enemy_EnterAction(t, 1, 2); /* to Zombie_WalkSlopePlus */
            } else if (t->unkD45 == -1) {
                Enemy_EnterAction(t, 1, 3); /* to Zombie_WalkSlopeMinus */
            } else
#endif
            if (t->timer1 == t->timer2) {
                r = Zombie_PickRandomMotion(t);
                if (r != 0) {
                    t->act[2] = 3;
                    Zombie_SetMotionBlend(t, r + VER(5, 2), 0);
                }
            }
        }
    }
    /* move the animation on by one frame */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
}

/* Action 1, step 1, piece 3: walks along its route, turning to the next point, until this motion ends; then the
   next walking motion starts and it goes back to piece 1.
   Runs every frame it is in action 1 (Zombie_Move), step 1 (Zombie_WalkRoute), piece 3.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WalkRouteLoop(Thing *t) {
    t->timer1--;
    Enemy_UpdateRouteGoal(t, 1, (s8)t->unkB9D);
    Enemy_TurnTowardPoint(t, t->goalPos, t->turnSpeed);
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed) > 0) {
        t->act[2] = 1;
        Zombie_SetMotionBlend(t, VER(5, 2), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Action 1, step 5 (a short fast dash): runs the function of its current piece (gZombieRushPieces).
    Runs every frame it is in action 1 (Zombie_Move), step 5; you see it lurch forward fast, then slow down.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_Rush(Thing *t) {
    gZombieRushPieces[t->act[2]](t);
}

/* Action 1, step 5, piece 0: starts the walk motion at triple speed (unkC40, its motion speed, 3) for three plays of
   the motion (timer1 3); piece 1 slows it back to normal.
   Runs every frame it is in piece 0 of this step (entry 0 of File 2's table of the
   step's pieces, D_00249D60).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_RushStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->unkC40 = 3.0f;
    t->timer1 = 3;
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 6 (a short pause): runs the function of its current piece (gZombiePausePieces).
    Runs every frame it is in action 1 (Zombie_Move), step 6; you see it stand still a moment.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_Pause(Thing *t) {
    gZombiePausePieces[t->act[2]](t);
}

/* Action 1, step 9 (reaching for its target): runs the function of its current piece (gZombieReachForTargetPieces).
    Runs every frame it is in action 1 (Zombie_Move), step 9; you see it reach out towards a player. Pieces (File 2's
   D_00249D70): 0 Zombie_ReachForTargetStart, 1 Zombie_ReachForTargetLoop.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReachForTarget(Thing *t) {
    gZombieReachForTargetPieces[t->act[2]](t);
}

/* Action 1, step 9, piece 0: starts the reaching motion (0x46 in File 1, 0x22 in File 2) and sets its posture to 1
   (the reaching pose).
   Runs every frame it is in piece 0 of this step (entry 0 of File 2's table of the
   step's pieces, D_00249D70).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReachForTargetStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, VER(0x46, 0x22), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->posture = 1;
}

/* Action 1, step 11 (holding a pose for a while): runs the function of its current piece (gZombieHoldPosePieces).
    Runs every frame it is in action 1 (Zombie_Move), step 11; you see it hold one pose and wait.
   Pieces (gZombieHoldPosePieces): 0 Zombie_HoldPoseStart, 1 Zombie_HoldPoseLoop, 2 Zombie_HoldPoseRecheck.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HoldPose(Thing *t) {
    gZombieHoldPosePieces[t->act[2]](t);
}

/* Action 1, step 11, piece 2: waits a little (timer0, the two bytes at unkC); then, when it has a target, it starts
   to wander after it (Zombie_StartWander), else back to piece 1.
   Runs every frame it is in action 1 (Zombie_Move), step 11 (Zombie_HoldPose), piece 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HoldPoseRecheck(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--*(s16 *)t->unkC <= 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
}

/* Action 1, step 12 (lying still): makes the zombie unhittable while it lies in its motion, and runs the function
   of its current piece.
   Runs every frame it is in action 1 (Zombie_Move), step 12.
   Pieces (gZombieLieStillPieces): 0 Zombie_LieStillStart, 1 Zombie_LieStillThenGetUp, 2 Zombie_LieStillRecheck.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieStill(Thing *t) {
    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gZombieLieStillPieces[t->act[2]](t);
}

/* Action 1, step 12, piece 1: lies there until its wait runs out, then gets up (action 4 step 4, Zombie_GetUpPoseB);
   when it has a target first (enemy mark 0x800) it goes to piece 2 with a short wait (timer0, the two bytes at unkC).
   when it has a target it goes on to the next piece with a short wait.
   Runs every frame it is in action 1 (Zombie_Move), step 12 (Zombie_LieStill), piece 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieStillThenGetUp(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        Enemy_EnterAction(t, 4, 4); /* to Zombie_GetUpPoseB */
    } else if (t->enemyFlags & 0x800) {
        t->act[2]++; /* on to the next piece */
        *(s16 *)t->unkC = Enemy_RollWaitFrames(t->waitRow);
    }
}

/* Action 1, step 12, piece 2: after a short wait (timer0, the two bytes at unkC) it gets up (action 4 step 4,
   Zombie_GetUpPoseB) when it still has a target (enemy mark 0x800), else goes back to piece 1.
   Runs every frame it is in action 1 (Zombie_Move), step 12 (Zombie_LieStill), piece 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieStillRecheck(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--*(s16 *)t->unkC < 0) {
        if (t->enemyFlags & 0x800) {
            Enemy_EnterAction(t, 4, 4); /* to Zombie_GetUpPoseB */
        } else {
            t->act[2] = 1;
        }
    }
}

/* Action 1, step 13 (chasing its target, around a wall if needed): runs the function of its current piece
   (gZombieChaseAroundPieces).
   Runs every frame it is in action 1 (Zombie_Move), step 13, in both games.
   Pieces (File 1's gZombieChaseAroundPieces): 0 Zombie_ChaseAroundStart, 1 Zombie_ChaseAroundTurn, 2
   Zombie_ApproachDetourGoal, 3 Zombie_ChaseRushStart, 4 Zombie_ChaseAroundLoop, 5 Zombie_GoToPointFinish.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ChaseAround(Thing *t) {
    gZombieChaseAroundPieces[t->act[2]](t);
}

/* Action 1, step 13, piece 3: starts the walk motion at triple speed (unkC40 3) for three plays of the motion
   (timer1 3).
   Runs every frame it is in action 1 (Zombie_Move), step 13 (Zombie_ChaseAround), piece 3.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ChaseRushStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->unkC40 = 3.0f;
    t->timer1 = 3;
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 14 (going to a point): runs the function of its current piece (gZombieGoToPointPieces).
    Runs every frame it is in action 1 (Zombie_Move), step 14; you see it walk to a place in the room.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GoToPoint(Thing *t) {
    gZombieGoToPointPieces[t->act[2]](t);
}

/* Action 1, step 17 (going to its destination around an obstacle): runs the function of its current piece
   (gZombieGoAroundObstaclePieces).
    Runs every frame it is in action 1 (Zombie_Move), step 17; you see it walk round something in its way.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GoAroundObstacle(Thing *t) {
    gZombieGoAroundObstaclePieces[t->act[2]](t);
}

/* Action 1, step 18 (walking up to something solid ahead): runs the function of its current piece
   (gZombieApproachObstaclePieces).
   Runs every frame it is in action 1 (Zombie_Move), step 18, in both games.
   Pieces (File 1's gZombieApproachObstaclePieces): 0 Zombie_ApproachObstacleStart, 1 Zombie_ApproachObstacleTurn,
   2 Zombie_ApproachObstacleNext, 3 Zombie_ApproachObstacleProbe, 4 Zombie_ApproachObstacleFinish.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ApproachObstacle(Thing *t) {
    gZombieApproachObstaclePieces[t->act[2]](t);
}

/* Action 1, step 18, piece 1: turns to the heading it stored (in turnStep, which this step uses to keep a heading,
   not a turn rate) by at most 0x80 a frame (under 1 degree; 0x10000 is a full turn), then starts its approach motion
   (0x57 in File 1, 0x32 in File 2).
   Runs every frame it is in action 1 (Zombie_Move), step 18 (Zombie_ApproachObstacle), piece 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ApproachObstacleTurn(Thing *t) {
    if (Enemy_TurnYawLimited(&t->actor, t->turnStep - t->rot[1], 0x80) != 0) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, VER(0x57, 0x32), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}

/* Action 1, step 18, piece 2: when its approach motion ends, its attack is switched on (the lowest mark of byte 33 of
   its parts list off, the same switch Enemy60_AppearStep uses) and it starts the next motion (0x58 in File 1, 0x33 in
   File 2; which move that is has not been checked).
   Runs every frame it is in action 1 (Zombie_Move), step 18 (Zombie_ApproachObstacle), piece 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ApproachObstacleNext(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        Zombie_SetMotionBlend(t, VER(0x58, 0x33), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Action 1, step 20 (going back to where it started): runs the function of its current piece (gZombieReturnHomePieces).
    Runs every frame it is in action 1 (Zombie_Move), step 20; you see it walk back to where it started.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReturnHome(Thing *t) {
    gZombieReturnHomePieces[t->act[2]](t);
}

/* Action 1, step 23 (following its route without stopping): runs the function of its current piece
   (gZombieFollowRoutePieces).
    Runs every frame it is in action 1 (Zombie_Move), step 23; you see it walk its route without stopping. Pieces
   (File 2's D_00249D90): 0 Zombie_FollowRouteStart, 1 Zombie_FollowRouteLoop.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_FollowRoute(Thing *t) {
    gZombieFollowRoutePieces[t->act[2]](t);
}

/* Action 1, step 23, piece 0: heads for the next point of its route (unkB9D picks its route group) and starts
   walking.
   Runs every frame it is in piece 0 of this step (entry 0 of File 2's table of the
   step's pieces, D_00249D90).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_FollowRouteStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Enemy_UpdateRouteGoal(t, 0, (s8)t->unkB9D);
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 24 (standing where its enemy set placed it): makes the zombie unhittable and runs the function
   of its current piece.
   Runs every frame it is in action 1 (Zombie_Move), step 24.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_StandAtPlacement(Thing *t) {
    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gZombieStandAtPlacementPieces[t->act[2]](t);
}

/* Action 1, step 25 (lying and waiting): runs the function of its current piece (gZombieLieWaitPieces).
    Runs every frame it is in action 1 (Zombie_Move), step 25; you see it lie on the floor, waiting.
   Pieces (gZombieLieWaitPieces): 0 Zombie_LieWaitStart, 1 Zombie_LieWaitLoop, 2 Zombie_LieWaitRecheck.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieWait(Thing *t) {
    gZombieLieWaitPieces[t->act[2]](t);
}

/* Action 1, step 26 (walking its route slowly): runs the function of its current piece (gZombieSlowRouteWalkPieces).
    Runs every frame it is in action 1 (Zombie_Move), step 26; you see it walk its route slowly.
   Pieces (gZombieSlowRouteWalkPieces): 0 Zombie_SlowRouteWalkStart, 1 Zombie_WalkRouteGoalUntilWait, 2
   Zombie_SlowRouteWalkLoop.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_SlowRouteWalk(Thing *t) {
    gZombieSlowRouteWalkPieces[t->act[2]](t);
}

/* Action 1, step 27 (chasing its target with arms out): runs the function of its current piece
   (gZombieReachChasePieces).
    Runs every frame it is in action 1 (Zombie_Move), step 27; you see it come at a player with its arms out. Pieces
   (File 2's D_00249DA0): 0 Zombie_ReachChaseStart, 1 Zombie_ReachChaseLoop.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReachChase(Thing *t) {
    gZombieReachChasePieces[t->act[2]](t);
}

/* Action 1, step 27, piece 0: starts the reaching walk after its target.
   Runs every frame it is in piece 0 of this step (entry 0 of File 2's table of the
   step's pieces, D_00249DA0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReachChaseStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, VER(0x46, 0x22), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    Enemy_UpdateChaseGoal(t, 0);
}

/* Action 1, step 27, piece 1: goes after its target, turning to it; picks what to do next when it faces the
   target within 100 game units, and starts step 25 when it has lost it.
   Runs every frame it is in piece 1 of this step (entry 1 of File 2's table of the
   step's pieces, D_00249DA0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReachChaseLoop(Thing *t) {
    s16 err;
    s16 lim;

    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    Enemy_UpdateChaseGoal(t, 1);
    Enemy_TurnTowardPoint(t, t->goalPos, 0x40); /* by at most 0x40 a frame (about a third of a degree) */
    lim = (u32)t->sightAngle >> 1;
    err = t->targetAngle;
    if (err >= -lim && err <= lim && t->targetDist < 100.0f) {
        Enemy_EndAction(t);
        return;
    }
    if (!(t->enemyFlags & 0x800)) { /* no target now (enemy mark 0x800 off): lie and wait (step 25) */
        Enemy_EnterAction(t, 1, 0x19);
    }
}

/* Action 1, step 29 (going to the route node nearest its target): sets its movement flags and runs the function
   of its current piece.
   Runs every frame it is in action 1 (Zombie_Move), step 29, in both games.
   Pieces (File 1's gZombieGoToTargetNodePieces): 0 Zombie_GoToTargetNodeStart, 1 Zombie_GoToTargetNodeTurn, 2
   Zombie_GoToTargetNodeLoop, 3 Zombie_GoToTargetNodeProbe, 4 Zombie_GoToTargetNodeFinish.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GoToTargetNode(Thing *t) {
    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    gZombieGoToTargetNodePieces[t->act[2]](t);
}

/* Action 1, step 30 (lying in wait for a target): makes the zombie unhittable and runs the function of its
   current piece.
   Runs every frame it is in action 1 (Zombie_Move), step 30.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieInWait(Thing *t) {
    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gZombieLieInWaitPieces[t->act[2]](t);
}

/* Action 1, step 30, piece 0: starts the lying-in-wait motion (0x33 in File 1, 0x13 in File 2) and sets its posture
   to 1.
   Runs every frame it is in piece 0 of this step (entry 0 of File 2's table of the
   step's pieces, D_00249DB0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieInWaitStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->posture = 1;
    Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 30, piece 1: stays still until a target is within 150 game units and straight ahead (within 0x1000,
   22.5 degrees, either side), then grabs at it (action 2, step 5) and clears its event code, telling the others
   (Enemy_ClearAndSendEvent).
   Runs every frame it is in piece 1 of this step (entry 1 of File 2's table of the
   step's pieces, D_00249DB0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieInWaitForTarget(Thing *t) {
    s16 yaw;

    Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
    if ((t->enemyFlags & 0x800) && t->target != NULL && t->targetDist <= 150.0f) {
        yaw = t->targetAngle;
        if (yaw <= 0x1000 && yaw >= -0x1000) {
            Enemy_EnterAction(t, 2, 5);
            Enemy_ClearAndSendEvent(t, 0);
        }
    }
}

/* Action 1, step 31 (walking after its target): runs the function of its current piece (gZombieWalkAfterTargetPieces).
    Runs every frame it is in action 1 (Zombie_Move), step 31; you see it follow a player. Pieces (File 2's
   D_00249DB8): 0 Zombie_WalkAfterTargetStart, 1 Enemy_ChaseTarget.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WalkAfterTarget(Thing *t) {
    gZombieWalkAfterTargetPieces[t->act[2]](t);
}

/* Action 1, step 31, piece 0: starts walking after its target.
   Runs every frame it is in piece 0 of this step (entry 0 of File 2's table of the
   step's pieces, D_00249DB8).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WalkAfterTargetStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Enemy_UpdateChaseGoal(t, 0);
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 0; /* the normal walk, not the fast one */
}

/* Action 2 (grab), step 3 (turning toward its target): runs the function of its current piece (gZombieTurnGrabPieces).
    Runs every frame it is in action 2 (Zombie_RunGrab), step 3; you see it turn and grab at a player.
   Pieces (gZombieTurnGrabPieces): 0 Zombie_TurnGrabStart, 1 Zombie_TurnGrabTurn, 2 Zombie_TurnGrabEnd.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_TurnGrab(Thing *t) {
    gZombieTurnGrabPieces[t->act[2]](t);
}

/* Action 2 (grab), step 5 (reaching for its target): runs the function of its current piece (gZombieReachGrabPieces).
    Runs every frame it is in action 2 (Zombie_RunGrab), step 5; you see it lunge with its arms out. Pieces (File 2's
   D_00249DC8): 0 Zombie_ReachGrabStart, 1 Zombie_ReachGrabTry.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReachGrab(Thing *t) {
    gZombieReachGrabPieces[t->act[2]](t);
}

/* Action 2, step 5, piece 0: starts the reaching motion, ready to grab whoever it touches.
   Runs every frame it is in piece 0 of this step (entry 0 of File 2's table of the
   step's pieces, D_00249DC8).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReachGrabStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->posture = 1; /* the reaching pose */
    Zombie_SetMotionBlend(t, VER(0x47, 0x23), 0);
    t->grabAnswer = 0; /* no one touched yet */
    t->parts[33] &= 0xFE; /* its attack on (the lowest mark of byte 33 of its parts list off) */
    t->enemyFlags &= ~0x20; /* the 0x20 enemy mark off: it has not turned on anyone who hit it */
}

/* Action 2 (grab), step 6 (turning half round to its target): runs the function of its current piece
   (gZombieHalfTurnGrabPieces).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 6, in both games.
   Pieces (File 1's gZombieHalfTurnGrabPieces): 0 Zombie_HalfTurnGrabStart, 1 Zombie_HalfTurnGrabTurn, 2
   Zombie_HalfTurnGrabLunge, 3 Zombie_HalfTurnGrabFace, 4 Zombie_HalfTurnGrabCatch.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HalfTurnGrab(Thing *t) {
    gZombieHalfTurnGrabPieces[t->act[2]](t);
}

/* Action 2, step 10 (dropping to the floor): sets its movement flags, marks it as off the floor, makes it
   unhittable and runs the function of its current piece (gZombieDropPieces).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 10.
   Pieces (gZombieDropPieces): 0 Zombie_DropStart, 1 Zombie_FallToFloor, 2 Zombie_LandThenGetUp.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_Drop(Thing *t) {
    t->moveFlags = 0x2C; /* for this frame: nothing can hit it (4), its move is not scaled (8), it is carried along
                            (0x20) */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    gZombieDropPieces[t->act[2]](t);
}

/* Action 2, step 11 (a swipe): sets its movement flags, makes it unhittable and runs the function of its current
   piece.
    Runs every frame it is in action 2 (Zombie_RunGrab), step 11; you see it swipe at a player. Pieces (File 2's
   D_00249DD0): 0 Zombie_SwipeStart, 1 func_0067C150.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_Swipe(Thing *t) {
    t->moveFlags = 0xD; /* for this frame: walls do not stop it, nothing can hit it, its move is not scaled */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    gZombieSwipePieces[t->act[2]](t);
}

/* Action 2, step 11, piece 0: starts the swipe motion (0x73 in File 1, 0x1B in File 2) without blending, and its
   attack is switched on (the lowest mark of byte 33 of its parts list off).
   Runs every frame it is in piece 0 of this step (entry 0 of File 2's table of the
   step's pieces, D_00249DD0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_SwipeStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotion(t, VER(0x73, 0x1B), 0);
    t->parts[33] &= 0xFE;
}

/* Action 5 (special: waiting out of play): runs the function of its current step, then turns on the 0x100 enemy mark
   (what it does is not known yet).
   Where it sits: action 5 in File 1, and row 5 of D_0071CC50 in File 2.
   Steps: the 55 of gZombieHiddenSteps (step_tables_f1.c and step_tables_f2.c): waiting hidden, coming in by a door,
   getting up, dropping in.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_RunSpecialStep(Thing *t) {
    gZombieHiddenSteps[t->act[1]](t);
    t->enemyFlags |= 0x100;
}

/* Action 5, step 6: stays still in its waiting motion until its enemy set may start, then, after that set's delay
   in seconds, starts action 4 step 5 (Zombie_GetUpPoseC).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 6 in File 1, and action 5 (Zombie_WaitToAppear),
   step 6 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WaitForSetThenStand(Thing *t) {
    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8; /* the 8 enemy mark on (not known yet) */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* posture 6 and its waiting motion (0x38 in File 1, 0x16 in File 2; which pose that is has not been checked) */
        t->posture = 6;
        Zombie_SetMotionBlend(t, VER(0x38, 0x16), 0);
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 5); /* to Zombie_GetUpPoseC */
        }
        break;
    }
}

/* Action 5, step 9: hidden until its enemy set may start; then it lies in its lying motion, from a random frame,
   for that set's delay and gets up (action 4 step 4, Zombie_GetUpPoseB).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 9 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitLyingThenRise(Thing *t) {
    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* posture 6 and its lying motion 0x61 from a random frame (0 to 69), so lying zombies do not move together */
        t->posture = 6;
        t->visible = 0; /* not drawn */
        Zombie_SetMotionFromFrame(t, 0x61, 0, (random_number(1) & 0xFFFF) % 70);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 4); /* to Zombie_GetUpPoseB */
        }
        break;
    }
}

/* Action 5, step 17: stays hidden and out of play.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 17 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HideInPlace(Thing *t) {
    t->visible = 0; /* not drawn */
    t->moveFlags = 0x1F; /* for this frame: all five move marks (walls, floor, hits, unscaled, and 0x10) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8; /* the 8 enemy mark on (not known yet) */
}

/* Action 5, step 24: the zombie stands swaying in its waiting motion until an event flag is set, then walks off
   and is hidden.
   When it runs: every frame the zombie is in action 5, step 24 (Zombie_RunSpecialStep in File 1,
   Zombie_WaitToAppear in File 2). The player sees a zombie idling on the spot, then leaving when the story moves on.
   In: t, the zombie. Its set's parameters give the event flag (params[5]; 0: never leaves) and its speed in tenths
   (params[6] in File 1, params[7] in File 2; 0 or less counts as 1.0). While it waits nothing can hit it and
   nobody aims at it.
   Step map (act[2]):
     0. Flag already set: hide and go to 3. Else work out the speeds, start the waiting motion at a random frame
        (0 to 79) and go to 1.
     1. Play the waiting motion at 1/2.5 of its speed. Once the flag is set, start one of two leaving motions (a coin
        toss) and go to 2.
     2. Move one step forward (D_006E5670 turned to its heading) each frame while the leaving motion plays; when the
        motion ends, hide and go to 3.
     3. Stay hidden.
   Code note (match): the flag is tested through EvFlag_IsSet, which keeps only the low 8 bits of the flag's number
   first, as the original does.
   Name: worked out from what it does.
   How the games differ: the speed's parameter and the three motion numbers (0x58, 0x25, 0x10 in File 1; 0x33, 0x3E,
   0x36 in File 2).
   Games: Both games.
   Versions: Japanese. */
void Zombie_WaitForEventThenLeave(Thing *t) {
    Vec3f d;

    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->enemyFlags |= 8; /* the 8 enemy mark on (not known yet) */
    switch (t->act[2]) {
    case 0:
        if (t->params[5] != 0 && EvFlag_IsSet(t->params[5])) {
            t->act[2] = 3;
            t->visible = 0; /* not drawn */
            break;
        }
        t->act[2]++; /* on to the next piece */
        if ((t->unkCC = (f32)(u32)t->params[VER(6, 7)] / 10.0f) <= 0.0f) {
            t->unkCC = 1.0f;
        }
        t->unkD0 = t->unkCC / 2.5f;
        Zombie_SetMotionFromFrame(t, VER(0x58, 0x33), 0, (random_number(1) & 0xFFFF) % 80);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkD0); /* move the animation on by one frame */
        if (t->params[5] != 0 && EvFlag_IsSet(t->params[5])) {
            t->act[2]++; /* on to the next piece */
            if (random_number(1) & 0xFFFF & 1) {
                Zombie_SetMotionBlend(t, VER(0x25, 0x3E), 0);
            } else {
                Zombie_SetMotionBlend(t, VER(0x10, 0x36), 0);
            }
        }
        break;
    case 2:
        d = D_006E5670;
        flvecRotY(&d.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += d.x;
        t->pos[2] += d.z;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkCC) > 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
        }
        break;
    case 3:
        t->visible = 0; /* not drawn */
        break;
    }
}

/* Action 7 (door): runs the function of its current step.
   Runs every frame it is in action 7, in both games.
   Steps (File 1's gZombieDoorSteps): 0 Zombie_GoThroughDoor, 1 Zombie_OpenDoor, 2 Zombie_DoorDelay, 3
   Zombie_ClearDoorway, 4 Zombie_ComeInDoor, 5 Zombie_WalkOutOfDoor, 6 Zombie_ComeInLinkedDoor.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_UseDoor(Thing *t) {
    gZombieDoorSteps[t->act[1]](t);
}

/* Action 7, step 2 (waiting by a door): makes the zombie unhittable and runs the function of its current piece
   (gZombieDoorDelayPieces).
    Runs every frame it is in action 7 (Zombie_UseDoor), step 2; you see it wait by a door. Pieces (File 2's
   D_00249DE0): 0 Zombie_DoorDelayStart, 1 Zombie_HideWhenTimerEnds.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_DoorDelay(Thing *t) {
    t->moveFlags = 0x1F; /* for this frame: all five move marks (walls, floor, hits, unscaled, and 0x10) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gZombieDoorDelayPieces[t->act[2]](t);
}

/* Action 7, step 2, piece 0: starts its idle motion and a wait of two seconds.
   Runs every frame it is in piece 0 of this step (entry 0 of File 2's table of the
   step's pieces, D_00249DE0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_DoorDelayStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer1 = 0x78 / gFrameStep;
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Tells whether this zombie uses the other body (other bones and hit shape): its variant's entry in the enemy type
   table (gThingKinds[kind].defs[def], the row its def number picks) has unk5 set to 1. Out: 1 for the other body.
   Called when the zombie is set up and when it is hit.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Zombie_HasAltBody(Thing *t) {
    return gThingKinds[t->kind].defs[t->def].unk5 == 1;
}

/* Applies the zombie's two pushes: how far a hit bends its body (two turns of its body's bones). They last only one
   frame unless it is on a slope (unkD45, the slope under it, not 0).
   Runs every frame from Zombie_Update; you see the zombie's body sway when pushed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ApplyPushes(Thing *t) {
    if (t->pushA.v != 0) {
        Model_SetPartRotation(t, t->pushA.arg, &t->pushA);
    }
    if (t->pushB.v != 0) {
        Model_SetPartRotation(t, t->pushB.arg, &t->pushB);
    }
    if (t->unkD45 == 0) {
        t->pushA.v = 0;
        t->pushB.v = 0;
    }
}
