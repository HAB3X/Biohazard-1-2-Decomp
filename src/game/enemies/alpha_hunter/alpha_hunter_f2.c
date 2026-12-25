/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): File 2's own steps of its move, attack, hurt, down and hidden actions and
   its reset step. t->act[0] is its action, t->act[1] the step and t->act[2] where in the step it is. Actions: 1 move,
   2 attack, 3 hurt, 4 down, 5 hidden, 7 entrance, 10 reset.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "savedtarget.h"
#include "actor_f2.h"
#include "item.h"
#include "talkcond.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "gamma_hunter.h"
#include "enums/act_alpha_hunter.h"
#include "alpha_hunter_f2_decls.h"

extern EnemySet gEnemySets[];
extern f32 gEnemySpeeds[][3];

s8 Actor_AdvanceMotionTracks(ActorD *a, f32 speed);
void Actor_SetTrackRestartMarks(ActorD *a);
s32 Enemy_TurnYawLimited(Actor *a, s16 err, s32 step);
void AlphaHunter_ChangeMotionF2();
void AlphaHunter_ChangeAction(ActorD *a, s32 act, s32 step);
void AlphaHunter_ChooseNextAction(ActorD *a);
void Enemy_UpdateRouteGoal(ActorD *a, s32 mode, s8 slot);
void Enemy_TurnTowardPoint(ActorD *a, f32 *pos, s16 step);
void AlphaHunter_StartIdleOrRoam(ActorD *a);
void AlphaHunter_StartChase(ActorD *a);
s32 Enemy_PickTarget(ActorD *a, s32 range);
s16 Enemy_RollWaitFrames(u8 row);
void AlphaHunter_AimBodyAtTarget();
s32 AlphaHunter_TryStartAttackF2();
extern u8 D_0071A06E[];
s8 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
s32 Enemy_SendChangedMessage();
extern u8 gFrameStep;

void Enemy_StartMotionLayers(ActorD *a, s16 motion, f32 start, f32 blend);

/* Sets the alpha hunter up in File 2: as File 1's AlphaHunter_Init, but it starts off the floor and settles on it only
   when it starts idling, sets two more bytes of its work block (3 at 0x71, 0xC at 0x83), and a hidden hunter skips
   its root motion.
   Runs every frame it is in action 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_InitF2(Thing *t) {
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->noFloor = 1; /* it is not put on the floor */
    t->toldOthers = 0;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->node = 0xFF;
    t->nextNode = 0xFF;
    t->shadowDef = D_0023AB1C[0];
    t->hitShape = D_0023AB20[0];
    t->postureQuat = *gHunterPoseSources[0]->pose0;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->lookBone = 0x18;
    t->unk551 = 0xD;
    AlphaHunter_ClearAim(t);
    gHunterWork->pad0[0x10] = 0;
    gHunterWork->pad0[0x24] = 0;
    gHunterWork->pad0[0x71] = 3;
    gHunterWork->pad0[0x83] = 0xC;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    if (gOptions.room != D_0071A052[t->set * 0x60]) {
        t->act[0] = ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION_F2;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        t->partShown[1] = 0;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        return;
    }
    if (gEnemySetsDead[t->set * 0x60] & 3) {
        AlphaHunter_ChangeMotionF2(t, D_249B38[t->unkB9E]);
        t->act[0] = ALPHA_HUNTER_ACT_RUN_DOWN_ACTION_F2;
        t->act[1] = t->unkB9E;
        t->act[2] = 3;
        t->act[3] = 0;
        t->hp = 0; /* no health left */
        t->partShown[1] = 0;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        return;
    }
    if (t->unkC2B != 0) {
        AlphaHunter_ChangeMotionF2(t, D_249B40[t->unkC2B & 0xFF]);
        t->act[0] = ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION_F2;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        if (t->unkC2B != 2) {
            t->partShown[1] = 0;
            t->unk_CA0 = -1;
            t->unk_CA1 = 0xFF;
        }
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        return;
    }
    AlphaHunter_ChangeMotionF2(t, 0);
    t->posture = 0;
    t->act[0] = ALPHA_HUNTER_ACT_RUN_MOVE_ACTION_F2;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    t->partShown[1] = 0;
    t->unk_CA0 = -1;
    t->unk_CA1 = 0xFF;
    t->noFloor = 0;
    AlphaHunter_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Roaming step handler: step 0 starts motion 1 and picks a route goal. Step 1 keeps the goal fresh and turns toward the
   route point, picks the next idle or roam action when its timer runs out, and arms a reaction delay once it
   has a target. Step 2 waits out that delay and then starts the chase or goes back to step 1.
   Where it sits: action 1 (AlphaHunter_RunMoveActionF2), step 1; run by AlphaHunter_RunMoveAction, step 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_Roam(ActorD *a) {
    s16 left;
    s16 wait;

    a->unkBBC.byte[1] = 0;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotionF2(a, 1);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Enemy_UpdateRouteGoal(a, 0, a->unkBB5);
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            AlphaHunter_StartIdleOrRoam(a);
        } else {
            Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
            Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
            if (Enemy_PickTarget(a, 0xFA) != 0) {
                a->act[2]++; /* on to the next piece */
                a->timer0 = Enemy_RollWaitFrames(a->unkCA2);
            }
        }
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[a->unkBB8.byte[1]][0]); /* move the animation on by one frame */
        break;
    case 2:
        wait = a->timer0 - 1;
        a->timer0 = wait;
        if (wait <= 0) {
            if (Enemy_PickTarget(a, 0xFA) != 0) {
                AlphaHunter_StartChase(a);
            } else {
                a->act[2] = 1;
            }
        }
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[a->unkBB8.byte[1]][0]); /* move the animation on by one frame */
        break;
    }
}

