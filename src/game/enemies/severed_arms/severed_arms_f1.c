/* FILE 1 ONLY | game > enemies > severed arms > severed_arms_f1.c */
/* The pair of severed arms (enemy type 59), File 1: the grab, and the waits each step starts with.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "severed_arms.h"
#include "game_enemies_severed_arms_decls.h"
#include "enums/act_severed_arms.h"

/* Attack, step 1: the grab. Runs the current piece.

   What the player sees: the arms take hold of a character, hold, and let go (see the pieces in step_tables_f1.c).
   When the game runs it: once a frame in action 2, step 1.
   In: t, the arms. Out: nothing.

   How the games differ: File 2's is SeveredArms_HoldStep.

   Games: File 1 only.
   Versions: Japanese. */
void SeveredArms_GrabStep(Thing *t) {
    DrawObjFull *target = t->target;

    t->moveFlags = 0x2C; /* movement flags 0x2C: nothing can hit it (4), with 8 and 0x20 */
    /* In pieces 2 to 4 the victim must be in its "being held" state (0xB0). If it has left it, the arms draw back
       (action 3). */
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        SeveredArms_StartAction(t, 3, 0);
    }
    D_006FFFD0[t->act[2]](t);
}

/* Piece 1 of the grab: wait for the victim to go into its "being held" state.

   In: t, the arms. Out: nothing.

   How the games differ: File 2's is SeveredArms_WaitForHoldStep.

   Games: File 1 only.
   Versions: Japanese. */
void SeveredArms_WaitForHold(Thing *t) {
    DrawObjFull *target = t->target;

    /* The victim is held: skip to piece 3 (holding), with the holding animation for the side grabbed from, to be played
       3 times, and tell the victim (answer 0x62). */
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
    /* Not held within the second allowed: the arms draw back (action 3). */
    if (--t->timer2 <= 0) {
        SeveredArms_StartAction(t, 3, 0);
    }
}

/* Does nothing in the game: it only reads the arms' piece number.

   Games: File 1 only.
   Versions: Japanese. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: being static and above its
   caller keeps the caller's values out of v0.
   Games: File 1 only.
   Versions: Japanese. */
static void SeveredArms_UnusedStepRead(Thing *t) {
    if (t->target != NULL) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: a switch on the step
           whose one case returns: only the step's load is left */
        switch (t->act[2]) {
        case 0:
            return;
        }
    }
}

/* Sets the wait a new step starts with.

   When the game runs it: each time the arms start an action or step.
   In: t, the arms. Out: nothing; timer1 is a random wait for action 1 step 0 and 90 frames for action 1 step 1; 0 for
   everything else.

   Games: File 1 only.
   Versions: Japanese. */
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
