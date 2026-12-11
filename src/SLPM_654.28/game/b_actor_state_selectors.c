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

/* An actor as its held-object hit reaction sees it. */
typedef struct HeldHitActor {
    u8 pad0[8];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 padC[0x10 - 0xC];
    s16 unk10;              /* 0x010 */
    u8 pad12[0x32 - 0x12];
    u8 unk32;               /* 0x032 */
    u8 pad33[0x115 - 0x33];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x11C - 0x116];
    void *held;             /* 0x11C */
    u8 pad120[0x140 - 0x120];
    u8 unk140;              /* 0x140: how it was hit */
    u8 handler;             /* 0x141: its entry in D_006F74F0 */
    u8 pad142[0x544 - 0x142];
    s16 hp;                 /* 0x544 */
    u8 pad546[0xB1F - 0x546];
    u8 behind;              /* 0xB1F */
    u8 padB20[0xB98 - 0xB20];
    u8 set;                 /* 0xB98 */
} HeldHitActor;

typedef struct {
    s16 v;
    u8 pad[0x5E];
} HitRow60;

extern void (*D_006F74F0[])(HeldHitActor *, s32);
extern HitRow60 D_0071A04C[];
extern void *D_0023BFA8;
extern u8 D_0023BF7C;
void *Thing_GetHeldObject(HeldHitActor *t);
u16 return_cached_target_bearing_relative(HeldHitActor *t, void *o);
s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(HeldHitActor *t, void *o, s16 lim);
void clear_class_zero_actor_d2c_word_candidate(void *o);
void Player_CountHit(void *o);

/* Takes the held object, applies its damage and enters the hit reaction its strength selects. Returns 0 when it kills. */
s32 func_0069BBE0(HeldHitActor *t) {
    s8 result;

    D_0023BFA8 = Thing_GetHeldObject(t);
    t->held = D_0023BFA8;
    t->behind = (u16)((u32)(u16)(return_cached_target_bearing_relative(t, D_0023BFA8) & 0xC000) >> 14);
    t->unk10 = 8 / D_0023BF7C;
    t->flags115 |= 1;
    result = apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, D_0023BFA8, 1000);
    D_006F74F0[t->handler](t, 0x1A);
    D_0071A04C[t->set].v = t->hp;
    clear_class_zero_actor_d2c_word_candidate(D_0023BFA8);
    if (result == 1) {
        t->unk32 = 0xFF;
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Player_CountHit(D_0023BFA8);
        return 0;
    }
    switch (t->unk140) {
    case 0:
        break;
    case 1:
        t->act[0] = 3;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        break;
    case 2:
        t->act[0] = 3;
        t->act[1] = 2;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        break;
    }
    return 1;
}
