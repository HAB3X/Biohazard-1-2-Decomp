/* BOTH GAMES | game > enemies > type 30 > enemy30_actions.c */
/* Enemy type 30 (probably the small creatures the G mutant lets loose: GMutant_MoveWaitingOne in g_mutant.c places
   waiting type 30 enemies): its move, attack, hurt and dying actions, the idle, walk and turn steps, the steps after a
   hit, and the timers each step starts with.

   act[0] is its action, act[1] the step inside that action, act[2] the piece of that step (each step does its work over
   several frames, one piece at a time). The tables of actions and steps are in step_tables_f1.c and step_tables_f2.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "effect.h"
#include "zone.h"
#include "options.h"
#include "task.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "gamma_hunter.h"
#include "game_enemies_type_30_decls.h"
#include "enums/act_type_30.h"

/* Data and functions from other files. */
extern EnemySet gEnemySets[];
void switch_motion_with_action_blend(Thing *t, s32 motion);
void Enemy30_GetUpOrDie(Thing *t);
f32 Enemy_GetScale(Thing *t);
s32 Enemy_PickTarget(Thing *t, s32 a);
void Enemy30_PickRandomStep(Thing *t);
void set_action_and_step_keeping_previous(Thing *t, s32 act, s32 step);
s32 S16_ClampAbs(s16 v, s16 lim);
extern u8 gFrameStep;
void Enemy30_PickActionDetail(Thing *t);

/* Action 1, moving: what enemy type 30 does each frame while it moves about. It keeps track of the players, looks for a
   target in steps 4 to 7, shows itself at full height as a step starts, and runs the current step.

   When the game runs it: once a frame while act[0] is 1. In: t, the enemy. Out: nothing.
   Runs every frame it is in action 1 in File 1, and action 1 in File 2.
   File 1: Steps (gEnemy30MoveSteps): 0 Enemy30_JumpIn, 1 Enemy30_Idle, 2 Enemy30_IdleTwoPart, 3 Enemy30_Roam, 4
   Enemy30_StandAndWait, 5 Enemy30_ApproachStep, 6 Enemy30_ChaseTurn, 7 Enemy30_TurnToTargetStep, 8
   Enemy30_GlideToSentPose. File 2: Steps (gEnemy30MoveSteps): 0 Enemy30_JumpIn, 1 Enemy30_Idle, 2 Enemy30_IdleTwoPart,
   3 Enemy30_Roam, 4 Enemy30_StandAndWait, 5 Enemy30_ApproachStep, 6 Enemy30_ChaseTurn, 7 Enemy30_TurnToTargetStep, 8
   Enemy30_GlideToSentPoseF2.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Enemy30_RunMoveAction(Thing *t) {
    /* Keep track of how interested it is in each player: how far it sees, how wide its view is, and how near someone
       must be to be sensed outside the view (unkBD0, a second range copied from its enemy set). The last number, 0xB,
       is passed on to Enemy_UpdatePlayerInterest (what it picks there has not been checked). */
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xB);
    if (t->act[1] >= 4 && t->act[1] < 8) {
        Enemy_PickTarget(t, 0xFA); /* a player it is 250 or more interested in becomes its target */
    }
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->scale[1] = Enemy_GetScale(t);
    }
    gEnemy30MoveSteps[t->act[1]](t);
}

/* Action 1, step 1: the enemy idles (animation 0) for a number of loops, then does something else at random. If it
   finds a target first, it chooses what to do about it.

   When the game runs it: once a frame in that step. In: t, the enemy; timer1 is the loops left. Out: nothing.
   Runs every frame it is in action 1 (Enemy30_RunMoveAction), step 1.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_Idle(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        /* each time the animation reports it went round and started over (it answers 2), one time fewer */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            s16 n = t->timer1 - 1;

            t->timer1 = n;
            if (n < 0) {
                Enemy30_PickRandomStep(t);
            }
        } else if (Enemy_PickTarget(t, 0xFA) != 0) {
            choose_approach_or_contact_step(t);
        }
        break;
    }
}

