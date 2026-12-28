/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip.c */
/* The tentacle tip (enemy type 55): the cut-off end of a tentacle that crawls on its own. This file runs four of its
   actions each frame, and holds its hiding steps and the timers each new step starts with.

   Each enemy keeps where it is in three numbers: act[0] is its action, act[1] the step inside that action, act[2] the
   piece of that step (each step does its work over several frames, one piece at a time).
     action 1  moving     steps 0 to 2 idle, 3 waits with a target, 4 and 5 crawl to it, 6 turns to it, 7 and 8 go
                          for an item lying on the floor
     action 2  attacking
     action 4  dying      step 3 fades it out
     action 5  hidden, or coming back: step 4 waits for an item, 6 waits for a target, 8 brings it back

    When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece. The
   game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by gFrameStep (2
   in play), that number is in sixtieths of a second. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "gamma_hunter.h"
#include "regis_licker.h"
#include "game_enemies_tentacle_tip_decls.h"
#include "enums/act_tentacle_tip.h"


/* Functions from other files that this file calls. */
f32 Enemy_GetScale(Thing *t);
void Variant_KeepOrPickMotion(Thing *t, s32 motion, f32 start);
void TentacleTip_ChooseAction(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void TentacleTip_StartActionSavingOld(Thing *t, s32 act, s32 step);
void TentacleTip_PickStepVariant(Thing *t);

/* Action 1, moving: what the tentacle tip does each frame while it crawls about.

   Runs every frame while it is in action 1 (act[0] is 1), from the action table (step_tables_f1.c); you see it idle,
   turn and crawl. In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 runs Enemy_StepWithInterest4 for action 1 instead (step_tables_f2.c).

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_RunMoveAction(Thing *t) {
    f32 s;

    /* Keep track of how interested it is in each player: how far it sees (sightRange), how wide its view is
       (sightAngle), and how near someone must be to be sensed outside the view (unkBD0, a second range copied
       from its enemy set). */
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 4);
    /* In steps 3 to 6 (it already has a target) it checks which player to go for. */
    if (t->act[1] >= 3 && t->act[1] < 7) {
        TentacleTip_PickTarget(t);
    }
    /* At the start of a step: show it, at its normal colour and its full size. */
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        s = Enemy_GetScale(t);
        t->scale[2] = s;
        t->scale[1] = s;
        t->scale[0] = s;
    }
    /* Run the current step's function, from the table of move steps (D_006D8100, in step_tables_f1.c). */
    D_006D8100[t->act[1]](t);
    TentacleTip_LookForItem(t); /* then see whether an item on the floor is worth going for */
}

/* NOT USED BY FILE 2: its own is in game/enemies/tentacle_tip/tentacle_tip_wait_step_f2.c. */
/* Action 1, step 3: the tentacle tip stays still (animation 0) until its wait runs out, then chooses what to do about
   its target. The wait (timer1) is 1 to 2 seconds, set by TentacleTip_SetStepTimers.

   Runs every frame it is in action 1, step 3; you see it sit still facing its target. In: t, the tentacle tip.
   Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in tentacle_tip_wait_step_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_WaitStep(Thing *t) {
    switch (t->act[2]) {
    /* Piece 0: start the standing animation. */
    case 0:
        t->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    /* Piece 1: count the wait down, one a frame; when it runs out, choose the next action. */
    case 1:
        if (--t->timer1 < 0) {
            TentacleTip_ChooseAction(t);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 2, attacking: show the tentacle tip at full size when a step starts, then run the current attack step: the
   leap (step 0) or clinging and biting (step 1).

   Runs every frame while it is in action 2, from the action table; you see it leap at and cling to a player. In: t,
   the tentacle tip. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_RunAttackAction(Thing *t) {
    f32 s;

    /* At the start of a step: show it, at its normal colour and its full size. */
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        s = Enemy_GetScale(t);
        t->scale[2] = s;
        t->scale[1] = s;
        t->scale[0] = s;
    }
    /* run the current step's function, from the table of attack steps (D_0023A938: TentacleTip_LeapAtTarget,
       TentacleTip_ClingAndBite) */
    D_0023A938[t->act[1]](t);
}

/* Action 4, dying: as action 2, but nothing can hit it any more. Runs the current dying step.

   Runs every frame while it is in action 4, from the action table; you see it die and fade away. In: t, the
   tentacle tip. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_RunDyingAction(Thing *t) {
    f32 s;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* At the start of a step: show it, at its normal colour and its full size. */
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        s = Enemy_GetScale(t);
        t->scale[2] = s;
        t->scale[1] = s;
        t->scale[0] = s;
    }
    /* run the current dying step, from the table of dying steps (D_006D8130, in the step_tables files) */
    D_006D8130[t->act[1]](t);
}

/* Action 5, hidden or coming back: as action 4, but it does not make itself visible (the step decides that).

   Runs every frame while it is in action 5, from the action table; while hidden you see nothing, then it drops in.
   In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_RunHiddenAction(Thing *t) {
    f32 s;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x100; /* enemy flag 0x100 on (what it does is not known yet) */
    /* At the start of a step: normal colour and full size (but still hidden). */
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        s = Enemy_GetScale(t);
        t->scale[2] = s;
        t->scale[1] = s;
        t->scale[0] = s;
    }
    /* run the current hidden step, from the table of hidden steps (D_006D8150, in the step_tables files) */
    D_006D8150[t->act[1]](t);
}

