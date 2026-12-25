/* FILE 2 ONLY | game > enemies > severed arms > severed_arms_f2.c */
/* The pair of severed arms (enemy type 59), File 2: the grab, and the waits each step starts with.

   Games: File 2 only.
   Versions: Japanese. */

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

/* Attack, step 1: the grab. Runs the current piece.

   What the player sees: the arms take hold of a character, hold, and let go (see the pieces in step_tables_f2.c).
   When the game runs it: once a frame in action 2, step 1.
   In: a, the arms. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 1's is SeveredArms_GrabStep; File 2 also keeps enemy flag 0x2000 set for as long as the
   grab lasts.

   Games: File 2 only.
   Versions: Japanese. */
void SeveredArms_HoldStep(ActorF2 *a) {
    ActorF2 *target = a->target;

    /* For this frame: nothing can hit it (4), its animation moves it by the animation's own distance (8), and it is
       carried along with its victim (0x20). */
    a->moveFlags = MOVE_NO_HITS | MOVE_UNSCALED | MOVE_CARRIED;
    a->enemyFlags |= 0x2000; /* enemy flag 0x2000 while it holds someone (what it does is not known yet) */
    /* In pieces 2 to 4 the victim must be in its "being held" state (0xB0). If it has left it, the arms draw back
       (action 3). */
    if (target->motionKind != 0xB0 && a->act[2] > 1 && a->act[2] < 5) {
        SeveredArms_StartAction(a, 3, 0);
        a->enemyFlags &= ~0x2000;
    }
    gSeveredArmsGrabPiecesF2[a->act[2]](a); /* run the current piece (step_tables_f2.c) */
}

/* Piece 1 of the grab: wait for the victim to go into its "being held" state.

   In: a, the arms. Out: nothing.
   When the game runs it: every frame of piece 1 of the grab (the grab step's table of pieces).
   Name: worked out from what it does.

   How the games differ: File 1's is SeveredArms_WaitForHold.

   Games: File 2 only.
   Versions: Japanese. */
void SeveredArms_WaitForHoldStep(ActorF2 *a) {
    ActorF2 *target = a->target;

    /* The victim is held: skip to piece 3 (holding), with the holding animation for the side grabbed from, to be played
       3 times, and tell the victim (answer 0x62). */
    if (target->motionKind == 0xB0) {
        a->act[2] += 2;
        a->timer1 = 3;
        if (a->unkC57 != 0) { /* the side grabbed from (File 1 keeps it in hasGoal, at the same place) */
            SeveredArms_SetMotion(a, 4);
        } else {
            SeveredArms_SetMotion(a, 7);
        }
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        target->unkB36 = 0x62; /* tell the victim the hold has begun (its grab byte) */
        return;
    }
    /* Not held within the second allowed: the arms draw back (action 3). */
    if (--a->timer2 <= 0) {
        SeveredArms_StartAction(a, 3, 0);
        a->enemyFlags &= ~0x2000;
    }
}

/* Does nothing in the game: it only reads the arms' piece number. It is left over from code the game no longer has.
   When the game runs it: from SeveredArms_SetStepTimers, which reads its answer for nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
static void SeveredArms_UnusedStepRead(ActorF2 *a) {
    if (a->target != NULL) {
        /* An empty choice on the piece number: the game only reads the number. Written this way so it rebuilds the
           original exactly; the game plays the same. */
        switch (a->act[2]) {
        case 0:
            return;
        }
    }
}

/* Sets the wait a new step starts with.

   When the game runs it: each time the arms start an action or step.
   In: t, the arms. Out: nothing; timer1 is a random wait for action 1 step 0 and 90 frames for action 1 step 1; 0 for
   everything else.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
            a->timer1 = 0x5A; /* 90 frames: three seconds at 30 a second */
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

/* After a hit: puts the arms in action 3 (hurt), step 0. Returns 1 always.
   When the game runs it: from SeveredArms_TakeHit, when a hit hurts the arms but does not kill them.
   Name: worked out from what it does.

   How the games differ: File 1's (severed_arms_start_action.c) looks at how strong the hit was; this one does not.

   Games: File 2 only.
   Versions: Japanese. */
s32 SeveredArms_StartHurtAction(Thing *t) {
    t->act[0] = SEVERED_ARMS_ACT_HURT;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