/* File 2's copy of AlphaHunter_StandAndAim: stands and aims at its target, and picks its next action when its timer
   runs out.
   Where it sits: action 1 (AlphaHunter_RunMoveActionF2), step 2; run by AlphaHunter_RunMoveAction, step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_StandAndAimF2(ActorD *a) {
    s16 left;
    s16 wait;

    a->unkBBC.byte[1] = 0;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotionF2(a, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        AlphaHunter_AimBodyAtTarget(a, 0);
        break;
    case 1:
        if (a->timer0 != 0) {
            wait = a->timer0 - 1;
            a->timer0 = wait;
            if (wait <= 0) {
                a->timer0 = 0;
            }
        } else if (AlphaHunter_TryStartAttackF2(a) != 0) {
            AlphaHunter_AimBodyAtTarget(a, 0);
            return;
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        AlphaHunter_AimBodyAtTarget(a, 1);
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            AlphaHunter_ChooseNextAction(a);
        }
        break;
    }
}

/* Action 1, step 3. Closes in on its target, with motion 1 from more than 200 away and motion 2 nearer; it does not
   change between them in the first half second. Goes to step 0 when it loses the target and to step 4 when the timer
   runs out.
   File 2 also clears noFloor, and turns toward its goal only while in motion 1.
   Where it sits: action 1 (AlphaHunter_RunMoveActionF2), step 3; run by AlphaHunter_RunMoveAction, step 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_ChaseTarget(Thing *t) {
    s32 frames;

#ifdef VERSION_F2
    t->noFloor = 0;
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_UpdateChaseGoal(t, 0);
        t->timer2 = 30 / gFrameStep;
        if (t->targetDist <= 200.0f) {
            AlphaHunter_ChangeMotionF2(t, 2);
            t->spin[0] = 1;
        } else {
            AlphaHunter_ChangeMotionF2(t, 1);
            t->spin[0] = 0;
        }
        Actor_SetTrackRestartMarks((ActorD *)t); /* mark every animation layer to start over */
        AlphaHunter_ClearAim(t);
        break;
    case 1:
        if (t->timer0 != 0) {
            frames = t->timer0 - 1;
            t->timer0 = frames;
            if ((s16)frames <= 0) {
                t->timer0 = 0;
            }
        } else if (AlphaHunter_TryStartAttackF2((ActorD *)t) != 0) {
            AlphaHunter_ClearAim(t);
            break;
        }
        Actor_AdvanceMotionTracks((ActorD *)t, 1.0f); /* move the animation on by one frame */
        Enemy_UpdateChaseGoal(t, 1);
