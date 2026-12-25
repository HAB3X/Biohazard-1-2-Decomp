/* BOTH GAMES | game > player > movement > step_check_chains.c */
/* How a player character decides what to do next, part 2: the control checks of the other steps of action 1.

   action_checks.c's file top says how a control check works: once a frame, beside its step, it tests the buttons and
   starts the first action that fits. Which function runs beside each step (File 1's table D_006DDB30; File 2's
   D_0071ED30 has most of the same entries):
     9            backing away                    Char_ChooseActionBackingAway (File 2: _f2)
     0xA, 0xB     turning while backing away      Char_ChooseActionTurningBackingAway
     0xC          not known yet (motion 0x2004)   Char_ChooseActionStep0C
     0xD, 0xE     its turns                       Char_ChooseActionSteps0D0E
     0xF, 0x10    on a lift floor (also 0x34)     Char_ChooseActionSteps0F1034
     0x19         nothing                         Char_CheckNothingInStep19
     0x1A, 0x1D   confirm presses                 Char_CheckStep1AConfirm, Char_CheckStep1DConfirm
     0x24         an item used with the server    wait_for_item_action_confirmation
     0x2C         ends on any button              Char_CheckStep2CInterrupt
     0x32         the stop after step 0xC         Char_ChooseActionStopping (File 2: step 0x15)
     0x36         waiting for the server          Char_WaitForServerAnswer (step_check_chains_f1.c, _f2.c)
     0x39         zones and idle                  Char_CheckZonesInStep39
     0x3A         obstacles                       Char_CheckObstacleInStep3A
     0x3E to 0x40 ended by the run button         Char_CheckStepEndButton
     0x4B, 0x4C   set 1, turning on the spot      Char_ChooseActionReadyTurningOnSpot
     0x4D         set 1, walking                  Char_ChooseActionReadyWalking
     0x4E, 0x4F   set 1, turning while walking    Char_ChooseActionReadyTurningWalking
     0x50         set 1, running                  Char_ChooseActionReadyRunning
     0x51, 0x52   set 1, turning while running    Char_ChooseActionReadyTurningRunning
     0x53         set 1, backing away             Char_ChooseActionReadyBackingAway
     0x54, 0x55   set 1, turning backing away     Char_ChooseActionReadyTurnBackAway
   Set 1 (steps 0x4A to 0x55) is the second set of walking steps in gWalkStepSets, used on floors of kind 3 (water, as
   a good guess); its standing step 0x4A and quick turn 0x5A are in control_priority.c. "Ready" in these names is an
   old guess, not proven. In set 1 an aim button pressed (0x440) starts step 0x59, not action 2.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "relation.h"
#include "room.h"
#include "camera.h"
#include "shot.h"
#include "player_movement.h"
#include "enums/condition.h"
#include "enums/actor_type.h"

/* The control check of step 9 (backing away). For a player, in order: confirm while busy, the condition change (for
   everyone), obstacles, zones and idle, aiming, the quick turn, turning, and letting go of back
   (Char_CheckBackAwayRelease). Returns 1 once one starts. Name: worked out from what it does.

   How the games differ: File 2's copy is Char_ChooseActionBackingAway_f2 (step_check_chains_f2.c).

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_ChooseActionBackingAway(DrawObjFull *o) {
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

/* The control check of steps 0xA and 0xB (turning while backing away): backing away's checks, with letting go of back
   before the turn, and backing away on (Char_ResumeBackAway) last. Returns 1 once one starts. Name: worked out from
   what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ChooseActionTurningBackingAway(DrawObjFull *o) {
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
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAwayRelease(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_ResumeBackAway(o)) {
        return 1;
    }
    return 0;
}

/* The control check of step 0xC (what the step is is not known yet; it plays motion 0x2004). For a player, in order:
   confirm while busy, the condition change (for everyone), an empty check, obstacles, zones and idle, letting go of
   forward or run (Char_CheckStep0CEnd), and turning. Returns 1 once one starts. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_ChooseActionStep0C(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckStep0CEnd(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 0)) {
        return 1;
    }
    return 0;
}

/* The control check of steps 0xD and 0xE (step 0xC's turns): step 0xC's checks, then back to step 0xC while forward is
   held (Char_ResumeStep0C). Returns 1 once one starts. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_ChooseActionSteps0D0E(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckStep0CEnd(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_ResumeStep0C(o)) {
        return 1;
    }
    return 0;
}

/* The control check of step 0x19: its only check is an empty one, so it always answers 0. Name: worked out from what
   it does.
   When it runs: once a frame while a character is in step 0x19 of action 1 (File 1's table D_006DDB30).

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckNothingInStep19(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterZonesA(o)) {
        return 1;
    }
    return 0;
}

/* The control check of step 0x1A (what the step is is not known yet). At sub-step 0x15 the action button is checked
   first; at sub-steps 0x15, 0x20 and 0x21, pressing confirm (0x20) starts step 0x1B. Returns 1 when something started.
   Name: worked out from what it does.
   Code note: case 0x15 runs on into the confirm test, and case 0x21 into default, as in the original.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckStep1AConfirm(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0x15:
        if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
            return 1;
        }
    case 0x20:
    case 0x21:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            Char_StartAction(o, 1, 0x1B);
            return 1;
        }
    default:
        return 0;
    }
}

/* The control check of step 0x1D (what the step is is not known yet): at sub-step 0x14, pressing confirm (0x20) starts
   step 0x1E. Returns 1 when it did. Name: worked out from what it does.
   When it runs: once a frame while a character is in step 0x1D of action 1 (both games' tables).
   Code note: the one-case switch gives the original's branch over the return.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckStep1DConfirm(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0x14:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            Char_StartAction(o, 1, 0x1E);
            return 1;
        }
        break;
    }
    return 0;
}

/* The control check of step 0x39: for a player, runs Char_CheckZonesAndIdle. Returns 1 when that started an action.
   Name: worked out from what it does.

   How the games differ: File 2's copy is Char_CheckZonesInStep39_f2 (step_check_chains_f2.c).

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckZonesInStep39(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Turns the character while it uses an item at a spot: holding right (8) turns it by 0x800 a frame one way, left (4)
   the other (0x800 is a 32nd of a turn; 0x10000 is a full turn). Once it is within 0x800 of the stick's heading
   (stickHeading) it snaps to it. Runs each frame of step 0x24 (wait_for_item_action_confirmation) and in
   Item_UseAtSpotWithServer. Always answers 0. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 turn_actor_yaw_to_stick_heading(DrawObjFull *o) {
    if (o->ctrl.cur & CTRL_RIGHT) {
        o->rot[1] -= 0x800;
    }
    if (o->ctrl.cur & CTRL_LEFT) {
        o->rot[1] += 0x800;
    }
    if (flAbs((f32)(o->stickHeading - o->rot[1])) < 2048.0f) {
        o->rot[1] = o->stickHeading;
    }
    return 0;
}

/* The control check of step 0x2C (what the step is is not known yet): at sub-step 2 equal to 1, once the animation has
   covered the move left (moveSum against rootMove) and any direction or button (mask 0xF3F) is held, the step ends:
   the character goes back to standing (step 0), which runs at once. Motion flag 0x20 is marked as passed. Returns 1
   when it did. Name: worked out from what it does.

   How the games differ: File 2's copy is Char_CheckStep2CInterrupt_f2.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckStep2CInterrupt(DrawObjFull *o) {
    switch (o->act[3]) {
    case 1:
        if (o->moveSum[2] - o->rootMove[2] <= 0.0f && (o->ctrl.cur & 0xF3F)) {
            o->motionPassed |= 0x20;
            Char_StartAction(o, 1, 0);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* The control check of step 0x32 (the stop after step 0xC; Char_CheckStep0CEnd starts it). For a player, in order:
   obstacles, the action button, zones and idle, two empty checks, aiming, the quick turn, an empty check, run, walk,
   back away and turning. Returns 1 once one starts. Name: worked out from what it does.

   How the games differ: File 2 uses it for step 0x15 (the quick turn): it checks only once the quick turn's animation
   (motion 0x200B) has reached frame 6, and it has no two empty checks.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ChooseActionStopping(DrawObjFull *o) {
#ifdef VERSION_F2
    /* File 2 checks only while motion 0x200B plays and once it has moved 6 or more. */
    if (o->motion != 0x200B) {
        return 0;
    }
    if (o->unk1E4 < 6.0f) {
        return 0;
    }