/* Action 1, step 2: the enemy idles another way (animation 1) for a number of loops, then plays animation 2 and does
   something else at random. If it finds a target first, it chooses what to do about it.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Runs every frame it is in action 1 (Enemy30_RunMoveAction), step 2.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_IdleTwoPart(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 1);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 < 0) {
                t->act[2]++; /* on to the next piece */
                switch_motion_with_action_blend(t, 2);
            }
        } else if (Enemy_PickTarget(t, 0xFA)) {
            choose_approach_or_contact_step(t);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) { /* when animation 2 ends */
            Enemy30_PickRandomStep(t);
        }
        break;
    }
}

/* Action 1, step 5: the enemy walks (animation 3) towards its target, turning as it goes, until its wait runs out or it
   is within 150 game units. Then it chooses again.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Runs every frame it is in action 1 (Enemy30_RunMoveAction), step 5.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_ApproachStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 3);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1: {
        s16 n = t->timer1 - 1;

        t->timer1 = n;
        if (n < 0) {
            choose_approach_or_contact_step(t);
        } else if (t->targetDist < 150.0f) {
            choose_approach_or_contact_step(t);
        } else {
            t->rot[1] = t->rot[1] + S16_ClampAbs(t->targetAngle, t->turnSpeed); /* turn, at most turnSpeed a frame */
        }
        /* at 1.2 times normal speed */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, kOnePointTwo); /* move the animation on by one frame */
        break;
    }
    }
}

/* Action 1, step 7: the enemy turns (animation 3) until it faces its target, within 0x800 (about 11 degrees) either
   side, or its wait runs out. Then it chooses again.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Runs every frame it is in action 1 (Enemy30_RunMoveAction), step 7.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_TurnToTargetStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 3);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1: {
        s16 n = t->timer1 - 1;

        t->timer1 = n;
        if (n < 0 || (t->targetAngle < 0x800 && t->targetAngle > -0x800)) {
            choose_approach_or_contact_step(t);
        } else {
            t->rot[1] = t->rot[1] + S16_ClampAbs(t->targetAngle, t->turnSpeed);
        }
        /* at 1.2 times normal speed */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, kOnePointTwo); /* move the animation on by one frame */
        break;
    }
    }
}

