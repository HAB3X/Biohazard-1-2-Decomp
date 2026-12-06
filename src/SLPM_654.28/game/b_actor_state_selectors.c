/* GAME.BIN (File 1 only): actor 6c, 6ce and 6edec0 state selectors: target link transitions, variant choice and transition code forwarding. */

#include "common.h"
#include "thing.h"

extern void (*D_006FFFD0[])(Thing *);
extern void (*D_006FC1C0[])(Thing *);

void func_006BBB60(Thing *t, s32 a, s32 b);
int is_session_submode_1_or_2(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);

void tick_actor_6edec0_link_interaction_substate_dispatch_candidate(Thing *t) {
    u8 *target = t->target;

    t->unk54A = 0x2C;
    if (target[0x54F] != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        func_006BBB60(t, 3, 0);
    }
    D_006FFFD0[t->act[2]](t);
}

void select_actor_6ce_primary_one_variant_secondary_candidate(Thing *t) {
    if (t->unk4 == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    } else {
        t->act[0] = 1;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    }
}

void select_actor_6ce_variant_primary_one_or_two_candidate(Thing *t) {
    if (t->unk4 == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    } else {
        t->act[0] = 2;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    }
}

void forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_0068EAB0(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, FIELD(t, s8, 0xC36));
    }
}

void dispatch_actor_6c_secondary_restore_handler_then_mark_flag100_candidate(Thing *t) {
    D_006FC1C0[t->act[1]](t);
    FIELD(t, s32, 0xC94) |= 0x100;
}

void forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_0069BD60(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, FIELD(t, s8, 0xC36));
    }
}

void forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_006C42C0(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, FIELD(t, s8, 0xC36));
    }
}
