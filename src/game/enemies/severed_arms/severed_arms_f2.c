/* FILE 2 ONLY | game > enemies > severed arms > severed_arms_f2.c */
/* Pair of severed arms (type 59). */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"
#include "ctrl.h"
#include "object.h"
#include "script.h"
#include "options.h"
#include "thing.h"
#include "enemy_f2_steps.h"
#include "game_enemies_severed_arms_decls.h"
#include "enums/act_severed_arms.h"

void SeveredArms_StartAction(ActorF2 *a, s32 x, s32 y);
void SeveredArms_SetMotion();
s16 Enemy_RandomWaitFrames();

/* Runs the handler for the current phase of the action. In phases 2 to 4 it first drops to state 3 when the target has
   left state 0xB0 (byte 0x54B).
   File 2 only. */
void SeveredArms_HoldStep(ActorF2 *a) {
    ActorF2 *target = a->target;

    a->moveFlags = 0x2C;
    a->enemyFlags |= 0x2000;
    if (target->motionKind != 0xB0 && a->act[2] > 1 && a->act[2] < 5) {
        SeveredArms_StartAction(a, 3, 0);
        a->enemyFlags &= ~0x2000;
    }
    D_00740DD0[a->act[2]](a);
}

/* When the actor's target is in state 0xB0, moves the actor two action steps on with a 3 frame wait and starts its
   animation banks; otherwise counts down and, at zero, hands over and drops the actor's flag 0x2000.
   File 2 only. */
void SeveredArms_WaitForHoldStep(ActorF2 *a) {
    ActorF2 *target = a->target;

    if (target->motionKind == 0xB0) {
        a->act[2] += 2;
        a->timer1 = 3;
        if (a->unkC57 != 0) {
            SeveredArms_SetMotion(a, 4);
        } else {
            SeveredArms_SetMotion(a, 7);
        }
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        target->unkB36 = 0x62;
        return;
    }
    if (--a->timer2 <= 0) {
        SeveredArms_StartAction(a, 3, 0);
        a->enemyFlags &= ~0x2000;
    }
}

/* Does nothing for this kind except read the target and action bytes.
   File 2 only. */
static void SeveredArms_UnusedStepRead(ActorF2 *a) {
    if (a->target != NULL) {
        /* match: a switch on the step whose one case returns: only the step's load is left */
        switch (a->act[2]) {
        case 0:
            return;
        }
    }
}

/* Sets the timers of the action and step it has just entered (the same set-up as Enemy_ResetTimersForAction): a
   random wait in action 1 step 0, 90 frames in step 1; then SeveredArms_UnusedStepRead.
   File 2 only. */
void SeveredArms_SetStepTimers(Thing *t) {
    ActorF2 *a = (ActorF2 *)t;

    a->timer1 = 0;
    a->timer0 = 0;
    switch (a->act[0]) {
    case SEVERED_ARMS_ACT_RUN_WAIT_ACTION:
        switch (a->act[1]) {
        case 0:
            a->timer1 = Enemy_RandomWaitFrames(1, a->act[0]);
            break;
        case 1:
            a->timer1 = 0x5A;
            break;
        }
        break;
    case SEVERED_ARMS_ACT_RUN_ATTACK_ACTION:
    case SEVERED_ARMS_ACT_HURT:
    case 4:
    case SEVERED_ARMS_ACT_RESET:
        break;
    }
    SeveredArms_UnusedStepRead(a);
}

/* Puts the actor in action 3 and returns 1.
   File 2 only. */
s32 enter_action_3_and_test_part(Thing *t) {
    t->act[0] = SEVERED_ARMS_ACT_HURT;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