#ifdef VERSION_F2
        if (t->motion == 1) /* File 2 turns only while it runs */
#endif
        AlphaHunter_TurnTowardPoint(t, (f32 *)t->unkC44, 0x200);
        AlphaHunter_AimBodyAtTarget(t, 1);
        Enemy_DripBlood(t, &t->pickup);
        if (t->timer2 == 0) {
            if (t->spin[0] != 0) {
                if (!(t->targetDist <= 200.0f)) {
                    AlphaHunter_ChangeMotionF2(t, 1);
                    Actor_SetTrackRestartMarks((ActorD *)t); /* mark every animation layer to start over */
                    t->spin[0] = 0;
                }
            } else if (t->targetDist <= 200.0f) {
                AlphaHunter_ChangeMotionF2(t, 2);
                Actor_SetTrackRestartMarks((ActorD *)t); /* mark every animation layer to start over */
                t->spin[0] = 1;
            }
        } else {
            frames = t->timer2 - 1;
            t->timer2 = frames;
            if ((s16)frames <= 0) {
                t->timer2 = 0;
            }
        }
        if (!(Enemy_PickTarget((ActorD *)t, 0xFA) & 0xFF)) {
            AlphaHunter_ChangeAction((ActorD *)t, 1, 0);
            break;
        }
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            AlphaHunter_ChangeAction((ActorD *)t, 1, 4);
        }
        break;
    }
}

/* Action 2 (attack), File 2: sets the unknown state byte to 1 (unknowns.tsv) and runs the current step.
   Runs every frame it is in action 2.
   Steps (gAlphaHunterAttackStepsF2): 0 AlphaHunter_AttackWeakTargetF2, 1 AlphaHunter_MidRangeAttack, 2
   AlphaHunter_TrackingAttackF2, 3 AlphaHunter_AttackUnarmedTarget, 4 AlphaHunter_TurnAndPounce, 5
   AlphaHunter_CloseAttack.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_RunAttackActionF2(ActorD *a) {
    a->unkC4A = 1;
    gAlphaHunterAttackStepsF2[a->act[1]](a);
}

/* Action 2, step 0: the attack the alpha hunter picks first for a target close by (within 100 game units) with a
   quarter of its health or less. It swings (animation 0x12), turning toward its target during animation frames 6 to
   15, then stands and aims (action 1 step 2, AlphaHunter_StandAndAimF2).

   Pieces:
     0  note the heading to turn to (measured to the target when unkC42 is 2, else the angle kept to the target); start
        the swing; it takes part in hits and collision (contactFlags bit 1 off)
     1  between frames 6 and 15 turn toward that heading, up to 0xC00 (about 17 degrees) a frame. No "break": piece 2
        runs in the same frame
     2  when the swing ends, leave hits and collision out again and stand and aim

   Where it sits: action 2 (AlphaHunter_RunAttackActionF2), step 0.
   Runs every frame of that attack; you see the hunter swing at you. Name: worked out from what it does (the pick for a
   weak target close by).

   How the games differ: File 1's AlphaHunter_AttackWeakTarget turns (with a half-turn first when the target is far
   behind) before it swings.

   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_AttackWeakTargetF2(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->unkC42 == 2) {
            s16 bearing = AlphaHunter_GetTurnToTarget(a, a->target);

            a->timer2 = bearing + a->rot[1];
        } else {
            a->timer2 = a->unkBF4 + a->rot[1];
        }
        AlphaHunter_ChangeMotionF2(a, 0x12);
        a->contactFlags &= 0xFE;
        break;
    case 1:
        if (a->unk1E4 >= 6.0f) {
            if (a->unk1E4 <= 15.0f) {
                if (Enemy_TurnYawLimited(&a->actor, a->timer2 - a->rot[1], 0xC00) != 0) {
                    a->act[2]++; /* on to the next piece */
                }
            }
        }
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            AlphaHunter_ChangeAction(a, 1, 2); /* to AlphaHunter_StandAndAimF2 */
        }
        break;
    }
}

