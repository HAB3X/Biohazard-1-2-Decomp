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
   (Char_CheckBackAwayRelease). Returns 1 once one starts.
   What the player sees: while you back away, a button can turn it into aiming, a quick turn or a turn; letting go of
   back makes the character turn or stand.
   When it runs: once a frame while a character is in step 9.
   Name: worked out from what it does (_f2 because File 1's copy is in the program too).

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

/* The control check of step 0x16, picking something up: for a player, runs Char_CheckZonesAndIdle, so a zone or a door
   can still take over while the character bends for the item. Runs once a frame in that step. Returns 1 when that
   started an action. Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_CheckZonesInStep16(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* The control check of step 0x39 (what the character does in that step is not known yet): for a player, runs
   Char_CheckZonesAndIdle, so a zone or a door can take over. Runs once a frame in that step. Returns 1 when that
   started an action. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_CheckZonesInStep39_f2(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* The control check of step 0x2C (what the character does in that step is not known yet): once its second progress
   number (act[3]) is 1, the animation has covered the distance left, and the player holds any direction, run,
   confirm, an aim button or the use-item button (the buttons of mask 0xF3F), the character stands: the standing
   animation (0x2050) is blended in, the other players are told, and the new step runs at once. The player sees the
   move broken off as soon as they press something. Runs once a frame in that step. Returns 1 when it did. Name:
   worked out from what it does.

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

/* The control check of step 0x53 (backing away on a kind-3 floor). For a player: obstacles, zones and idle; an aim
   button pressed (0x40 or 0x400, not while dying: status bits 0x28) starts step 0x59, aiming there; run pressed with
   back held (the quick turn) starts step 0x5A; then turning; with back let go it stands (step 0x4A). Returns 1 once
   one starts.
   What the player sees: while backing away there, aim, a quick turn or a turn can take over; letting go of back makes
   the character stand.
   When it runs: once a frame in step 0x53.
   Name: worked out from what it does.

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

/* The control check of steps 0x54 and 0x55 (turning while backing away on a kind-3 floor). For a player: obstacles,
   zones and idle; an aim button pressed (0x40 or 0x400, not while dying: status bits 0x28) starts step 0x59, aiming;
   with back let go it stands (step 0x4A); then turning; with back held it backs away again (step 0x53, past its
   opening piece). Returns 1 once one starts.
   What the player sees: the turn ends in aiming, standing, another turn or more backing away, by what is held.
   When it runs: once a frame in steps 0x54 and 0x55.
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
   a player, in order: an empty check, obstacles, the action button, zones and idle; an aim button pressed (0x40 or
   0x400, not while dying: status bits 0x28) starts step 0x59, aiming; then run, back away and turn (the step list for
   kind-3 floors). With forward not held, a held turn button turns on the spot while steering with the stick, else it
   stands (step 0x4A). Returns 1 once one starts.
   What the player sees: from frame 6 of the quick turn on, a button breaks it off into a run, a step back, a turn or
   the aim.
   When it runs: once a frame in step 0x5A.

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
   It takes the answer (serverAnswer: 1 yes, 2 no) when it is for this request (requestId). While the step is at piece
   1 or 2 (its first progress number, act[2]): yes moves on to piece 3 and tells the others; no, or the wait running
   out (timer0, counted down once a frame, 30 a second), puts it back to standing with the standing animation
   (0x2050) blended in. Returns 1 when the step changed.
   What the player sees: the character waits a moment at the thing; then it opens or moves, or the character stands.
   When it runs: once a frame while a character is in step 0x36.
   Name: worked out from what it does.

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
   4; the step list comes from what it is doing, its motion kind: 0x22 to 0x24 list 1, 0x2E and 0x2F list 2, others
   list 0), or else stops (its backing-away step is marked finished: sub-step 0xFF). Returns 1 when it turned or
   stopped, 0 while back is held. When it runs: from the control checks of the backing-away steps. Name: worked out
   from what it does.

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