/* Action 5, step 6: the tentacle tip stays hidden until its target comes within 200 game units, then comes out
   (step 7) and tells the other players' machines.

   Runs every frame it is in action 5, step 6; you see nothing until a player comes close. In: t, the tentacle tip.
   Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_WaitHiddenForTarget(Thing *t) {
    t->moveFlags |= 1; /* for this frame: walls do not stop it */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    /* Piece 0: hide it. */
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        break;
    /* Piece 1: wait for a target close by. */
    case 1:
        if (t->target != NULL && t->targetDist < 200.0f) {
            /* Note the new hidden step for this enemy (unkC2B) and for its enemy set (step 7, written plus one as
               8), send the change (message 0x32: its hidden step) and start step 7, keeping the old action to go back
               to. */
            t->unkC2B = 8;
            gEnemySets[t->set].hiddenStep = 8;
            Enemy_SendChangedMessage(t, 0x32);
            TentacleTip_StartActionSavingOld(t, 5, 7);
        }
        break;
    }
}

/* Action 5, last step (step 10 in File 1, step 2 in File 2): the tentacle tip is out of play. It is not drawn and
   nothing touches it.

   Runs every frame it is in that step; you no longer see it. In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_Hide(Thing *t) {
    /* for this frame, five on/off move marks (0x1F): walls do not stop it, it keeps its floor, nothing can hit it,
       it moves as far as its animation does, and the 0x10 mark, whose use is not known yet */
    t->moveFlags |= 0x1F;
    t->noFloor = 1; /* it is not put on the floor */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->visible = 0; /* not drawn */
    if (t->act[2] == 0) {
        t->act[2]++; /* on to the next piece */
    }
}

/* Choose act[3], the spare number of the step that is starting. For action 1 step 2 (turning) it picks left or
   right at random. For action 2 step 1 (clinging) it packs the player it clings to (attachPlayer, 1 to 4) and the point
   on that player's body (attachNode, 0 to 9) into one number: the player times 16, plus the point.

   Runs as each step starts, from TentacleTip_SetStepTimers. In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_PickStepVariant(Thing *t) {
    u16 r;

    if (t->act[0] == 1 && t->act[1] == 2) {
        r = random_number(1); /* a random number from the game's random number maker */
        t->act[3] = r & 1; /* 0 or 1: which way to turn */
    } else if (t->act[0] == TENTACLE_TIP_ACT_RUN_ATTACK_ACTION && t->act[1] == 1) {
        /* attachPlayer (the byte at 0xD0C in File 1, 0xD24 in File 2) times 16, plus attachNode (the next byte) */
        t->act[3] = ((FIELD(t, u8, VER(0xD0C, 0xD24)) & 0xF) << 4) | (FIELD(t, u8, VER(0xD0D, 0xD25)) & 0xF);
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/motion_set9_and_room_records_f2.c. */
/* Set how long the step that is starting lasts (timer1, in frames), then choose its variant. Most waits are random; the
   ones in action 1 are in frames at 60 a second, divided by gFrameStep (how many 60ths of a second a frame of game time
   takes) so they last as long whatever the frame rate.

     Runs as each step starts, from TentacleTip_StartActionSavingOld, TentacleTip_ChooseAction,
   Enemy_StartRandomAction1Step, TentacleTip_Init and TentacleTip_Update. In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in motion_set9_and_room_records_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0; /* a second timer (the two bytes at unkC), cleared too */
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            /* Step 0 (idle): the standard random wait for enemies. */
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
        case 4:
            t->timer1 = (random_number(1) % 300 + 300) / gFrameStep; /* crawl or idle: 5 to 10 seconds */
            break;
        case 2:
        case 6:
            t->timer1 = (random_number(1) % 60 + 30) / gFrameStep; /* turn: half a second to a second and a half */
            break;
        case 3:
            t->timer1 = (random_number(1) % 60 + 60) / gFrameStep; /* wait: 1 to 2 seconds */
            break;
        case 5:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep; /* crawl the faster way: 2 to 5 seconds */
            break;
        case 7:
        case 8:
            t->timer1 = (random_number(1) % 60) / gFrameStep; /* items: up to 1 second */
            break;
        }
        break;
    case TENTACLE_TIP_ACT_RUN_ATTACK_ACTION:
        if (t->act[1] == 0) {
            /* the leap (step 0): 100 to 199 frames, 3.3 to 6.6 seconds (no divide by gFrameStep here). The leap
               reads it to set how far it stretches. */
            t->timer1 = random_number(1) % 100 + 100;
        }
        break;
    case 5:
        /* Step 8 (coming back): a wait set by the difficulty and by a number kept in the enemy (unkC2A; what it
           stands for is not known yet). */
        if (t->act[1] == 8) {
            t->timer1 = Enemy_RollWaitByDifficulty(
                t, t->unkC2A);
        }
        break;
    }
    TentacleTip_PickStepVariant(t);
}