/* Action 2, step 1: one of the attacks the alpha hunter picks at 150 game units, at a target holding something (1 time
   in 4). It swings (animation 0x13), turning toward its target during animation frames 8 to 22, then stands and aims
   (action 1 step 2, AlphaHunter_StandAndAimF2).

   Pieces: as AlphaHunter_AttackWeakTargetF2.

   Where it sits: action 2 (AlphaHunter_RunAttackActionF2), step 1.
   Runs every frame of that attack; you see the hunter turn to you and swing. Name: worked out from what it does (one
   of the 150-unit picks).

   How the games differ: File 1's copy turns first, then swings, then chooses its next action.

   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_MidRangeAttack(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->unkC42 == 2) {
            s32 diff = AlphaHunter_GetTurnToTarget(a, a->target);

            a->timer2 = diff + a->rot[1];
        } else {
            a->timer2 = a->unkBF4 + a->rot[1];
        }
        AlphaHunter_ChangeMotionF2(a, 0x13);
        a->contactFlags &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 8.0f)) {
            if (dist <= 22.0f &&
                Enemy_TurnYawLimited(&a->actor, a->timer2 - a->rot[1], 0xC00) != 0) {
                a->act[2]++; /* on to the next piece */
            }
        }
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            AlphaHunter_ChangeAction(a, 1, 2); /* to AlphaHunter_StandAndAimF2 */
        }
        return;
    }
}

/* Action 2, step 2: the attack the alpha hunter picks at 200 game units when it or its target is low on health. It
   swings (animation 0x14), turning toward its target during animation frames 154 to 172, then stands and aims (action
   1, step 2).

   Pieces: as AlphaHunter_AttackWeakTargetF2.

   Where it sits: action 2 (AlphaHunter_RunAttackActionF2), step 2.
   Runs every frame of that attack; you see the hunter swing while it turns to you. Name: worked out from what it does
   (the File 1 copy turns to follow the target).

   How the games differ: File 1's AlphaHunter_TrackingAttack keeps turning to the target for the first 128 frames of
   the animation and then chooses its next action.

   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_TrackingAttackF2(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->unkC42 == 2) {
            s32 diff = AlphaHunter_GetTurnToTarget(a, a->target);

            a->timer2 = diff + a->rot[1];
        } else {
            a->timer2 = a->unkBF4 + a->rot[1];
        }
        AlphaHunter_ChangeMotionF2(a, 0x14);
        a->contactFlags &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 154.0f)) {
            if (dist <= 172.0f &&
                Enemy_TurnYawLimited(&a->actor, a->timer2 - a->rot[1], 0xC00) != 0) {
                a->act[2]++; /* on to the next piece */
            }
        }
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            AlphaHunter_ChangeAction(a, 1, 2); /* to AlphaHunter_StandAndAimF2 */
        }
        return;
    }
}

/* Action 2, step 3: the attack the alpha hunter picks at 150 game units at a target with nothing in its hands. It
   swings (animation 0x15), turning toward its target during animation frames 28 to 68. The swing leaves it turned
   further round: at the end it is turned on by 0x5000 (0x5000, about 112 degrees; 0x10000 is a full turn) to match,
   and it chooses its next action.

   Pieces: as AlphaHunter_AttackWeakTargetF2, except the end.

   Where it sits: action 2 (AlphaHunter_RunAttackActionF2), step 3.
   Runs every frame of that attack; you see the hunter swing and end turned further round. Name: worked out from what
   it does (the pick for a target with nothing in its hands).

   How the games differ: File 1's copy turns first, then swings.

   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_AttackUnarmedTarget(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->unkC42 == 2) {
            s32 diff = AlphaHunter_GetTurnToTarget(a, a->target);

            a->timer2 = diff + a->rot[1];
        } else {
            a->timer2 = a->unkBF4 + a->rot[1];
        }
        AlphaHunter_ChangeMotionF2(a, 0x15);
        a->contactFlags &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 28.0f)) {
            if (dist <= 68.0f &&
                Enemy_TurnYawLimited(&a->actor, a->timer2 - a->rot[1], 0xC00) != 0) {
                a->act[2]++; /* on to the next piece */
            }
        }
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            AlphaHunter_ChangeMotionNoBlendF2(a, 0);
            a->rot[1] += 0x5000;
            AlphaHunter_ChooseNextAction(a);
        }
        return;
    }
}

