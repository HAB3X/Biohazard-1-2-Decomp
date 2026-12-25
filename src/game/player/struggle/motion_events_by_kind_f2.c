/* FILE 2 ONLY | game > player > struggle > motion_events_by_kind_f2.c */
/* File 2's control checks of action 3 (being hurt). File 1's are in action_three_default_and_step_two_flag.c.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "motionm.h"
#include "game_player_struggle_f2_decls.h"
s32 Char_TakeMotionChange(void *o);
s32 Char_CheckZonesAndIdle(void *o);
s32 func_00567830(void *t);
s32 func_00568030(void *t);
s32 actor_action_three_step_two_flag(void *t);
s32 Char_TransformHeldItem();

/* The control checks of a hurt character (action 3: being hit, knocked down, getting up): beside each step of action 3
   it runs that step's check. Most steps share func_00567830, which does nothing; while getting up (steps 0x10 and 0x11)
   the character may act again once the animation allows it (actor_action_three_step_two_flag); step 0x14 has its own,
   also empty (func_00568030); step 0x46 (thrown forwards) turns a special item in hand into what it becomes
   (Char_TransformHeldItem).
   What the player sees: while hurt the controls do nothing, until the get-up lets the character move again.
   Runs every frame while the character is in action 3 (entry 3 of File 2's control-check table D_006DEC90), beside
   the step itself. First, a pending animation change from outside is put back (mark 4 in its flags, unkBBC) for the
   step to take, and the check ends; then the code at 0x00631CE0 (not in C yet) runs: for this machine's own player,
   when its weapon has flag 8 in gWeapons and shots were counted, it sends the count of shots used to the other
   players' machines (update kind 6) and clears it. A zone action or lean (Char_CheckZonesAndIdle) then ends the
   check. The step is read as unk9 (act[1], byte 9).
   In: t, the character. Out: nothing.

   How the games differ: File 1's is Char_RunAction3Step, without func_00631CE0.

   Games: File 2 only.
   Versions: Japanese. */
void func_00567840(MotionActor *t) {
    if (Char_TakeMotionChange(t)) {
        t->unkBBC |= 4; /* mark 4 in its flags: the animation change waits for the step to take it */
        return;
    }
    func_00631CE0(t); /* send our player's count of shots used, when there is one */
    if (Char_CheckZonesAndIdle(t)) {
        return;
    }
    switch (t->unk9) {
    case 0:
        func_00567830(t);
        break;
    case 1:
        func_00567830(t);
        break;
    case 2:
        func_00567830(t);
        break;
    case 3:
        func_00567830(t);
        break;
    case 4:
        func_00567830(t);
        break;
    case 5:
        func_00567830(t);
        break;
    case 6:
        func_00567830(t);
        break;
    case 7:
        func_00567830(t);
        break;
    case 8:
        func_00567830(t);
        break;
    case 9:
        func_00567830(t);
        break;
    case 0xA:
        func_00567830(t);
        break;
    case 0xB:
        func_00567830(t);
        break;
    case 0xC:
        func_00567830(t);
        break;
    case 0xD:
        func_00567830(t);
        break;
    case 0xE:
        func_00567830(t);
        break;
    case 0xF:
        func_00567830(t);
        break;
    case 0x10:
        actor_action_three_step_two_flag(t);
        break;
    case 0x11:
        actor_action_three_step_two_flag(t);
        break;
    case 0x12:
        func_00567830(t);
        break;
    case 0x13:
        func_00567830(t);
        break;
    case 0x14:
        func_00568030(t);
        break;
    case 0x15:
        func_00567830(t);
        break;
    case 0x16:
        func_00567830(t);
        break;
    case 0x40:
        func_00567830(t);
        break;
    case 0x41:
        func_00567830(t);
        break;
    case 0x42:
        func_00567830(t);
        break;
    case 0x43:
        func_00567830(t);
        break;
    case 0x44:
        func_00567830(t);
        break;
    case 0x45:
        func_00567830(t);
        break;
    case 0x46:
        Char_TransformHeldItem(t);
        break;
    case 0x47:
        func_00567830(t);
        break;
    case 0x48:
        func_00567830(t);
        break;
    case 0x49:
        func_00567830(t);
        break;
    case 0x4A:
        func_00567830(t);
        break;
    case 0x4B:
        func_00567830(t);
        break;
    case 0x4C:
        func_00567830(t);
        break;
    case 0x4D:
        func_00567830(t);
        break;
    case 0x4E:
        func_00567830(t);
        break;
    case 0x4F:
        func_00567830(t);
        break;
    case 0x50:
        func_00567830(t);
        break;
    case 0x51:
        func_00567830(t);
        break;
    case 0x52:
        func_00567830(t);
        break;
    case 0x53:
        func_00567830(t);
        break;
    case 0x54:
        func_00567830(t);
        break;
    case 0x55:
        func_00567830(t);
        break;
    default:
        func_00567830(t);
        break;
    }
}
