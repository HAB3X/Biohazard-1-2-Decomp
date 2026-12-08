/* GAME.BIN: script ops and small functions of the item message window and the actors. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"

extern u8 D_0023BF7C;

void *ItemPlace_SetNoGlint(s32 place, s32 on);

/* Script command: sets or clears the glint on an item place. */
s32 script_op_resource_signed_byte_adapter(s16 *args) {
    ItemPlace_SetNoGlint(args[0], FIELD(args, s8, 4));
    return 0;
}

/* Moves to the next sub-step and sets a one-second wait scaled by the frame rate. */
void initialize_first_paired_bank_wait_timer(u8 *o) {
    FIELD(o, u8, 0xA) += 1;
    FIELD(o, s16, 0x10) = 60 / D_0023BF7C;
}

/* Puts the actor in action 7, substate 1 or 0 depending on a threshold in its field at 0xAD0. */
void set_actor_primary_seven_and_substate(Thing *t) {
    t->act[0] = 7;
    if (FIELD(t, u8, 0xAD0) >= 0x10) {
        t->act[1] = 1;
    } else {
        t->act[1] = 0;
    }
}

/* Hides the actor and sets its health to zero in its first phase. */
void tick_actor_6d75d0_variant_two_terminal(Thing *t) {
    /* match: a one-case switch gives the original's branch over the return; an if does not. */
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->hp = 0;
        break;
    }
}
