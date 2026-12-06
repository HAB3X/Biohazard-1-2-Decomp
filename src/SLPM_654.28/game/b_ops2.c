/* GAME.BIN: script ops and small functions of the item message window and the actors. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"

extern u8 D_0023BF7C;

void *ItemPlace_SetNoGlint(s32 place, s32 on);

s32 script_op_resource_signed_byte_adapter_592df0(s16 *args) {
    ItemPlace_SetNoGlint(args[0], FIELD(args, s8, 4));
    return 0;
}

void initialize_first_paired_bank_wait_timer_from_clock_factor(u8 *o) {
    FIELD(o, u8, 0xA) += 1;
    FIELD(o, s16, 0x10) = 60 / D_0023BF7C;
}

void set_actor_primary_seven_and_substate_from_ad0_boundary_candidate(Thing *t) {
    t->act[0] = 7;
    if (FIELD(t, u8, 0xAD0) >= 0x10) {
        t->act[1] = 1;
    } else {
        t->act[1] = 0;
    }
}

void tick_actor_6d75d0_variant_two_terminal_once_candidate(Thing *t) {
    /* match: a one-case switch gives the original's branch over the return; an if does not. */
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        FIELD(t, s16, 0x544) = 0;
        break;
    }
}