#endif
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
#ifndef VERSION_F2
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterZonesA(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterZonesB(o)) {
        return 1;
    }
#endif
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingBeforeRun(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckWalk(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 0)) {
        return 1;
    }
    return 0;
}

/* The control check of steps 0xF, 0x10 and 0x34 (on a lift floor), for players only: the action button, zones and
   idle, then the lift's own buttons (Char_StepLiftZones). Returns 1 when one started an action. Name: worked out from
   what it does.
   When it runs: once a frame while a character is in step 0xF, 0x10 or 0x34 of action 1 (both games' tables).

   Games: Both games.
   Versions: Japanese. */
s32 Char_ChooseActionSteps0F1034(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_StepLiftZones(o)) {
        return 1;
    }
    return 0;
}

/* The control check of steps 0x3E to 0x40 (what these steps are is not known yet): pressing run (0x10) ends the step
   (sub-step 2 set to 0xFF) and tells the other players' machines. Returns 1 when it did. Name: worked out from what it
   does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckStepEndButton(DrawObjFull *o) {
    if (o->ctrl.pressed & CTRL_RUN) {
        o->act[3] = 0xFF;
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        return 1;
    }
    return 0;
}

/* The control check of steps 0x4B and 0x4C (turning on the spot in set 1). For a player, in order: an empty check,
   obstacles, the action button, zones and idle; an aim button pressed (0x440) starts step 0x59; then run, walk, back
   away, a turn button pressed, and with both turn buttons let go it stands (step 0x4A). Returns 1 once one starts.
   Name: worked out from what it does.

   How the games differ: File 2 skips the aim button while status bits 0x28 are set.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ChooseActionReadyTurningOnSpot(DrawObjFull *o) {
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
    if (VER(1, !(o->status & 0x28)) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckRun(o, 1)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckWalk(o, 1)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurnPressed(o, 1)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_TURN)) {
        Char_StartAction(o, 1, 0x4A);
        return 1;
    }
    return 0;
}

/* The control check of step 0x4D (walking in set 1). For a player, in order: an empty check, obstacles, the action
   button, zones and idle; an aim button pressed (0x440) starts step 0x59; then run, back away and turning. With
   forward let go, a held turn button turns on the spot while steering with the stick, else it stands (step 0x4A).
   Returns 1 once one starts. Name: worked out from what it does.

   How the games differ: File 2 skips the aim button while status bits 0x28 are set.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ChooseActionReadyWalking(DrawObjFull *o) {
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
    if (VER(1, !(o->status & 0x28)) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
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

/* The control check of steps 0x4E and 0x4F (turning while walking in set 1): step 0x4D's checks, with letting go of
   forward before the turn, then walking on (step 0x4D at sub-step 1) while forward is held. Returns 1 once one starts.
   Name: worked out from what it does.

   How the games differ: File 2 skips the aim button while status bits 0x28 are set.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ChooseActionReadyTurningWalking(DrawObjFull *o) {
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
    if (VER(1, !(o->status & 0x28)) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckRun(o, 1)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        if (resume_turn_step_from_held_button(o, 1)) {
            return 1;
        }
        Char_StartAction(o, 1, 0x4A);
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartActionSub(o, 1, 0x4D, 1);
        return 1;
    }
    return 0;
}

/* The control check of step 0x50 (running in set 1). For a player, in order: an empty check, obstacles, the action
   button, zones and idle; an aim button pressed (0x440) starts step 0x59; then back away and turning. With forward let
   go it turns (stick steering) or stands (step 0x4A); with run let go it walks (step 0x4D). Returns 1 once one starts.
   Name: worked out from what it does.

   How the games differ: File 2 skips the aim button while status bits 0x28 are set.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ChooseActionReadyRunning(DrawObjFull *o) {
    u32 f;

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
    if (VER(1, !(o->status & 0x28)) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 1)) {
        return 1;
    }
    f = o->ctrl.cur;
    if (!(f & CTRL_FORWARD)) {
        if (resume_turn_step_from_held_button(o, 1)) {
            return 1;
        }
        Char_StartAction(o, 1, 0x4A);
        return 1;
    } else if (!(f & CTRL_RUN)) {
        Char_StartAction(o, 1, 0x4D);
        return 1;
    }
    return 0;
}

/* The control check of steps 0x51 and 0x52 (turning while running in set 1): step 0x50's checks with the turn after
   them, then running on (step 0x50 at sub-step 1) while forward is held. Returns 1 once one starts. Name: worked out
   from what it does.

   How the games differ: File 2 skips the aim button while status bits 0x28 are set.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ChooseActionReadyTurningRunning(DrawObjFull *o) {
    u32 f;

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
    if (VER(1, !(o->status & 0x28)) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    f = o->ctrl.cur;
    if (!(f & CTRL_FORWARD)) {
        if (resume_turn_step_from_held_button(o, 1)) {
            return 1;
        }
        Char_StartAction(o, 1, 0x4A);
        return 1;
    } else if (!(f & CTRL_RUN)) {
        Char_StartAction(o, 1, 0x4D);
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartActionSub(o, 1, 0x50, 1);
        return 1;
    }
    return 0;
}

/* The control check of step 0x53 (backing away in set 1). For a player: obstacles, zones and idle; an aim button
   pressed (0x440) starts step 0x59; run pressed with back held (the quick turn) starts step 0x5A; then turning; with
   back let go it stands (step 0x4A). Returns 1 once one starts. Name: worked out from what it does.

   How the games differ: File 2's copy is Char_ChooseActionReadyBackingAway_f2.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_ChooseActionReadyBackingAway(DrawObjFull *o) {
    u32 f;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    f = o->ctrl.pressed;
    if (f & CTRL_AIM_ANY) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if ((f & CTRL_RUN) && (o->ctrl.cur & CTRL_BACK)) {
        Char_StartAction(o, 1, 0x5A);
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_BACK)) {
        Char_StartAction(o, 1, 0x4A);
        return 1;
    }
    return 0;
}

/* The control check of steps 0x54 and 0x55 (turning while backing away in set 1). For a player: obstacles, zones and
   idle; an aim button pressed (0x440) starts step 0x59; with back let go it stands (step 0x4A); then turning; with
   back held it backs away again (step 0x53 at sub-step 1). Returns 1 once one starts. Name: worked out from what it
   does.

   How the games differ: File 2's copy is Char_ChooseActionReadyTurnBackAway_f2.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_ChooseActionReadyTurnBackAway(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->ctrl.pressed & CTRL_AIM_ANY) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_BACK)) {
        Char_StartAction(o, 1, 0x4A);
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_BACK) {
        Char_StartActionSub(o, 1, 0x53, 1);
        return 1;
    }
    return 0;
}

/* The control check of step 0x3A (what the step is is not known yet): at sub-step 2 equal to 2 it acts as if confirm
   were pressed, so a player at an obstacle starts its move at once (Char_CheckObstacle). Returns 1 when that started
   an action. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckObstacleInStep3A(DrawObjFull *o) {
    if (o->act[3] == 2) {
        o->ctrl.pressed |= CTRL_CONFIRM;
        if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Turns down or clears a request to walk as a pair (one holding up the other on its shoulder): the request is
   forgotten and who is kept as the one it was with (by network number). Online, a player first sends the refusal to
   who (request kind 2, update kind 8). Name: worked out from what it does.
   When it runs: when a character turns down or drops a request to walk as a pair (Char_HandleJointRequest).
   Code note: the one-case switch stands for the original's `type == 0` test.

   Games: Both games.
   Versions: Japanese. */