/* Action 2, step 5: the alpha hunter's usual close attack (a target within 100 game units with more than a quarter of
   its health; also 2 times in 4 at 150 game units at a target holding something). It swings (animation 0x1F), turning
   toward its target during animation frames 20 to 36, then stands and aims (action 1 step 2,
   AlphaHunter_StandAndAimF2).

   Pieces: as AlphaHunter_AttackWeakTargetF2.

   Where it sits: action 2 (AlphaHunter_RunAttackActionF2), step 5.
   Runs every frame of that attack; you see the hunter swing at you up close. Name: worked out from what it does (the
   usual pick within 100 game units).

   How the games differ: File 1's copy turns first, then swings.

   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_CloseAttack(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->unkC42 == 2) {
            s32 diff = AlphaHunter_GetTurnToTarget(a, a->target);

            a->timer2 = diff + a->rot[1];
        } else {
            a->timer2 = a->unkBF4 + a->rot[1];
        }
        AlphaHunter_ChangeMotionF2(a, 0x1F);
        a->contactFlags &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 20.0f)) {
            if (dist <= 36.0f &&
                Enemy_TurnYawLimited(&a->actor, a->timer2 - a->rot[1], 0xC00) != 0) {
                a->act[2]++; /* on to the next piece */
            }
        }
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            AlphaHunter_ChangeAction(a, 1, 2); /* to AlphaHunter_StandAndAimF2 */
        }
        return;
    }
}

/* Marks its enemy set as hit, clears the state byte and runs the current step.
   Runs every frame it is in action 3.
   Steps (gAlphaHunterHurtStepsF2): 0 AlphaHunter_FlinchF2, 1 AlphaHunter_StaggerFromHit, 2
   AlphaHunter_KnockBackStepF2, 3 AlphaHunter_HopFromHit, 4 AlphaHunter_FallAfterHit, 5 AlphaHunter_KnockedDownF2, 6
   AlphaHunter_StepFallAndLie, 7 func_005ED090, 8 AlphaHunter_RecoilThenRecoverOrDie, 9 AlphaHunter_ResumeChaseF2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_RunHurtActionF2(ActorD *a) {
    gEnemySets[a->set].dead |= 0x10;
    a->unkC4A = 0;
    gAlphaHunterHurtStepsF2[a->act[1]](a);
}

/* Plays motion 9 when a flag is set, else one of motions 6 to 8 at random; when it ends, picks the next action, or
   idles or roams when it has no target.
   Runs every frame it is in action 3 (AlphaHunter_RunHurtActionF2), step 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_FlinchF2(ActorD *a) {
    s32 motion;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->unkB37 != 0) {
            motion = 9;
        } else {
            motion = random_number(1) % 3 + 6;
        }
        AlphaHunter_ChangeMotionF2(a, motion);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            if (Enemy_PickTarget(a, 0xFA) != 0) {
                AlphaHunter_ChooseNextAction(a);
            } else {
                AlphaHunter_StartIdleOrRoam(a);
            }
        }
        break;
    }
}

/* Step handler: step 0 starts motion 0x1D; step 1 does a per-frame check after frame 100 while its aiming is on and
   starts motion 0x22 when the animation ends; step 2 plays it out and goes to action 4 step 4
   (AlphaHunter_FadeOutAndRelocate) when its set is set to keep it dead and step 2 otherwise.
   Runs every frame it is in action 3 (AlphaHunter_RunHurtActionF2), step 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_KnockedDownF2(ActorD *a) {
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotionF2(a, 0x1D);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            AlphaHunter_ChangeMotionF2(a, 0x22);
            break;
        }
        if (a->floorKind == 1 && !(a->unk1E4 <= 100.0f)) {
            AlphaHunter_LeanWithFloor(a, 1, 0);
        }
        break;
    case 2:
        a->moveFlags = 4;
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            if (gEnemySets[a->set].respawn == 1) {
                AlphaHunter_ChangeAction(a, 4, 4); /* to AlphaHunter_FadeOutAndRelocate */
                break;
            }
            AlphaHunter_ChangeAction(a, 4, 2); /* to AlphaHunter_LieDownPosture1F2 */
        }
        break;
    }
}

