/* FILE 1 ONLY | game > enemies > severed arms > severed_arms_f1.c */
/* Pair of severed arms (type 59). */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "severed_arms.h"
#include "game_enemies_severed_arms_decls.h"
#include "enums/act_severed_arms.h"



/* Action 2, step 1, the grab: runs the function of its current sub-step, and gives up (action 3) when its target
   leaves motion
   0xB0, being held, during sub-steps 2 to 4.
   File 1 only. */
void SeveredArms_GrabStep(Thing *t) {
    DrawObjFull *target = t->target;

    t->moveFlags = 0x2C;
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        SeveredArms_StartAction(t, 3, 0);
    }
    D_006FFFD0[t->act[2]](t);
}

/* Waits for its target to start motion 0xB0, being held, then starts its own motion 4 or 7 by the side it grabbed from.
   Gives up (action 3) when its wait runs out.
   File 1 only. */
void SeveredArms_WaitForHold(Thing *t) {
    DrawObjFull *target = t->target;

    if (target->motionKind == 0xB0) {
        t->act[2] += 2;
        t->timer1 = 3;
        if (t->hasGoal != 0) {
            SeveredArms_SetMotion(t, 4);
        } else {
            SeveredArms_SetMotion(t, 7);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        target->unkB1C[2] = 0x62;
        return;
    }
    if (--t->timer2 <= 0) {
        SeveredArms_StartAction(t, 3, 0);
    }
}

/* Reads its sub-step when it has a target (no effect on the game).
   File 1 only. */
/* match: being static and above its caller keeps the caller's values out of v0. */
static void SeveredArms_UnusedStepRead(Thing *t) {
    if (t->target != NULL) {
        /* match: a switch on the step whose one case returns: only the step's load is left */
        switch (t->act[2]) {
        case 0:
            return;
        }
    }
}

/* Sets how long the step it is starting waits: at random for action 1 step 0, 90 frames for step 1.
   File 1 only. */
void SeveredArms_SetStepTimers(Thing *t) {
    u8 action;

    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    action = t->act[0];
    switch (action) {
    case SEVERED_ARMS_ACT_RUN_WAIT_ACTION:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
            t->timer1 = 90;
            break;
        }
    case SEVERED_ARMS_ACT_RUN_ATTACK_ACTION:
    case SEVERED_ARMS_ACT_HURT:
    case 4:
    case SEVERED_ARMS_ACT_RESET:
        break;
    }
    SeveredArms_UnusedStepRead(t);
}