void Char_ClearJointRequest(DrawObjFull *o, DrawObjFull *who) {
    if (is_session_submode_1_or_2() == 1 && o->type != ACTOR_TYPE_NPC) {
        switch (o->type) {
        case ACTOR_TYPE_PLAYER:
            o->unkC64 = 2;
            o->unkC65 = 2;
            o->unkC66 = Char_GetNetId(who);
            Char_SendUpdate(o, 8); /* (online) tell the other players' machines (update kind 8) */
            break;
        }
    }
    o->unkC64 = 0;
    o->unkC65 = 0;
    o->unkC66 = Char_GetNetId(who);
}

/* Touches the zones under the character and takes a zone action if there is one (Char_DoZoneAction), telling the other
   players' machines (update kind 3). Runs from the lift floor's step (Char_StepLiftZones). Returns 1 when an action
   started. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_TouchZonesAndAct(DrawObjFull *o) {
    Char_TouchZones(o, 0, 0);
    if (Char_DoZoneAction(o, 0)) {
        Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
        return 1;
    }
    return 0;
}

/* With back held, goes back to backing away (step 9, sub-step 1). Returns 1 when it did. Name: worked out from what it
   does.
   When it runs: from the check of the turning and backing-away steps (Char_ChooseActionTurningBackingAway).

   Games: Both games.
   Versions: Japanese. */