/* Action 2, attacking: shows the enemy at full height as a step starts and runs the current attack step.

   When the game runs it: once a frame while act[0] is 2. In: t, the enemy. Out: nothing.
   Runs every frame it is in action 2.
   Steps (gEnemy30AttackSteps): 0 Enemy30_LeapAtTarget, 1 Enemy30_HoldOn, 2 Enemy30_JumpAndLatch.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_Attack(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->scale[1] = Enemy_GetScale(t);
    }
    gEnemy30AttackSteps[t->act[1]](t);
}

/* Action 3, hurt: marks its enemy set as hurt (turns on the 0x10 mark of the set's `dead` number; which code reads
   that mark has not been checked), shows the enemy at full height as a step starts,
   and runs the current hurt step.

   When the game runs it: once a frame while act[0] is 3. In: t, the enemy. Out: nothing.
   Runs every frame it is in action 3.
   Steps (gEnemy30HurtSteps): 0 Enemy30_PlayHurtMotion, 1 Enemy30_Recoil, 2 Enemy30_FallOffTarget.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->scale[1] = Enemy_GetScale(t);
    }
    gEnemy30HurtSteps[t->act[1]](t);
}

/* Action 3, step 0: the enemy flinches. It plays one of its hurt animations (9 plus act[3]), then falls down if it is
   dead or worn down, or else chooses what to do about its target.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Runs every frame it is in action 3 (Enemy30_RunHurtAction), step 0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_PlayHurtMotion(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, t->act[3] + 9);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            select_action_4_by_hp_or_knockdown(t);
        }
        break;
    }
}

/* Action 3, step 1: the enemy is thrown back (animation 0xC), facing the one who hit it (partner). Then it falls: to
   lie and get up (action 4 step 0, Enemy30_LieDown) if alive, or to die (action 4 step 3, Enemy30_ShrinkAway).

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Runs every frame it is in action 3 (Enemy30_RunHurtAction), step 1.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_Recoil(Thing *t) {
    Thing *ref = (Enemy *)t->partner;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 0xC);
        if (ref != NULL) {
            t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)ref->kind);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                set_action_and_step_keeping_previous(t, 4, 0);
            } else {
                set_action_and_step_keeping_previous(t, 4, 3);
            }
        }
        break;
    }
}

/* Action 4, down and dying: shows the enemy at full height as a step starts and runs the current step.

   When the game runs it: once a frame while act[0] is 4. In: t, the enemy. Out: nothing.
   Runs every frame it is in action 4.
   Steps (gEnemy30DownSteps): 0 Enemy30_LieDown, 1 Enemy30_GetUp, 2 Enemy30_FallWithEffectsStep, 3 Enemy30_ShrinkAway, 4
   Enemy30_FallDown, 5 Enemy30_Recover, 6 Enemy30_FallOtherWayStep, 7 Enemy30_ShrinkAwayKeepHealth.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_Die(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->scale[1] = Enemy_GetScale(t);
    }
    gEnemy30DownSteps[t->act[1]](t);
}

/* Action 4, step 1: the enemy gets up (animation 0xF), turned half round, and goes back to standing and waiting (action
   1, step 4).

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Runs every frame it is in action 4 (Enemy30_Die), step 1.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_GetUp(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Piece 0: start getting up. Its set's timer is off (0xFF), it is no longer worn down, and its set is not dead.
           */
        switch_motion_with_action_blend(t, 0xF);
        t->rot[1] = t->rot[1] - 0x8000;
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            set_action_and_step_keeping_previous(t, 1, 4);
        }
        break;
    }
}

/* Action 4, step 4: the enemy falls down (animation 0x11), then lies and gets up or dies, by its health.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Runs every frame it is in action 4 (Enemy30_Die), step 4.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_FallDown(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 0x11);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy30_GetUpOrDie(t);
        }
        break;
    }
}

/* Action 4, step 5: the enemy gets up (animation 0x12) and chooses what to do about its target.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Runs every frame it is in action 4 (Enemy30_Die), step 5.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_Recover(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Piece 0: start getting up. Its set's timer is off (0xFF), it is no longer worn down, and its set is not dead.
           */
        switch_motion_with_action_blend(t, 0x12);
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            choose_approach_or_contact_step(t);
        }
        break;
    }
}

/* Set how long the step that is starting lasts (timer1, in frames), then choose its variant. The waits in action 1 are
   in frames at 60 a second, divided by gFrameStep (how many 60ths of a second a frame of game time takes), so they last
   as long whatever the frame rate.

   When the game runs it: as each step starts. In: t, the enemy. Out: nothing.
   Called by Enemy30_Init, Enemy30_PickRandomStep, Enemy30_Update and 3 others.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0; /* a second timer, cleared too */
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 1:
        case 2:
            t->timer1 = Enemy_RandomWaitFrames(); /* idle: the standard random wait for enemies */
            break;
        case 3:
        case 5:
        case 6:
            t->timer1 = (random_number(1) % 0xB4 + 0x78) / gFrameStep; /* roam and walk: 2 to 5 seconds */
            break;
        case 4:
            t->timer1 = (random_number(1) % 0x1E + 0x1E) / gFrameStep; /* stand and wait: half a second to a second */
            break;
        case 7:
            t->timer1 = (random_number(1) % 0x3C + 0x3C) / gFrameStep; /* turn: 1 to 2 seconds */
            break;
        }
        break;
    case TYPE_30_ACT_RUN_HURT_ACTION:
        if (t->act[1] == 0) {
            t->timer1 = random_number(1) % 3; /* flinch: which of three hurt animations */
        }
        break;
    }
    Enemy30_PickActionDetail(t);
}
