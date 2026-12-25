/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): File 2's own steps of its move, attack, hurt, down and hidden actions and
   its reset step. t->act[0] is its action, t->act[1] the step and t->act[2] where in the step it is. Actions: 1 move,
   2 attack, 3 hurt, 4 down, 5 hidden, 7 entrance, 10 reset.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count frames, 30 a second in play. A count written as 30 / gFrameStep or 60 / gFrameStep is a time in 60ths
   of a second turned into frames (gFrameStep is 2 at 30 frames a second): 30 / gFrameStep is half a second.
   Distances are game units.

   File 2's view of the hunter's record (ActorD) still names some of its values by place. The ones these steps use:
   unkBBC.byte[1] is noFloor (1: not put on the floor), unkBB8.byte[3] the posture it lies in, unkCB0 its enemyFlags
   (1: players' aim skips it, 0x200: partners ignore it), unk546 its move switches for the frame (1: walls do not stop
   it, 4: cannot be hit), unk32 its no-hit timer (0xFF: nothing can hit it), unkC4A a state byte whose use is not
   known yet.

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

/* Sets the alpha hunter up in File 2 as its room loads: shown at first, no motion yet, off the floor, players' aim and
   partners skip it, no route node yet. It gets the first entry of the game's table of shadows (D_0023AB1C) and of hit
   shapes (D_0023AB20), its body turn from the hunters' shared pose, its collision switches 0x20FFFF (which kinds of
   thing it bumps into; what each switch stands for is not known yet), bone 24 (0x18) as the bone others look at, and 13
   (0xD) in a byte whose use is not known yet; its aim is cleared and four bytes of the hunter's work record
   (gHunterWork, part of its own record) are set (0 at 0x10 and 0x24, 3 at 0x71, 12 at 0x83). Then one of four starts:
     - its enemy set is in another room: it hides (action 5, step 1)
     - its set is marked dead or down: it lies down (action 4, at the step its record gives, piece 3) with no health
     - it has an entrance to make (the record's entrance value is not 0): it hides at that hidden step, with its
       motion for that entrance, and its animation does not move it this frame
     - otherwise: it stands (motion 0), starts idling (action 1, step 0) on the floor, gets fresh step timers
       (AlphaHunter_SetStepTimers) and tells the other players' machines
   How the games differ: File 1's AlphaHunter_Init (hops.c) puts it on the floor at once, sets two fewer bytes of the
   work record, and lets a hidden hunter's animation move it.
   Runs every frame it is in action 0 (in practice once: every start moves it on to another action).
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

/* Action 1, step 1: the hunter walks its route. Each frame it is put on the floor (noFloor 0).

   Pieces:
     0  start motion 1 (walking) and pick a goal on its route
     1  keep the goal fresh and turn toward it; when its timer runs out, choose to idle or roam again. When it
        notices someone within 250 game units, start a reaction wait: a random number of frames from the hunter's row
        of the game's wait table (Enemy_RollWaitFrames)
     2  wait that out; then chase the target if it is still there, else back to piece 1
   It walks at its speed from the game's table of enemy speeds (gEnemySpeeds).
   Where it sits: action 1 (AlphaHunter_RunMoveActionF2), step 1.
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

/* Action 1, step 2: File 2's copy of AlphaHunter_StandAndAim. The hunter stands (motion 0) and aims its body at its
   target; once its short wait (timer0, frames) is over it tries to start an attack each frame
   (AlphaHunter_TryStartAttackF2), and when its timer runs out it picks its next action. Each frame it is put on the
   floor (noFloor 0).
   Where it sits: action 1 (AlphaHunter_RunMoveActionF2), step 2.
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

/* Action 1, step 3. Closes in on its target, with motion 1 (walking) from more than 200 game units away and motion 2
   nearer; it does not change between them in the first half second. Each frame, once its short wait is over, it
   tries to start an attack (AlphaHunter_TryStartAttackF2); it drips blood as it goes. Goes to step 0 when it loses
   the target and to step 4 (the approach) when its timer runs out.
   How the games differ: File 2 also puts it on the floor each frame (noFloor 0), and turns toward its goal only while
   in motion 1. The VERSION_F2 lines mark that; in this File 2-only file they always build.
   Where it sits: action 1 (AlphaHunter_RunMoveActionF2), step 3.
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
        /* A half-second lock on changing motion (timer2), and a marker of which motion it is in: 1 near (motion 2), 0
           far (motion 1). The marker is kept in the value the struct calls spin[0]; here it is not a spin. */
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
        AlphaHunter_TurnTowardPoint(t, (f32 *)t->unkC44, 0x200); /* toward its chase goal (kept at 0xC44) */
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

