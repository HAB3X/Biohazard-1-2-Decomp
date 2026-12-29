/* FILE 1 ONLY | game > player > movement > control_priority_f1.c */
/* Two of File 1's control checks for floors of kind 3 (step set 1, steps 0x4A to 0x5A; water, as a good guess:
   action_checks.c's file top says why). Each runs once a frame beside one step of action 1, from the control-check
   table D_006DDB30, and picks what a button starts.

   MoveCtrlView's pressedBtns (0xF78) is the controls' pressed word (buttons pressed this frame, ctrl.pressed) and
   heldBtns (0xF80) the held word (ctrl.cur).

   How the games differ: File 2's copy of the check of step 0x5A is in step_check_chains_f2.c. */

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
#include "batch_gameplay_step.h"
#include "movement_2_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

/* The control check of step 0x5A, the quick turn on a kind-3 floor (Char_PrioritizeControls starts it). Once the
   turn's animation (motion 0x101C) has reached frame 6, a button can cut it short. For a player, in order: an empty
   check, obstacles, the action button, zones and idle; an aim button pressed (either aim button, 0x40 or 0x400)
   starts step 0x59 (aiming); then run, back away and turn (all from the step list for kind-3 floors). With forward not
   held: while the player steers with the stick (status bit 0x2000), a held turn button turns on the spot; otherwise
   it goes back to standing (step 0x4A). Returns 1 once one starts.
   What the player sees: the quick turn can be broken off into a run, a step back, a turn or the aim.
   Name: worked out from what it does (0x101C is the motion it waits for; "release": the turn lets go of the controls
   from frame 6). */
s32 Char_StepClip101CRelease(DrawObjFull *actor) {
    MoveCtrlView *o = (MoveCtrlView *)actor;

    if (o->clip != 0x101C) {
        return 0;
    }
    if (o->frame0 < 6.0f) {
        return 0;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(actor) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(actor) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(actor) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(actor) != 0) {
        return 1;
    }
    if (o->pressedBtns & CTRL_AIM_ANY) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor); /* remember where it stands as this begins */
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckRun(actor, 1) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(actor, 1) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(actor, 1) != 0) {
        return 1;
    }
    if (!(o->heldBtns & CTRL_FORWARD)) {
        if (resume_turn_step_from_held_button(actor, 1) != 0) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The control check of step 0x4A, standing on a kind-3 floor: what a button starts there. For a player, and not while
   our own player has the map open (a value in game memory holds that player's number plus 1), in order: two empty
   checks, obstacles, the action button, zones and idle; an aim button pressed (either aim button, 0x40 or 0x400)
   starts step 0x59 (aiming); run pressed with back held (the quick turn) starts step 0x5A; then run, walk, back away
   and turn (all from the step list for kind-3 floors). Returns 1 once one starts.
   What the player sees: from standing in such a place, the buttons start the matching move; the checks run in that
   order, so the first that matches wins.
   Name: worked out from what it does (it tries the controls in order of priority). */
s32 Char_PrioritizeControls(DrawObjFull *actor) {
    MoveCtrlView *o = (MoveCtrlView *)actor;

    if (o->type != 0) {
        return 0;
    }
    if (is_locally_controlled_actor(actor) == 1 && gMapOpenPlayer[0] == o->kind + 1) {
        return 0;
    }
    if (Char_CheckNothingAfterStickFlick(actor) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(actor) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(actor) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(actor) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(actor) != 0) {
        return 1;
    }
    if (o->pressedBtns & CTRL_AIM_ANY) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor); /* remember where it stands as this begins */
        return 1;
    }
    if ((o->pressedBtns & CTRL_RUN) && (o->heldBtns & CTRL_BACK)) {
        o->act[0] = 1;
        o->act[1] = 0x5A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor); /* remember where it stands as this begins */
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckRun(actor, 1) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckWalk(actor, 1) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(actor, 1) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(actor, 1) != 0) {
        return 1;
    }
    return 0;
}