s32 Char_ResumeBackAway(DrawObjFull *o) {
    if (o->ctrl.cur & CTRL_BACK) {
        Char_StartActionSub(o, 1, 0x9, 1);
        return 1;
    }
    return 0;
}

/* With forward held, goes back to step 0xC at sub-step 1. Returns 1 when it did. Name: worked out from what it does.
   When it runs: from the check of steps 0xD and 0xE (Char_ChooseActionSteps0D0E).

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_ResumeStep0C(DrawObjFull *o) {
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartActionSub(o, 1, 0xC, 1);
        return 1;
    }
    return 0;
}

/* The control check of step 0x24: using an item at a spot, where the server must agree (online).

   What the player sees: the character puts the item in hand away and can turn with left and right while the game
   waits; then it goes on to step 0x25.
   When the game runs it: once a frame in step 0x24 (Item_UseAtSpotWithServer starts it).
   In: o, the character. Out: 1 when zones or idle took over, else 0. Steps, by sub-step 1:
     every frame  zones and idle first; turn with the buttons (turn_actor_yaw_to_stick_heading); once the item in hand
                  is the one being used, put it away
     0            ask the server (message 2 about the item)
     0xA          wait for run (0x10) to be pressed; then send message 1, start a 1200-frame wait (20 seconds) and go
                  on to 0x14
     0x14         online only: the server's answer to this request. 1 (yes): the item is taken out of the room and step
                  0x25 starts. 2 (no), or no answer within the wait: back to 0xA
   Name: worked out from what it does.
   Code note: sub-step 0xA runs on into 0x14.

   Games: File 1 only.
   Versions: Japanese. */
