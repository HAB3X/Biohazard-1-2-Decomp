/* GAME.BIN (File 1 only): actor 6c, 6ce and 6edec0 state selectors: target link transitions, variant choice and transition code forwarding. */

#include "common.h"
#include "thing.h"

extern void (*D_006FFFD0[])(Thing *);
extern void (*D_006FC1C0[])(Thing *);

void func_006BBB60(Thing *t, s32 a, s32 b);
int is_session_submode_1_or_2(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);

/* Runs the handler for the actor's current phase, and ends the interaction when its partner leaves the linked
   state. */
void tick_actor_6edec0_link_interaction(Thing *t) {
    u8 *target = t->target;

    t->unk54A = 0x2C;
    if (target[0x54F] != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        func_006BBB60(t, 3, 0);
    }
    D_006FFFD0[t->act[2]](t);
}

/* Puts the actor in action 1 with substate 0 or 1, by its variant. */
void select_actor_6ce_primary_one_variant(Thing *t) {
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

/* Puts the actor in action 1 (substate 0) or action 2 (substate 1), by its variant. */
void select_actor_6ce_variant_primary_one(Thing *t) {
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

/* In an online session, sends the actor's current action record. */
void forward_actor_6f18a0_transition_code_one(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    }
}

/* Runs the actor's secondary restore handler for its current state and marks it with flag 0x100. */
void dispatch_actor_6c_secondary_restore(Thing *t) {
    D_006FC1C0[t->act[1]](t);
    t->unkC94 |= 0x100;
}

/* In an online session, sends the actor's current action record. */
void forward_actor_6f18a0_transition_one(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    }
}

/* In an online session, sends the actor's current action record. */
void forward_actor_6f18a0_one(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    }
}