/* Lying step with posture 2: step 0 plays motion 0xF; step 1 holds it until the enemy set's timer reads 0xFF, then
   refills its health from the set's maximum and goes to action 4 step 1 (AlphaHunter_GetUpPosture2F2); step 3 plays
   motion 0xF again.
   Runs every frame it is in action 4 (AlphaHunter_RunDownActionF2), step 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_LieDownPosture2F2(ActorD *a) {
    a->unkCB0 |= 1;
    a->moveFlags = 4;
    if (a->hp <= 0) {
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkBB8.byte[3] = 2;
        if (a->timer0 == 0) {
            AlphaHunter_ChangeMotionF2(a, 0xF);
        } else {
            AlphaHunter_ChangeMotionNoBlendF2(a, 0xF);
        }
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySetTimer[a->set] == 0xFF) {
            gEnemySets[a->set].dead = 0;
            a->hp = gEnemySets[a->set].maxHp;
            gEnemySets[a->set].hp = gEnemySets[a->set].maxHp;
            AlphaHunter_ChangeAction(a, 4, 1); /* to AlphaHunter_GetUpPosture2F2 */
        }
        break;
    case 3:
        a->act[2] = 1;
        AlphaHunter_ChangeMotionF2(a, 0xF);
        a->unkBB8.byte[3] = 2;
        AlphaHunter_LeanWithFloor(a, 0, 1);
        a->floorKind = 1;
        break;
    }
}

/* Step handler: step 0 sets its posture to 2, switches off its set's timer in gEnemySetTimer and starts motion 0xF,
   then 0x10 over it; step 1 returns to action 1 when the animation ends. While its aiming is on it also runs
   AlphaHunter_EaseAimBack after frame 56.
   Runs every frame it is in action 4 (AlphaHunter_RunDownActionF2), step 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_GetUpPosture2F2(ActorD *a) {
    a->unkCB0 |= 1;
    a->moveFlags = 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkBB8.byte[3] = 2;
        gEnemySetTimer[a->set] = 0xFF;
        a->unkC4C = 0;
        if (a->timer0 == 0) {
            AlphaHunter_ChangeMotionF2(a, 0xF);
        } else {
            AlphaHunter_ChangeMotionNoBlendF2(a, 0xF);
        }
        AlphaHunter_ChangeMotionF2(a, 0x10);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->unkBB8.byte[3] = 0;
            AlphaHunter_ChangeAction(a, 1, 0); /* to AlphaHunter_IdleF2 */
            break;
        }
        if (a->floorKind == 1 && !(a->unk1E4 <= 56.0f)) {
            AlphaHunter_EaseAimBack(a);
        }
        break;
    }
}

/* Lying step with posture 1: step 0 plays motion 0xE; step 1 holds it until the enemy set's timer reads 0xFF, then
   refills its health from the set's maximum and goes to action 4 step 3 (AlphaHunter_GetUpPosture1F2); step 3 plays
   motion 0xE again.
   Runs every frame it is in action 4 (AlphaHunter_RunDownActionF2), step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_LieDownPosture1F2(ActorD *a) {
    a->unkCB0 |= 1;
    a->moveFlags = 4;
    if (a->hp <= 0) {
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkBB8.byte[3] = 1;
        if (a->timer0 == 0) {
            AlphaHunter_ChangeMotionF2(a, 0xE);
        } else {
            AlphaHunter_ChangeMotionNoBlendF2(a, 0xE);
        }
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySetTimer[a->set] == 0xFF) {
            gEnemySets[a->set].dead = 0;
            a->hp = gEnemySets[a->set].maxHp;
            gEnemySets[a->set].hp = gEnemySets[a->set].maxHp;
            AlphaHunter_ChangeAction(a, 4, 3); /* to AlphaHunter_GetUpPosture1F2 */
        }
        break;
    case 3:
        a->act[2] = 1;
        AlphaHunter_ChangeMotionF2(a, 0xE);
        a->unkBB8.byte[3] = 1;
        AlphaHunter_LeanWithFloor(a, 1, 1);
        a->floorKind = 1;
        break;
    }
}

