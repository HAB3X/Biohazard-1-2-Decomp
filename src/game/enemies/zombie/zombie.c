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
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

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

#define BIT(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))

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

/* Picks a point on its route between two route nodes, with no next node asked for.
   Called by zombie steps that walk a route.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_PickRoutePoint(void *pos, s32 a, s32 c) {
    Route_PickPointNearby(pos, a, -1, c, 0);
}

/* The zombie's frame: it keeps its old position and angles, looks at its target, answers a hit, runs the function of
   its current action, moves, applies pushes and tells the other players what it did; a zombie whose enemy set is in
   another room goes to its out-of-room action. File 2 only counts water over floor kind 2, runs Zombie_PickHeadTurn
   after the action (with 1 while moving) and uses its own tables.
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
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    Enemy_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0 && Zombie_ReactToHit(t, 0) != 0) {
        Zombie_SetWait(t);
        if (t->scripted == 0) {
            Enemy_SendChangedMessage(t, t->unk4 == 6 ? 0x2D : 0x2A);
        }
    }
    *(Vec3f *)p = *(Vec3f *)t->pos;
    p[1] += 200.0f;
    Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81 && VER(1, t->floorKind == 2)) { /* File 2 also wants floor kind 2 */
        t->standsInWater = 1;
    } else {
        t->standsInWater = 0;
    }
    Enemy_Wither(t);
    t->unkC29 = t->posture;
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
    if (t->skipRootMotion == 0) {
        Char_RotatedDisplacement(t);
    }
    Enemy_AddToHittableList(t);
    Enemy_RunKnockbacks(t, VER(D_006E4C78, D_007267B8), t->unkD1C);
    Zombie_ApplyPushes(t);
    Enemy_SendChangedMessage(t, t->tellOthers);
    VER(Zombie_SendEventOnce, Zombie_SendEventOnceF2)(t);
    if (t->act[0] != 0 && (t->act[0] != 5 || t->act[1] != 0x11) && gOptions.room != gEnemySets[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 0x11;
        t->act[2] = 0;
        t->act[3] = 0;
    }
}

/* Tells the other players about the zombie once, with a message number that depends on its kind and the room.
   Runs once for a zombie whose scene sends a message about it.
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

/* Sets the zombie up when it appears: its gravity, shadow and collision sphere by its variant, then its first action.
   That is lying down or waiting as its enemy set says, hidden when its room isn't the one we see, and otherwise
   idling.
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
    memset(t->unkC, 0, 8);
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

/* Action 1 (calm), kinds 6 and others in File 2: runs the function of its current step.
   Runs every frame it is in action 1 in File 1, and action 1 in File 2.
   Steps: the 38 in gZombieMoveSteps (step_tables_f1.c for File 1, step_tables_f2.c for File 2).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_RunMoveStep(Thing *t) {
    gZombieMoveSteps[t->act[1]](t);
}

/* Action 1 (calm), kind 7 (kinds 3 and 4 in File 2): runs the function of its current step and marks the zombie as
   not standing on a floor.
   Runs every frame it is in action 1 in File 1, and action 1 in File 2.
   Steps: gZombieMoveSteps, listed at Zombie_RunMoveStep above.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_MoveStepOffFloor(Thing *t) {
    gZombieMoveSteps[t->act[1]](t);
    t->noFloor = 1; /* it is not put on the floor */
}

/* Action 1, step 0, piece 1 (File 2: also steps 21 and 22): plays its idle motion and goes back to idling
   when its wait, counted in loops of the motion, runs out; when it has a target it goes on to piece 2 with a
   short wait.
   Runs every frame it is in action 1 (Zombie_Move), step 0 (Zombie_Idle), piece 1 in File 1, and action 1
   (Zombie_Move), step 0 (Zombie_Idle), piece 1; action 1 (Zombie_Move), step 21 (Zombie_Idle), piece 1; action 1
   (Zombie_Move), step 22 (Zombie_Idle), piece 1 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_IdleLoop(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
        if (--t->timer1 < 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
    } else if (t->enemyFlags & 0x800) {
        t->act[2]++; /* on to the next piece */
        *(s16 *)t->unkC = Enemy_RollWaitFrames(t->waitRow);
    }
}

