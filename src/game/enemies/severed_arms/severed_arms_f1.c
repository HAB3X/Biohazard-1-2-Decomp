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
   Name: worked out from what it does.

   How the games differ: File 2's is SeveredArms_HoldStep.

   Games: File 1 only.
   Versions: Japanese. */
void SeveredArms_GrabStep(Thing *t) {
    DrawObjFull *target = t->target;

    /* For this frame: nothing can hit it (4), its animation moves it by the animation's own distance (8), and it is
       carried along with its victim (0x20). */
    t->moveFlags = MOVE_NO_HITS | MOVE_UNSCALED | MOVE_CARRIED;
    /* In pieces 2 to 4 the victim must be in its "being held" state (0xB0). If it has left it, the arms draw back
       (action 3). */
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        SeveredArms_StartAction(t, 3, 0);
    }
    gSeveredArmsGrabPieces[t->act[2]](t); /* run the current piece (step_tables_f1.c) */
}

/* Piece 1 of the grab: wait for the victim to go into its "being held" state.

   In: t, the arms. Out: nothing.
   When the game runs it: every frame of piece 1 of the grab (the grab step's table of pieces).
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2's is SeveredArms_WaitForHoldStep.

   Games: File 1 only.
   Versions: Japanese. */
void SeveredArms_WaitForHold(Thing *t) {
    DrawObjFull *target = t->target;

    /* The victim is held: skip to piece 3 (holding), with the holding animation for the side grabbed from, to be played
       3 times, and tell the victim the hold has begun (answer 0x62, kept in the victim's grab byte unkB1C[2]). */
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

/* Does nothing in the game: it only reads the arms' piece number. It is left over from code the game no longer has.

   When the game runs it: from SeveredArms_SetStepTimers, which reads its answer for nothing.
   Code note: it is written as a small private function above its caller, as the original has it, so the rebuilt code
   is the same (match: it must be a static function written above its caller, or the caller's numbers are kept in
   other places).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
static void SeveredArms_UnusedStepRead(Thing *t) {
    if (t->target != NULL) {
        /* An empty choice on the piece number: the game only reads the number. Written this way so it rebuilds the
           original exactly; the game plays the same. */
        switch (t->act[2]) {
        case 0:
            return;
        }
    }
}

/* Sets the wait a new step starts with.

   When the game runs it: each time the arms start an action or step.
   In: t, the arms. Out: nothing. The arms' wait (timer1) is a random wait for action 1 step 0 (Enemy_RandomWaitFrames)
   and 90 frames (three seconds at 30 a second, counted once a frame) for action 1 step 1; 0 for everything else.
   timer0 is cleared too.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void SeveredArms_SetStepTimers(Thing *t) {
    u8 action;

    t->timer1 = 0;
    *(s16 *)t->unkC = 0; /* timer0 (its place, 0xC, written by number) */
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