/* Action 2 (attack), File 2: sets a state byte of the hunter to 1 (what reads it is not known yet) and runs the
   current attack step, so the player sees it swing, slash or pounce.
   Runs every frame it is in action 2.
   Steps (gAlphaHunterAttackStepsF2): 0 AlphaHunter_AttackWeakTargetF2, 1 AlphaHunter_MidRangeAttack, 2
   AlphaHunter_TrackingAttackF2, 3 AlphaHunter_AttackUnarmedTarget, 4 the turn and pounce (not in C yet, its code is
   at 0x005EBF50), 5 AlphaHunter_CloseAttack.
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
     0  note the heading to turn to: measured to the target afresh when the target is of kind 2 (the hunter's
        target-kind byte, 0xC42: 0 a player, 1 an NPC, 2 another kind), else from the angle to the target it already
        keeps. Start the swing. Its "left out of hits and collision" switch
        (value 1 of its contactFlags byte) goes off, so it takes part in them again
     1  between frames 6 and 15 of the swing turn toward that heading, up to 0xC00 (about 17 degrees) a frame. Piece 2
        then also runs in the same frame (the code runs straight on into it)
     2  when the swing ends, switch "left out of hits and collision" back on and stand and aim

   Where it sits: action 2 (AlphaHunter_RunAttackActionF2), step 0.
   Runs every frame of that attack; you see the hunter swing at you.

   How the games differ: File 1's AlphaHunter_AttackWeakTarget turns (with a half-turn first when the target is far
   behind) before it swings.

   Name: worked out from what it does (the pick for a weak target close by).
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
   in 4). It swings (animation 0x13, the mid-range swing), turning toward its target during frames 8 to 22 of the
   swing, then stands and aims (action 1 step 2, AlphaHunter_StandAndAimF2).

   Pieces:
     0  note the heading to turn to (measured afresh when the target is of kind 2, neither a player nor an NPC, else
        from the angle it keeps); start the swing; it takes part in hits and collision again (contactFlags loses its
        value 1)
     1  between frames 8 and 22 turn toward that heading, up to 0xC00 (about 17 degrees) a frame; piece 2 then also
        runs in the same frame
     2  when the swing ends, leave hits and collision out again and stand and aim

   Where it sits: action 2 (AlphaHunter_RunAttackActionF2), step 1.
   Runs every frame of that attack; you see the hunter turn to you and swing.

   How the games differ: File 1's copy turns first, then swings, then chooses its next action.

   Name: worked out from what it does (one of the 150-unit picks).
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
   swings (animation 0x14), turning toward its target during frames 154 to 172 of the swing (about 5.1 to 5.7 seconds
   in, at 30 frames a second), then stands and aims (action 1, step 2).

   Pieces:
     0  note the heading to turn to (measured afresh when the target is of kind 2, neither a player nor an NPC, else
        from the angle it keeps); start the swing; it takes part in hits and collision again (contactFlags loses its
        value 1)
     1  between frames 154 and 172 turn toward that heading, up to 0xC00 (about 17 degrees) a frame; piece 2 then also
        runs in the same frame
     2  when the swing ends, leave hits and collision out again and stand and aim

   Where it sits: action 2 (AlphaHunter_RunAttackActionF2), step 2.
   Runs every frame of that attack; you see the hunter swing while it turns to you.
   Name: worked out from what it does (the File 1 copy turns to follow the target).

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
   swings (animation 0x15), turning toward its target during frames 28 to 68 of the swing.

   Pieces:
     0  note the heading to turn to (measured afresh when the target is of kind 2, neither a player nor an NPC, else
        from the angle it keeps); start the swing; it takes part in hits and collision again (contactFlags loses its
        value 1)
     1  between frames 28 and 68 turn toward that heading, up to 0xC00 (about 17 degrees) a frame; piece 2 then also
        runs in the same frame
     2  when the swing ends, leave hits and collision out again and stand (motion 0, no blend). The swing leaves it
        turned further round, so it is turned on by 0x5000 (about 112 degrees; 0x10000 is a full turn) to match; then
        it chooses its next action

   Where it sits: action 2 (AlphaHunter_RunAttackActionF2), step 3.
   Runs every frame of that attack; you see the hunter swing and end turned further round.

   How the games differ: File 1's copy turns first, then swings.

   Name: worked out from what it does (the pick for a target with nothing in its hands).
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
   its health; also 2 times in 4 at 150 game units at a target holding something). It swings (animation 0x1F, the
   close swing), turning toward its target during frames 20 to 36 of the swing, then stands and aims (action 1 step 2,
   AlphaHunter_StandAndAimF2).

   Pieces:
     0  note the heading to turn to (measured afresh when the target is of kind 2, neither a player nor an NPC, else
        from the angle it keeps); start the swing; it takes part in hits and collision again (contactFlags loses its
        value 1)
     1  between frames 20 and 36 turn toward that heading, up to 0xC00 (about 17 degrees) a frame; piece 2 then also
        runs in the same frame
     2  when the swing ends, leave hits and collision out again and stand and aim

   Where it sits: action 2 (AlphaHunter_RunAttackActionF2), step 5.
   Runs every frame of that attack; you see the hunter swing at you up close.

   How the games differ: File 1's copy turns first, then swings.

   Name: worked out from what it does (the usual pick within 100 game units).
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

/* Action 3, hurt, File 2: marks its enemy set as hurt (the set's "dead" byte gets its 0x10 part, which the game sets
   while the set's timer runs), clears the hunter's state byte (set to 1 while it attacks; what reads it is not known
   yet) and runs the current hurt step, so the player sees it flinch, stagger, hop or fall.
   Runs every frame it is in action 3.
   Steps (gAlphaHunterHurtStepsF2): 0 AlphaHunter_FlinchF2, 1 AlphaHunter_StaggerFromHit, 2 not in C yet (File 1's is
   AlphaHunter_RecoverFromHit), 3 AlphaHunter_HopFromHit, 4 AlphaHunter_FallAfterHit, 5
   AlphaHunter_KnockedDownF2, 6 and 7 not in C yet (File 1's are the fall after a strong hit and the hop then knocked
   down), 8 AlphaHunter_RecoilThenRecoverOrDie, 9 AlphaHunter_ResumeChaseF2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_RunHurtActionF2(ActorD *a) {
    gEnemySets[a->set].dead |= 0x10;
    a->unkC4A = 0;
    gAlphaHunterHurtStepsF2[a->act[1]](a);
}

/* Action 3, step 0: the hunter flinches from a hit. It plays motion 9 when the hit landed in the one special place the
   game marks (hitWhere, kept at 0xB37 of File 2's record; which body part that is is not known yet), else one of the
   flinch motions 6 to 8 at random; when it ends, it picks the next action for a target within 250 game units, or
   idles or roams when it has none.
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

/* Action 3, step 5: the hunter is knocked down. Players' aim and partners skip it throughout (enemyFlags 1 and
   0x200, kept at 0xCB0 of File 2's record).

   Pieces:
     0  start the fall (motion 0x1D)
     1  when it ends, start motion 0x22 (lying). Until then, after frame 100 of the fall, while the hunter's floorKind
        value is 1 (in File 2 a switch that keeps its extra joint turns; see AlphaHunter_ApplyAimTurns), call
        AlphaHunter_LeanWithFloor each frame
     2  nothing can hit it (move switch 4); when motion 0x22 ends: if its enemy set's respawn value is 1 ("fade out
        and come back later at one of the room's respawn points") it fades out to come back elsewhere (action 4, step
        4, AlphaHunter_FadeOutAndRelocate); otherwise it lies down in pose 1 (action 4, step 2)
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

/* Action 4, step 0: the hunter lies on the floor in pose 2. Players' aim skips it and nothing can hit it this frame
   (enemyFlags 1, move switch 4); with no health left nothing can hit it ever.

   Pieces:
     0  note pose 2 (the posture byte, at 0xBBB of File 2's record) and lie down (motion 0xF; straight into it, with no
        blend, when timer0 is not 0)
     1  hold the motion on its frame until its enemy set's wait timer stops (it reads 0xFF, "off"); then the set is no
        longer dead, its health and the set's are back to the set's maximum, and it gets up (action 4 step 1,
        AlphaHunter_GetUpPosture2F2)
     3  (another step sends it here) start motion 0xF again, note pose 2, call AlphaHunter_LeanWithFloor and
        set floorKind to 1 (in File 2 a switch that keeps its extra joint turns); then back to piece 1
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

/* Action 4, step 1: the hunter gets up from pose 2. Players' aim skips it and nothing can hit it this frame
   (enemyFlags 1, move switch 4).

   Pieces:
     0  note pose 2, switch its enemy set's wait timer off (0xFF), clear a value whose use is not known yet (0xC4C of
        File 2's record), start motion 0xF and then at once the getting-up motion 0x10 over it
     1  when the getting up ends, note it stands (posture 0) and go back to idling (action 1, step 0). Until then,
        after frame 56 of it, while floorKind is 1 (in File 2 a switch that keeps its extra joint turns), ease those
        turns back to straight (AlphaHunter_EaseAimBack)
   What the player sees: the hunter climbing back to its feet.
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

/* Action 4, step 2: the hunter lies on the floor in pose 1. Players' aim skips it and nothing can hit it this frame
   (enemyFlags 1, move switch 4); with no health left nothing can hit it ever.

   Pieces:
     0  note pose 1 (the posture byte, at 0xBBB of File 2's record) and lie down (motion 0xE; straight into it, with no
        blend, when timer0 is not 0)
     1  hold the motion on its frame until its enemy set's wait timer stops (it reads 0xFF, "off"); then the set is no
        longer dead, its health and the set's are back to the set's maximum, and it gets up (action 4 step 3,
        AlphaHunter_GetUpPosture1F2)
     3  (another step sends it here) start motion 0xE again, note pose 1, call AlphaHunter_LeanWithFloor and
        set floorKind to 1 (in File 2 a switch that keeps its extra joint turns); then back to piece 1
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

/* Action 4, step 3: the hunter gets up from pose 1. Players' aim skips it and nothing can hit it this frame
   (enemyFlags 1, move switch 4).

   Pieces:
     0  note pose 1, switch its enemy set's wait timer off (0xFF), clear a value whose use is not known yet (0xC4C of
        File 2's record), start motion 0xE and then at once the getting-up motion 0x11 over it
     1  when the getting up ends, note it stands (posture 0) and go back to idling (action 1, step 0). Until then,
        after frame 56 of it, while floorKind is 1 (in File 2 a switch that keeps its extra joint turns), ease those
        turns back to straight (AlphaHunter_EaseAimBack)
   What the player sees: the hunter climbing back to its feet.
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

/* Action 4, step 4. Dead: lies still for 20 frames (two thirds of a second), fades out (its colour drops by 8 of 255
   a frame, about a second) and is hidden. Once its enemy set's wait timer is off (it reads 0xFF) and the room has a
   respawn point for it, it goes there with full health and starts action 10 (reset), at the step the respawn point's
   record gives.
   How the games differ: File 2 starts the motion with no blend (straight into the new pose) while timer0 runs. The
   branch after "#else" below is File 1's form; in this File 2-only file it never builds.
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

/* Action 5, hidden, File 2: clears the hunter's state byte (set to 1 while it attacks; what reads it is not known
   yet) and runs the current hidden step; the hunter is out of sight until it appears.
   Runs every frame it is in action 5.
   Steps (gAlphaHunterHiddenStepsF2): 0 AlphaHunter_HideF2, 1 AlphaHunter_HideF2, 2 AlphaHunter_AppearAfterDelay, 3
   AlphaHunter_WaitForEventFlag, 4 AlphaHunter_RiseAndDropIn, 5 not in C yet (its code is at 0x005EE6E0), 6
   AlphaHunter_WaitForSetThenIdle.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_RunHiddenActionF2(ActorD *a) {
    a->unkC4A = 0;
    gAlphaHunterHiddenStepsF2[a->act[1]](a);
}

/* Action 5, steps 0 and 1: the alpha hunter is hidden: not drawn, not put on the floor (noFloor 1), and nothing can
   hit it. Its move switches for the frame are 0x1F (no wall collision 1, keep the floor 2, cannot be hit 4, its
   motion's move unscaled 8, and 0x10, not known yet); players' aim and partners skip it (enemyFlags 1 and 0x200), and
   it gets enemyFlags 8 (not known yet).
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

/* Action 5, step 6: the hunter waits in plain view, held on the first frame of motion 0x20, until its enemy set is
   let go (the set's "released" value), then the set's start delay in seconds; then it plays motion 0x20 through and
   chooses to idle or roam. While it waits, walls do not stop it, nothing can hit it, it is not put on the floor, its
   animation does not move it, and players' aim and partners skip it.

   Pieces:
     0  show it and start motion 0x20
     1  wait for the set to be let go; then start the delay and tell the other players' machines (with its nearest
        route point)
     2  count the delay down
     3  clear enemyFlags 8 (not known yet), play the motion out, then put it on the floor and choose to idle or roam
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
        a->unkC9E = 1; /* skipRootMotion (0xC9E): its animation does not move it this frame */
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