/* Action 1, step 0, piece 2 (File 2: also steps 21 and 22): waits a little; then it goes for its target when
   it still has one, else back to piece 1.
   Runs every frame it is in action 1 (Zombie_Move), step 0 (Zombie_Idle), piece 2 in File 1, and action 1
   (Zombie_Move), step 0 (Zombie_Idle), piece 2; action 1 (Zombie_Move), step 21 (Zombie_Idle), piece 2; action 1
   (Zombie_Move), step 22 (Zombie_Idle), piece 2 in File 2.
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
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* Action 1, step 1 (walking its route): runs the function of its current piece (gZombieWalkRoutePieces).
   Runs every frame it is in action 1 (Zombie_Move), step 1 in File 1, and action 1 (Zombie_Move), step 1 in File 2.
   File 1: Pieces (gZombieWalkRoutePieces): 0 Zombie_WalkRouteStart, 1 Zombie_WalkRouteTurnTimer, 2
   Zombie_WalkRouteRecheck, 3 Zombie_WalkRouteLoop. File 2: Pieces (gZombieWalkRoutePieces): 0 Zombie_WalkRouteStart, 1
   Zombie_WalkRouteTurnTimer, 2 tick_enemy_wait_step, 3 Zombie_WalkRouteLoop.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WalkRoute(Thing *t) {
    gZombieWalkRoutePieces[t->act[2]](t);
}

/* Action 1, step 1, piece 0: starts walking to the next point of its route and, when its wait is longer than 600
   frames (10 seconds), works out when this motion ends.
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

/* Turns the zombie toward its route goal while it walks; when its wait ends it picks what to do next and may start
   another motion.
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
    Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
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
    if (Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed) > 0) {
        t->act[2] = 1;
        Zombie_SetMotionBlend(t, VER(5, 2), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Action 1, step 5 (a short fast dash): runs the function of its current piece (gZombieRushPieces).
   Runs every frame it is in action 1 (Zombie_Move), step 5.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_Rush(Thing *t) {
    gZombieRushPieces[t->act[2]](t);
}

/* Action 1, step 5, piece 0: starts the walk motion at triple speed, three times over.
   Held in row 0 of D_00249D60.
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
   Runs every frame it is in action 1 (Zombie_Move), step 6.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_Pause(Thing *t) {
    gZombiePausePieces[t->act[2]](t);
}

/* Action 1, step 9 (reaching for its target): runs the function of its current piece (gZombieReachForTargetPieces).
   Runs every frame it is in action 1 (Zombie_Move), step 9.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReachForTarget(Thing *t) {
    gZombieReachForTargetPieces[t->act[2]](t);
}

/* Action 1, step 9, piece 0: starts the reaching motion and sets its posture to 1.
   Held in row 0 of D_00249D70.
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
   Runs every frame it is in action 1 (Zombie_Move), step 11.
   Pieces (gZombieHoldPosePieces): 0 Zombie_HoldPoseStart, 1 Zombie_HoldPoseLoop, 2 Zombie_HoldPoseRecheck.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HoldPose(Thing *t) {
    gZombieHoldPosePieces[t->act[2]](t);
}

/* Action 1, step 11, piece 2: waits a little; then it goes for its target when it has one, else back to piece 1.
   Runs every frame it is in action 1 (Zombie_Move), step 11 (Zombie_HoldPose), piece 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HoldPoseRecheck(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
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
    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gZombieLieStillPieces[t->act[2]](t);
}

/* Action 1, step 12, piece 1: lies there until its wait runs out, then gets up (action 4 step 4, Zombie_GetUpPoseB);
   when it has a target it goes on to the next piece with a short wait.
   Runs every frame it is in action 1 (Zombie_Move), step 12 (Zombie_LieStill), piece 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieStillThenGetUp(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        Enemy_EnterAction(t, 4, 4); /* to Zombie_GetUpPoseB */
    } else if (t->enemyFlags & 0x800) {
        t->act[2]++; /* on to the next piece */
        *(s16 *)t->unkC = Enemy_RollWaitFrames(t->waitRow);
    }
}

