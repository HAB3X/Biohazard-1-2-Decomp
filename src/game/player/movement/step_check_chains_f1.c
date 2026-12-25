/* FILE 1 ONLY | game > player > movement > step_check_chains_f1.c */
/* File 1's own control checks for two steps of action 1: waiting for the server's answer (step 0x36) and letting go of
   back while backing away. File 2's copies are in step_check_chains_f2.c; the other control checks are in
   step_check_chains.c and action_checks.c.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "walk_step_sets.h"
#include "player_movement.h"


/* The control check of step 0x36: online, the character has asked the server to open or push a thing
   (Char_CheckActionButton starts the step) and waits for the answer.
   When the game runs it: once a frame in step 0x36, online only.
   In: o, the character. Out: 1 when the step changed, else 0. It takes the server's answer (serverAnswer: 1 yes, 2 no)
   when it is for this request (requestId) and keeps it in its second progress number (act[3]). While the step's first
   progress number (act[2]) is at piece 2 or 3: yes moves on to piece 4 and tells the others; no, or the wait running
   out (timer0, counted down once a frame, 30 a second), puts it back to standing with the standing animation (0x2050)
   blended in.
   What the player sees: the character waits a moment at the thing; then it opens or moves, or the character gives up
   and stands.
   Name: worked out from what it does.

   How the games differ: File 2's copy is in step_check_chains_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_WaitForServerAnswer(DrawObjFull *o) {
    s16 left;

    if (!is_session_submode_1_or_2()) {
        return 0;
    }
    switch (o->serverAnswer) {
    case 1:
        o->act[3] = 1;
        break;
    case 2:
        o->act[3] = 2;
        break;
    }
    o->serverAnswer = 0;
    if (o->serverAnswerTo != o->requestId) {
        o->act[3] = 0;
    }
    switch (o->act[2]) {
    case 2:
    case 3:
        if (o->act[3] == 1) {
            o->act[2] = 4;
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            return 1;
        }
        left = o->timer0 - 1;
        o->timer0 = left;
        if (left == 0 || o->act[3] == 2) {
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            Char_StartActionSub(o, 1, 0, 1);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            return 1;
        }
        break;
    }
    return 0;
}

/* When you let go of back while backing away, the character turns on the spot if a turn button is held (right 8, left
   4; the step list comes from what it is doing, its motion kind: 0x22 to 0x24 list 1, 0x2E and 0x2F list 2, others
   list 0), or else stops (its backing-away step is marked finished: sub-step 0xFF). First it asks Char_StepAlwaysOne,
   which always answers 1, so that test never stops it. Returns 1 when it turned or stopped, 0 while back is held.
   When it runs: from the control check of the backing-away step.
   Name: worked out from what it does.

   How the games differ: File 2's copy is in step_check_chains_f2.c; it does not list motion kind 4.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckBackAwayRelease(DrawObjFull *o) {
    u8 row;

    if (!(o->ctrl.cur & CTRL_BACK)) {
        if (!Char_StepAlwaysOne()) {
            return 0;
        }
        switch (o->motionKind) {
        case 3:
        case 1:
        case 2:
        case 4:
            row = 0;
            break;
        case 0x2E:
        case 0x2F:
            row = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            row = 1;
            break;
        default:
            row = 0;
            break;
        }
        if (o->ctrl.cur & CTRL_RIGHT) {
            Char_StartAction(o, 1, gWalkStepSets[row].s[1]);
            return 1;
        }
        if (o->ctrl.cur & CTRL_LEFT) {
            Char_StartAction(o, 1, gWalkStepSets[row].s[2]);
            return 1;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}
