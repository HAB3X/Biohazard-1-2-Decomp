/* FILE 2 ONLY | game > player > movement > step_check_chains_f2.c */
/* File 2's own copies of control checks from step_check_chains.c. Each runs once a frame beside one step of action 1,
   from File 2's control-check table D_0071ED30, and does what its File 1 twin does (step_check_chains.c's file top has
   the map of steps). They are here because File 2's character data differs, so the shared C does not rebuild File 2:
   backing away (step 9), the zones check of steps 0x16 and 0x39, the end of step 0x2C, set 1's backing away (steps
   0x53 to 0x55) and quick turn (step 0x5A), the wait for the server's answer (step 0x36) and letting go of back.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"
#include "player_movement.h"
#include "enums/actor_type.h"


/* The control check of step 9 (backing away). For a player, in order: confirm while busy, the condition change (for
   everyone), obstacles, zones and idle, aiming, the quick turn, turning, and letting go of back
   (Char_CheckBackAwayRelease). Returns 1 once one starts. Name: worked out from what it does (_f2 because File 1's
   copy is in the program too).

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_ChooseActionBackingAway_f2(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAwayRelease(o)) {
        return 1;
    }
    return 0;
}

/* The control check of step 0x16 (picking up): for a player, runs Char_CheckZonesAndIdle. Returns 1 when that started
   an action. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_CheckZonesInStep16(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* The control check of step 0x39: for a player, runs Char_CheckZonesAndIdle. Returns 1 when that started an action.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_CheckZonesInStep39_f2(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* The control check of step 0x2C (what the step is is not known yet): at sub-step 2 equal to 1, once the animation has
   covered the move left and any direction or button (mask 0xF3F) is held, the character stands: the standing animation
   (0x2050) is blended in over 10 frames, the other players are told, and the new step runs at once. Returns 1 when it
   did. Name: worked out from what it does.

   How the games differ: File 1's copy only starts step 0 and runs it.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_CheckStep2CInterrupt_f2(DrawObjFull *o) {
    switch (o->act[3]) {
    case 1:
        if (o->moveSum[2] - o->rootMove[2] <= 0.0f && (o->ctrl.cur & 0xF3F)) {
            o->motionPassed |= 0x20;
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            Char_StartActionSub(o, 1, 0, 1);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            Char_RunAction(o);
            return 1;
        }
    }
    return 0;
}

/* The control check of step 0x53 (backing away in set 1). For a player: obstacles, zones and idle; an aim button
   pressed (0x440, not while status bits 0x28 are set) starts step 0x59; run pressed with back held (the quick turn)
   starts step 0x5A; then turning; with back let go it stands (step 0x4A). Returns 1 once one starts. Name: worked out
   from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_ChooseActionReadyBackingAway_f2(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->status & 0x28) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if ((o->ctrl.pressed & CTRL_RUN) && (o->ctrl.cur & CTRL_BACK)) {
        Char_StartAction(o, 1, 0x5A);
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_BACK)) {
        Char_StartAction(o, 1, 0x4A);
        return 1;
    }
    return 0;
}

/* The control check of steps 0x54 and 0x55 (turning while backing away in set 1). For a player: obstacles, zones and
   idle; an aim button pressed (0x440, not while status bits 0x28 are set) starts step 0x59; with back let go it stands
   (step 0x4A); then turning; with back held it backs away again (step 0x53 at sub-step 1). Returns 1 once one starts.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_ChooseActionReadyTurnBackAway_f2(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->status & 0x28) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_BACK)) {
        Char_StartAction(o, 1, 0x4A);
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 1) != 0) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_BACK) {
        Char_StartActionSub(o, 1, 0x53, 1);
        return 1;
    }
    return 0;
}
/* The control check of step 0x5A, the quick turn on a kind-3 floor; File 1's twin is Char_StepClip101CRelease
   (control_priority.c). Once the turn's animation (motion 0x101C) has reached frame 6, a button can cut it short. For
   a player, in order: an empty check, obstacles, the action button, zones and idle; an aim button pressed (0x440, not
   while status bits 0x28 are set) starts step 0x59; then run, back away and turn (step set 1). With forward not held,
   a held turn button turns on the spot while steering with the stick, else it stands (step 0x4A). Returns 1 once one
   starts.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00622570(DrawObjFull *o) {
    if (o->motion != 0x101C) {
        return 0;
    }
    if (o->motionTracks[0].frame < 6.0f) {
        return 0;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(o->status & 0x28) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckRun(o, 1)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        if (resume_turn_step_from_held_button(o, 1)) {
            return 1;
        }
        Char_StartAction(o, 1, 0x4A);
        return 1;
    }
    return 0;
}


/* The control check of step 0x36: the character has asked the server to open or push a thing and waits for the answer.
   It takes the answer (serverAnswer: 1 yes, 2 no) when it is for this request (requestId). While sub-step 1 is 1 or 2:
   yes moves on to sub-step 3 and tells the others; no, or the wait (timer0, in frames) running out, puts it back to
   standing with the standing animation (0x2050) blended in over 10 frames. Returns 1 when the step changed. Name:
   worked out from what it does.

   How the games differ: File 1's copy runs online only and waits at sub-steps 2 and 3.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_WaitForServerAnswer(DrawObjFull *o) {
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
    case 1:
    case 2:
        if (o->act[3] == 1) {
            o->act[2] = 3;
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            return 1;
        }
        if (o->timer0 != 0) {
            o->timer0--;
        }
        if (o->timer0 == 0 || o->act[3] == 2) {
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
   4; the step set comes from its motion kind: 0x22 to 0x24 set 1, 0x2E and 0x2F set 2, others set 0), or else stops
   (sub-step 1 set to 0xFF). Returns 1 when it turned or stopped, 0 while back is held. Name: worked out from what it
   does.

   How the games differ: File 1's copy also lists motion kind 4 and calls Char_StepAlwaysOne (which always answers 1)
   first.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_CheckBackAwayRelease(DrawObjFull *o) {
    s32 flags = o->ctrl.cur;
    u8 row;

    if (!(flags & CTRL_BACK)) {
        switch (o->motionKind) {
        case 3:
        case 1:
        case 2:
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
        if (flags & 8) {
            Char_StartAction(o, 1, gWalkStepSets[row].s[1]);
            return 1;
        }
        if (flags & 4) {
            Char_StartAction(o, 1, gWalkStepSets[row].s[2]);
            return 1;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}