/* The same step handler with posture 1 and motions 0xE and 0x11.
   Runs every frame it is in action 4 (AlphaHunter_RunDownActionF2), step 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_GetUpPosture1F2(ActorD *a) {
    a->unkCB0 |= 1;
    a->moveFlags = 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkBB8.byte[3] = 1;
        gEnemySetTimer[a->set] = 0xFF;
        a->unkC4C = 0;
        if (a->timer0 == 0) {
            AlphaHunter_ChangeMotionF2(a, 0xE);
        } else {
            AlphaHunter_ChangeMotionNoBlendF2(a, 0xE);
        }
        AlphaHunter_ChangeMotionF2(a, 0x11);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->unkBB8.byte[3] = 0;
            AlphaHunter_ChangeAction(a, 1, 0); /* to AlphaHunter_IdleF2 */
            break;
        }
        if (a->floorKind == 1 && !(a->unk1E4 <= 56.0f)) {
            AlphaHunter_EaseAimBack(a);
        }
        break;
    }
}

/* Action 4, step 4. Dead: lies still, fades out and is hidden. Once its set's timer is off and there is a place for
   it to come back, it goes there with full health and starts action 10.
   File 2 starts the motion with no blend (straight into the new pose) while timer0 runs.
   Runs every frame it is in action 4 (AlphaHunter_RunDownActionF2), step 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_FadeOutAndRelocate(Thing *t) {
    RelocRecord *record;
    u8 level;
    s32 frames;

    t->moveFlags = 4;
    t->enemyFlags |= 0x209;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 0x14;
        Enemy_ForgetTargets(t);
#ifdef VERSION_F2
        /* File 2 starts the motion with no blend (straight into the new pose) while timer0 runs. */
        if (t->posture == 1) {
            if (t->timer0 == 0) {
                AlphaHunter_ChangeMotionF2(t, 0xE);
            } else {
                AlphaHunter_ChangeMotionNoBlendF2(t, 0xE);
            }
        } else if (t->timer0 == 0) {
            AlphaHunter_ChangeMotionF2(t, 0xF);
        } else {
            AlphaHunter_ChangeMotionNoBlendF2(t, 0xF);
        }
#else
        if (t->posture == 1) {
            AlphaHunter_ChangeMotionF2(t, 0xE);
        } else {
            AlphaHunter_ChangeMotionF2(t, 0xF);
        }
#endif
        break;
    case 1:
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            t->act[2]++; /* on to the next piece */
        }
        Actor_AdvanceMotionTracks((ActorD *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
            t->color[0] = 0xFF;
        } else {
            t->color[0] -= 8;
        }
        level = t->color[0];
        t->color[3] = t->color[1] = t->color[2] = level;
        Actor_AdvanceMotionTracks((ActorD *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 3:
        t->moveFlags |= 1; /* for this frame: walls do not stop it */
        t->visible = 0; /* not drawn */
        if (gEnemySetTimer[t->set] == 0xFF) {
            record = (RelocRecord *)Epp_LookUpRespawnPoint(t->room,
                gWorldState.roomVariant[t->room], t->params[9]);
            if (record != NULL) {
                gEnemySets[t->set].dead = 0;
                gEnemySets[t->set].unk43[0] = record->unk1;
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
                t->hp = t->maxHp;
                t->noFloor = 1; /* it is not put on the floor */
                AlphaHunter_ChangeAction((ActorD *)t, 0xA, record->state);
            }
        }
        break;
    }
}

/* Clears the state byte and runs the current step.
   Runs every frame it is in action 5.
   Steps (gAlphaHunterHiddenStepsF2): 0 AlphaHunter_HideF2, 1 AlphaHunter_HideF2, 2 AlphaHunter_AppearAfterDelay, 3
   AlphaHunter_WaitForEventFlag, 4 AlphaHunter_RiseAndDropIn, 5 AlphaHunter_StepJumpIn, 6
   AlphaHunter_WaitForSetThenIdle.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_RunHiddenActionF2(ActorD *a) {
    a->unkC4A = 0;
    gAlphaHunterHiddenStepsF2[a->act[1]](a);
}

/* Hides the actor and sets its flags.
   Runs every frame it is in action 5 (AlphaHunter_RunHiddenActionF2), steps 0 and 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_HideF2(ActorD *a) {
    a->visible = 0; /* not drawn */
    a->moveFlags = 0x1F;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkBBC.byte[1] = 1;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
}

