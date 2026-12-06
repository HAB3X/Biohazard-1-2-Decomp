#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"

void retain_actor_61c3e0_primary_five_hidden_disabled_motion_state_candidate(DrawObjFull *o);
void variant_f_hide_and_suppress_motion_terminal_action_candidate(DrawObjFull *o);

void retain_actor_61c3e0_primary_five_hidden_disabled_motion_state_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u8, 0xBBD) = 1;
    FIELD(o, u8, 0xC9E) = 1;
    o->visible = 0;
}

void variant_f_hide_and_suppress_motion_terminal_action_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u8, 0xBBD) = 1;
    FIELD(o, u8, 0xC9E) = 1;
    o->visible = 0;
    if (o->act[2] == 0) {
        o->act[2]++;
    }
}