/* Action 1, step 12, piece 2: after a short wait it gets up (action 4 step 4, Zombie_GetUpPoseB) when it still has a
   target, else goes back to piece 1.
   Runs every frame it is in action 1 (Zombie_Move), step 12 (Zombie_LieStill), piece 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieStillRecheck(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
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
   Runs every frame it is in action 1 (Zombie_Move), step 13 in File 1, and action 1 (Zombie_Move), step 13 in File 2.
   Steps: None, listed at Zombie_WalkRoute above.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ChaseAround(Thing *t) {
    gZombieChaseAroundPieces[t->act[2]](t);
}

/* Action 1, step 13, piece 3: starts the walk motion at triple speed, three times over.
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
   Runs every frame it is in action 1 (Zombie_Move), step 14.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GoToPoint(Thing *t) {
    gZombieGoToPointPieces[t->act[2]](t);
}

/* Action 1, step 17 (going to its destination around an obstacle): runs the function of its current piece
   (gZombieGoAroundObstaclePieces).
   Runs every frame it is in action 1 (Zombie_Move), step 17.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GoAroundObstacle(Thing *t) {
    gZombieGoAroundObstaclePieces[t->act[2]](t);
}

/* Action 1, step 18 (walking up to something solid ahead): runs the function of its current piece
   (gZombieApproachObstaclePieces).
   Runs every frame it is in action 1 (Zombie_Move), step 18 in File 1, and action 1 (Zombie_Move), step 18 in File 2.
   Steps: None, listed at Zombie_WalkRoute above.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ApproachObstacle(Thing *t) {
    gZombieApproachObstaclePieces[t->act[2]](t);
}

/* Action 1, step 18, piece 1: turns to the heading it has stored, then starts its approach motion.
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
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* Action 1, step 18, piece 2: when its approach motion ends, clears one of its part flags and starts the next
   motion.
   Runs every frame it is in action 1 (Zombie_Move), step 18 (Zombie_ApproachObstacle), piece 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ApproachObstacleNext(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        Zombie_SetMotionBlend(t, VER(0x58, 0x33), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Action 1, step 20 (going back to where it started): runs the function of its current piece (gZombieReturnHomePieces).
   Runs every frame it is in action 1 (Zombie_Move), step 20.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReturnHome(Thing *t) {
    gZombieReturnHomePieces[t->act[2]](t);
}

/* Action 1, step 23 (following its route without stopping): runs the function of its current piece
   (gZombieFollowRoutePieces).
   Runs every frame it is in action 1 (Zombie_Move), step 23.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_FollowRoute(Thing *t) {
    gZombieFollowRoutePieces[t->act[2]](t);
}

/* Action 1, step 23, piece 0: heads for the next point of its route and starts walking.
   Held in row 0 of D_00249D90.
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
    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gZombieStandAtPlacementPieces[t->act[2]](t);
}

/* Action 1, step 25 (lying and waiting): runs the function of its current piece (gZombieLieWaitPieces).
   Runs every frame it is in action 1 (Zombie_Move), step 25.
   Pieces (gZombieLieWaitPieces): 0 Zombie_LieWaitStart, 1 Zombie_LieWaitLoop, 2 Zombie_LieWaitRecheck.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieWait(Thing *t) {
    gZombieLieWaitPieces[t->act[2]](t);
}

/* Action 1, step 26 (walking its route slowly): runs the function of its current piece (gZombieSlowRouteWalkPieces).
   Runs every frame it is in action 1 (Zombie_Move), step 26.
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
   Runs every frame it is in action 1 (Zombie_Move), step 27.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReachChase(Thing *t) {
    gZombieReachChasePieces[t->act[2]](t);
}

/* Action 1, step 27, piece 0: starts the reaching walk after its target.
   Held in row 0 of D_00249DA0.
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
   Held in row 1 of D_00249DA0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReachChaseLoop(Thing *t) {
    s16 err;
    s16 lim;

    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    Enemy_UpdateChaseGoal(t, 1);
    Enemy_TurnTowardPoint(t, t->goalPos, 0x40);
    lim = (u32)t->sightAngle >> 1;
    err = t->targetAngle;
    if (err >= -lim && err <= lim && t->targetDist < 100.0f) {
        Enemy_EndAction(t);
        return;
    }
    if (!(t->enemyFlags & 0x800)) {
        Enemy_EnterAction(t, 1, 0x19);
    }
}

/* Action 1, step 29 (going to the route node nearest its target): sets its movement flags and runs the function
   of its current piece.
   Runs every frame it is in action 1 (Zombie_Move), step 29 in File 1, and action 1 (Zombie_Move), step 29 in File 2.
   Steps: None, listed at Zombie_WalkRoute above.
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
    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gZombieLieInWaitPieces[t->act[2]](t);
}

/* Action 1, step 30, piece 0: starts the lying-in-wait motion and sets its posture to 1.
   Held in row 0 of D_00249DB0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieInWaitStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->posture = 1;
    Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 30, piece 1: stays still until a target is within 150 game units straight ahead, then grabs at it
   (action 2, step 5).
   Held in row 1 of D_00249DB0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieInWaitForTarget(Thing *t) {
    s16 yaw;

    Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
    if ((t->enemyFlags & 0x800) && t->target != NULL && t->targetDist <= 150.0f) {
        yaw = t->targetAngle;
        if (yaw <= 0x1000 && yaw >= -0x1000) {
            Enemy_EnterAction(t, 2, 5);
            Enemy_ClearAndSendEvent(t, 0);
        }
    }
}

/* Action 1, step 31 (walking after its target): runs the function of its current piece (gZombieWalkAfterTargetPieces).
   Runs every frame it is in action 1 (Zombie_Move), step 31.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WalkAfterTarget(Thing *t) {
    gZombieWalkAfterTargetPieces[t->act[2]](t);
}

/* Action 1, step 31, piece 0: starts walking after its target.
   Held in row 0 of D_00249DB8.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WalkAfterTargetStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Enemy_UpdateChaseGoal(t, 0);
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 0;
}

/* Action 2 (grab), step 3 (turning toward its target): runs the function of its current piece (gZombieTurnGrabPieces).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 3.
   Pieces (gZombieTurnGrabPieces): 0 Zombie_TurnGrabStart, 1 Zombie_TurnGrabTurn, 2 Zombie_TurnGrabEnd.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_TurnGrab(Thing *t) {
    gZombieTurnGrabPieces[t->act[2]](t);
}

/* Action 2 (grab), step 5 (reaching for its target): runs the function of its current piece (gZombieReachGrabPieces).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 5.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReachGrab(Thing *t) {
    gZombieReachGrabPieces[t->act[2]](t);
}

/* Action 2, step 5, piece 0: starts the reaching motion, ready to grab whoever it touches.
   Held in row 0 of D_00249DC8.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReachGrabStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->posture = 1;
    Zombie_SetMotionBlend(t, VER(0x47, 0x23), 0);
    t->grabAnswer = 0;
    t->parts[33] &= 0xFE;
    t->enemyFlags &= ~0x20;
}

/* Action 2 (grab), step 6 (turning half round to its target): runs the function of its current piece
   (gZombieHalfTurnGrabPieces).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 6 in File 1, and action 2 (Zombie_RunGrab), step 6 in File
   2.
   Steps: None, listed at Zombie_WalkRoute above.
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
    t->moveFlags = 0x2C;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    gZombieDropPieces[t->act[2]](t);
}

/* Action 2, step 11 (a swipe): sets its movement flags, makes it unhittable and runs the function of its current
   piece.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 11.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_Swipe(Thing *t) {
    t->moveFlags = 0xD;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    gZombieSwipePieces[t->act[2]](t);
}

/* Action 2, step 11, piece 0: starts the swipe motion without blending and clears one of its part flags.
   Held in row 0 of D_00249DD0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_SwipeStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotion(t, VER(0x73, 0x1B), 0);
    t->parts[33] &= 0xFE;
}

/* Action 5 (special: waiting out of play): runs the function of its current step, then sets one flag.
   Where it sits: action 5 in File 1, and row 5 of D_0071CC50 in File 2.
   Steps: None, listed at Zombie_WalkRoute above.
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
    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 6;
        Zombie_SetMotionBlend(t, VER(0x38, 0x16), 0);
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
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
    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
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
    t->moveFlags = 0x1F;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
}

/* An enemy waiting for event flag 0xBB1 (in its own time, 0xBB2 tenths of a second): it idles
   (motion 0x58 from a random frame) until the flag is set, then starts motion 0x25 or 0x10 (or,
   in step 2, walks out of view); with the flag already set it stays hidden. */