void AlphaHunter_SendHiddenStep(ActorD *a, s32 flag);

/* Waiting action with four steps: starts motion 0x20, waits for the flag of its enemy set, counts down the set's delay
   in seconds, then plays out the animation and chooses an idle or roam state.
   Runs every frame it is in action 5 (AlphaHunter_RunHiddenActionF2), step 6.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_WaitForSetThenIdle(ActorD *a) {
    s16 steps;

    a->moveFlags = 5;
    a->unkBBC.byte[1] = 1;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 1; /* drawn */
        a->unkC9E = 1;
        AlphaHunter_ChangeMotionF2(a, 0x20);
        break;
    case 1:
        a->unkC9E = 1;
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            steps = gEnemySets[a->set].startDelay;
            a->timer1 = steps * 60 / gFrameStep;
            AlphaHunter_SendHiddenStep(a, 1);
        }
        Actor_AdvanceMotionTracks(a, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        a->unkC9E = 1;
        if (--a->timer1 <= 0) {
            a->act[2]++; /* on to the next piece */
        }
        Actor_AdvanceMotionTracks(a, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 3:
        a->unkCB0 &= ~8;
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->unkBBC.byte[1] = 0;
            AlphaHunter_StartIdleOrRoam(a);
        }
        break;
    }
}

/* Action 10 (reset): clears the actor's state byte (what it records is unknown, see unknowns.tsv) and runs the current
   step.
   Runs every frame it is in action 10.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_RunResetActionF2(ActorD *a) {
    a->unkC4A = 0;
    jtbl_249B48[a->act[1]](a);
}

/* One-shot entry state: hides the actor, copies three bytes of its enemy set into its own fields, restarts its motion,
   looks up its route node and switches to action 7 step 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_ResetStep(ActorD *a) {
    s32 off;

    a->moveFlags = 5;
    a->unkBBC.byte[1] = 1;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkBB8.byte[3] = 0;
        a->visible = 0; /* not drawn */
        gEnemySets[a->set].unk23[1] = gEnemySets[a->set].unk43[0];
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the members of
           gEnemySets (unk3B[3], unk41) give one different instruction here. */
        off = a->set * 0x60;
        *(s16 *)&D_0071A06E[off] = gEnemySetsStartDelay[off] % 8;
        AlphaHunter_ChangeMotionNoBlendF2(a, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        a->unkC48 = 0;
        Nav_GetNodePos((u8 *)a->unkC60, flGetHierarchySI(a->pos, -1));
        Enemy_SendChangedMessage(a, 0x1E);
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->act[0] = 7;
        a->act[1] = 3;
        a->act[2] = 0;
        a->act[3] = 0;
        break;
    }
}

/* Starts motion `motion` with a 10 frame blend (none when going from action 5 step 5 to motion 4) unless it is already
   the actor's motion, in which case it only advances the animation tracks.
   Called only from code still in assembly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_SetMotion(ActorD *a, s32 motion, f32 start) {
    f32 blend = 10.0f;

    if (a->motion != motion) {
        if (a->act[0] == ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION_F2 && a->act[1] == 5 && motion == 4) {
            blend = 0.0f;
        }
        Enemy_StartMotionLayers(a, motion, start, blend);
        return;
    }
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
}