s32 wait_for_item_action_confirmation(DrawObjFull *o) {
    u8 held;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    turn_actor_yaw_to_stick_heading(o);
    /* the item in hand is the one being used: put it away (match: the item is copied inside the test; reading the
       member twice compiles to other bytes) */
    if ((held = o->handItem) && held == o->useItem) {
        o->itemEvents |= 0x40;
        ItemSlot_PutAway(o->handItem);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->serverAnswer = 0;
        clear_answer_and_send_item_message(o, 2, o->useItem);
        break;
    case 0xA:
        if (o->ctrl.pressed & CTRL_RUN) {
            o->act[2] = 0x14;
            o->timer3 = 0x4B0;
            clear_answer_and_send_item_message(o, 1, o->useItem);
        }
    case 0x14:
        if (is_session_submode_1_or_2() != 1) {
            break;
        }
        if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
            o->serverAnswer = 0;
        }
        switch (o->serverAnswer) {
        case 1:
            Item_RemoveFromRoomForActor(o, 0, o->useItem);
            Char_StartAction(o, 1, 0x25);
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            break;
        case 2:
            o->act[2] = 0xA;
            break;
        default:
            if (o->timer3 != 0) {
                o->timer3 -= 1;
            }
            if (o->timer3 == 0) {
                o->act[2] = 0xA;
            }
            break;
        }
        o->serverAnswer = 0;
        break;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* While the player steers with the stick (status bit 0x2000), a held turn button (right 8, left 4) starts the turn on
   the spot of step set `dir` at sub-step 1, so the turn carries on. Returns 1 when it did. Name: worked out from what
   it does.

   How the games differ: File 2's copy is in action_checks_f2.c (its bit is 0x800000).

   Games: File 1 only.
   Versions: Japanese. */
s32 resume_turn_step_from_held_button(DrawObjFull *o, u8 dir) {
    u32 f;

    if (!(o->status & 0x2000)) {
        return 0;
    }
    f = o->ctrl.cur;
    if (f & CTRL_RIGHT) {
        Char_StartActionSub(o, 1, gWalkStepSets[dir].s[1], 1);
        return 1;
    }
    if (f & CTRL_LEFT) {
        Char_StartActionSub(o, 1, gWalkStepSets[dir].s[2], 1);
        return 1;
    }
    return 0;
}

/* Ends step 0xC. With forward let go, a character in danger, or on a floor of kind 1, stands (sub-step 1 set to 0xFF);
   otherwise it starts the stop (step 0x32). With forward held but run let go it also starts step 0x32. Returns 1 when
   it did. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckStep0CEnd(DrawObjFull *o) {
    u32 f = o->ctrl.cur;

    if (!(f & CTRL_FORWARD)) {
        if (o->condition >= CONDITION_DANGER) {
            o->act[2] = 0xFF;
            return 1;
        }
        if (o->floorKind == 1) {
            o->act[2] = 0xFF;
            return 1;
        }
        Char_StartAction(o, 1, 0x32);
        return 1;
    }
    if (!(f & CTRL_RUN)) {
        Char_StartAction(o, 1, 0x32);
        return 1;
    }
    return 0;
}
