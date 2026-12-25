// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > struggle > action_three_default_and_step_two_flag.c */
/* The control checks of action 3 (being hurt): what a hurt character's controls can do beside each step. File 2's
   runner is in motion_events_by_kind_f2.c.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "model.h"
#include "gamedecl.h"
#include "enemy_update.h"
#include "player_movement.h"
#include "game_player_struggle_decls.h"
s32 actor_action_three_step_two_flag(DrawObjFull *o);

/* The empty control check of most hurt steps: does nothing and answers 0. Name: worked out from what it does.

   How the games differ: File 2's is func_00567830.

   Games: File 1 only.
   Versions: Japanese. */
s32 actor_action_three_default_zero_stub(DrawObjFull *o) {
    return 0;
}

#ifdef VERSION_F1
/* The control checks of a hurt character: beside each step of action 3 it runs that step's check. Most steps have
   none; while getting up (steps 0x10 and 0x11) the character may act again once the animation allows it
   (actor_action_three_step_two_flag); step 0x46 (thrown forwards) turns a special item in hand into what it becomes
   (Char_TransformHeldItem).
   Runs every frame while the character is in action 3 (entry 3 of the control-check table D_006DEC90), beside the
   step itself. First, a pending animation change from outside is put back (flag 4) for the step to take, and the
   check ends; a zone that takes the character (Char_CheckZonesAndIdle) ends it too. In: o, the character. Out:
   nothing.
   Name: worked out from what it does.

   How the games differ: File 2's runner is func_00567840 (motion_events_by_kind_f2.c), with an extra call
   (func_00631CE0) before the zones.

   Games: File 1 only.
   Versions: Japanese. */
void Char_RunAction3Step(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->flags |= 4;
        return;
    }
    if (Char_CheckZonesAndIdle(o)) {
        return;
    }
    switch (o->act[1]) {
    case 0x0:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x1:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x2:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x3:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x4:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x5:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x6:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x7:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x8:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x9:
        actor_action_three_default_zero_stub(o);
        break;
    case 0xA:
        actor_action_three_default_zero_stub(o);
        break;
    case 0xB:
        actor_action_three_default_zero_stub(o);
        break;
    case 0xC:
        actor_action_three_default_zero_stub(o);
        break;
    case 0xD:
        actor_action_three_default_zero_stub(o);
        break;
    case 0xE:
        actor_action_three_default_zero_stub(o);
        break;
    case 0xF:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x10:
        actor_action_three_step_two_flag(o);
        break;
    case 0x11:
        actor_action_three_step_two_flag(o);
        break;
    case 0x12:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x13:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x14:
        actor_action_three_step20_zero_stub(o);
        break;
    case 0x15:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x40:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x41:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x42:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x43:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x44:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x45:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x46:
        Char_TransformHeldItem(o);
        break;
    case 0x47:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x48:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x49:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x4A:
        actor_action_three_default_zero_stub(o);
        break;
    default:
        actor_action_three_default_zero_stub(o);
        break;
    }
}
#endif

/* Lets a character that is getting up act again: in piece 2, once its animation has passed both marks 0x80 and
   0x40 (motionPassed), it gets two seconds in which it cannot be hit (120 frames at 60 a second), marks 0x20, goes
   back to standing (action 1, step 0) and runs that action at once. Answers 1 when it did, else 0.
   Runs as the control check of action 3 steps 0x10 and 0x11 (getting up); you see the character's controls come back
   before the get-up animation ends. In: o, the character.
   Name: worked out from what it does.
   Code note (match): a switch, as its branches to the shared return show.

   Games: Both games.
   Versions: Japanese. */
s32 actor_action_three_step_two_flag(DrawObjFull *o) {
    switch (o->act[2]) {
    case 2:
        if ((o->motionPassed & 0x80) && (o->motionPassed & 0x40)) {
            o->noHitTimer = gOptions.halfRate != 0 ? 0x3CU : 0x78U;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}