#ifdef NON_MATCHING   /* the event flag tests (the original masks the flag number first) */
/* Action 5, step 24: stands in its waiting motion, from a random frame and at its own speed, until the event flag
   of its enemy set is set; then it walks off and hides. The original masks the flag number first.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 24 in File 1, and action 5 (Zombie_WaitToAppear),
   step 24 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WaitForEventThenLeave(Thing *t) {
    Vec3f d;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        if (t->params[5] != 0 && BIT(gWorldState.flagBanks[6], t->params[5])) {
            t->act[2] = 3;
            t->visible = 0; /* not drawn */
            break;
        }
        t->act[2]++; /* on to the next piece */
        if ((t->unkCC = (f32)(u32)t->params[6] / 10.0f) <= 0.0f) {
            t->unkCC = 1.0f;
        }
        t->unkD0 = t->unkCC / 2.5f;
        Zombie_SetMotionFromFrame(t, 0x58, 0, (random_number(1) & 0xFFFF) % 80);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, t->unkD0); /* move the animation on by one frame */
        if (t->params[5] != 0 && BIT(gWorldState.flagBanks[6], t->params[5])) {
            t->act[2]++; /* on to the next piece */
            if (random_number(1) & 0xFFFF & 1) {
                Zombie_SetMotionBlend(t, 0x25, 0);
            } else {
                Zombie_SetMotionBlend(t, 0x10, 0);
            }
        }
        break;
    case 2:
        d = D_006E5670;
        flvecRotY(&d.x, kTwoPi * (u16)t->rot[1] / 65536.0f);
        t->pos[0] += d.x;
        t->pos[2] += d.z;
        if (Actor_AdvanceMotionTracks(t, t->unkCC) > 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
        }
        break;
    case 3:
        t->visible = 0; /* not drawn */
        break;
    }
}
#endif

/* Action 7 (door): runs the function of its current step.
   Runs every frame it is in action 7 in File 1, and action 7 in File 2.
   Steps: None, listed at Zombie_WalkRoute above.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_UseDoor(Thing *t) {
    gZombieDoorSteps[t->act[1]](t);
}

/* Action 7, step 2 (waiting by a door): makes the zombie unhittable and runs the function of its current piece
   (gZombieDoorDelayPieces).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_DoorDelay(Thing *t) {
    t->moveFlags = 0x1F;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gZombieDoorDelayPieces[t->act[2]](t);
}

/* Action 7, step 2, piece 0: starts its idle motion and a wait of two seconds.
   Held in row 0 of D_00249DE0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_DoorDelayStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer1 = 0x78 / gFrameStep;
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Tells whether this zombie's definition marks it as the alternative body type (the one with other bones and hit
   shape).
   Called when the zombie is set up and when it is hit.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Zombie_HasAltBody(Thing *t) {
    return gThingKinds[t->kind].defs[t->def].unk5 == 1;
}

/* Applies the zombie's two pushes (body rotations); they last only one frame unless it is on a slope.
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
