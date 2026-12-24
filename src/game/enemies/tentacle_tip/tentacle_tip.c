/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip.c */
/* Severed tentacle tip (type 55).
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] the sub-step, where in the step it is:
 *
 *   action 1  moving     steps 0 to 2 idle, 3 waits with a target, 4 and 5 crawl to it, 6 turns to it, 7 and 8 go
 *                        for a pickup
 *   action 2  attacking
 *   action 4  dying      step 3 fades it out
 *   action 5  hidden, or coming back: step 4 waits for its enemy set, 6 for a target, 8 for its respawn point */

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


f32 Enemy_GetScale(Thing *t);
void Variant_KeepOrPickMotion(Thing *t, s32 motion, f32 start);
void TentacleTip_ChooseAction(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void TentacleTip_StartActionSavingOld(Thing *t, s32 act, s32 step);
void TentacleTip_PickStepVariant(Thing *t);

/* Action 1: keeps track of the players, looks for a target in steps 3 to 6, makes sure it is visible at full size
   when a step starts, runs the function of its current step and looks for a pickup to go for.
   File 1 only. */
void TentacleTip_RunMoveAction(Thing *t) {
    f32 s;

    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 4);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        TentacleTip_PickTarget(t);
    }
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
    D_006D8100[t->act[1]](t);
    TentacleTip_LookForItem(t);
}

/* NOT USED BY FILE 2: its own is in game/enemies/tentacle_tip/tentacle_tip_wait_step_f2.c. */
/* Stays in motion 0 until its wait runs out, then picks what to do about its target.
   File 1 only. */
void TentacleTip_WaitStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (--t->timer1 < 0) {
            TentacleTip_ChooseAction(t);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 2, the attack: makes sure it is visible at full size when a step starts and runs the function of its current
   step.
   Both games. */
void TentacleTip_RunAttackAction(Thing *t) {
    f32 s;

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
    D_0023A938[t->act[1]](t);
}

/* Action 4, dying: as action 2, with byte 0x32 set to 0xFF.
   Both games. */
void dispatch_variant_f_terminal_action_four(Thing *t) {
    f32 s;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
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
    D_006D8130[t->act[1]](t);
}

/* Action 5, hidden or coming back: as action 2, with byte 0x32 at 0xFF and flag 0x100 set, and without
   making itself visible.
   Both games. */
void dispatch_variant_f_persistent_hidden(Thing *t) {
    f32 s;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x100;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        s = Enemy_GetScale(t);
        t->scale[2] = s;
        t->scale[1] = s;
        t->scale[0] = s;
    }
    D_006D8150[t->act[1]](t);
}

/* Stays hidden until its target is within 200, then starts action 5, step 7 and tells the others.
   File 1 only. */
void TentacleTip_WaitHiddenForTarget(Thing *t) {
    t->moveFlags |= 1; /* for this frame: walls do not stop it */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        break;
    case 1:
        if (t->target != NULL && t->targetDist < 200.0f) {
            t->unkC2B = 8;
            gEnemySets[t->set].hiddenStep = 8;
            Enemy_SendChangedMessage(t, 0x32);
            TentacleTip_StartActionSavingOld(t, 5, 7);
        }
        break;
    }
}

/* Hides it and sets the flags that take it out of play.
   Both games. */
void TentacleTip_Hide(Thing *t) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, its animation moves it unscaled,
       flag 0x10 (not known yet) */
    t->moveFlags |= 0x1F;
    t->noFloor = 1; /* it is not put on the floor */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->visible = 0; /* not drawn */
    if (t->act[2] == 0) {
        t->act[2]++; /* on to the next piece */
    }
}

/* Picks act[3], the variant of the step: at random for action 1 step 2, or bytes 0xD0C and 0xD0D packed into one for
   action 2 step 1.
   Both games. */
void TentacleTip_PickStepVariant(Thing *t) {
    u16 r;

    if (t->act[0] == 1 && t->act[1] == 2) {
        r = random_number(1);
        t->act[3] = r & 1;
    } else if (t->act[0] == TENTACLE_TIP_ACT_RUN_ATTACK_ACTION && t->act[1] == 1) {
        t->act[3] = ((FIELD(t, u8, VER(0xD0C, 0xD24)) & 0xF) << 4) | (FIELD(t, u8, VER(0xD0D, 0xD25)) & 0xF);
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/motion_set9_and_room_records_f2.c. */
/* Sets how long the step it is starting waits: at random for actions 1 and 2, by the difficulty for action 5 step 8;
   then picks the step's variant.
   File 1 only. */
void TentacleTip_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
        case 4:
            t->timer1 = (random_number(1) % 300 + 300) / gFrameStep;
            break;
        case 2:
        case 6:
            t->timer1 = (random_number(1) % 60 + 30) / gFrameStep;
            break;
        case 3:
            t->timer1 = (random_number(1) % 60 + 60) / gFrameStep;
            break;
        case 5:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            break;
        case 7:
        case 8:
            t->timer1 = (random_number(1) % 60) / gFrameStep;
            break;
        }
        break;
    case TENTACLE_TIP_ACT_RUN_ATTACK_ACTION:
        if (t->act[1] == 0) {
            t->timer1 = random_number(1) % 100 + 100;
        }
        break;
    case 5:
        if (t->act[1] == 8) {
            t->timer1 = Enemy_RollWaitByDifficulty(
                t, t->unkC2A);
        }
        break;
    }
    TentacleTip_PickStepVariant(t);
}