/* Action 10, reset, File 2: clears the hunter's state byte (set to 1 while it attacks; what reads it is not known yet)
   and runs the current step from its list of reset steps. Step 0, AlphaHunter_ResetStep, hides the hunter, puts two
   of its enemy set's values back to their start, and in the same frame sends it to come in again by a linked door
   (action 7, step 3).
   Runs every frame it is in action 10.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_RunResetActionF2(ActorD *a) {
    a->unkC4A = 0;
    jtbl_249B48[a->act[1]](a);
}

/* Action 10 (reset), step 0: gets the hunter ready to come into the room again. All in its first frame, it hides the
   hunter, notes it stands (posture 0), makes two copies inside its enemy set's own record (one of the set's values
   into another, and the set's start delay, kept to 0-7, into a third), restarts its motion (motion 0, no blend), finds
   its nearest route point, tells the other players' machines (event 0x1E), sets its colour to full (red, green,
   blue and opacity all 0xFF, kept at 0xCE4-0xCE7 of its record) and moves on to action 7, step 3
   (coming in by a linked door). Every frame it is here walls do not stop it, nothing can hit it, it is not put on the
   floor, and players' aim and partners skip it.
   Runs in the frame it is in action 10 (AlphaHunter_RunResetActionF2), step 0.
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
        /* Code note: the set's values are reached by working out their place in the set's record by hand; written as
           named members of gEnemySets, one step comes out different and it no longer rebuilds exactly. */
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

/* Starts motion `motion`, easing into it over 10 frames (a third of a second) from the motion before, unless it is
   already the hunter's motion, in which case it only moves the animation on by one frame. It snaps straight into it
   (no easing) when going to motion 4 from action 5, step 5. start is where in the motion to begin.
   No C code calls it; it is called only from game code not turned into C yet.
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
