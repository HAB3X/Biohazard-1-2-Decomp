/* GAME.BIN: small functions of the actors, rooms and scripts (second pass) */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "gamedecl.h"
#include "thing.h"

typedef struct {
    u8 on;
    u8 kind;
    u8 pad2[2];
    s32 value;
} AuxBoundary;

typedef struct {
    u16 v[2];
} IdList2;

extern IdList2 D_0023AE40;
extern u8 D_00386610[];
extern u8 D_0048AEB0[];

s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, u16 *list);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want);
void select_top_two_eligible_lights(f32 *p, s32 group);
void func_00825E30(s32 a);

extern s32 D_00719590[];
extern u8 D_0023C02C;

void EvFlag_PutAsOurs(s32 id, s32 on);
void advance_actor_6d6de0_scenario_sequence_clear_substates(void *o);
void save_actor_6d6de0_transform_and_sequence(void);
s16 *find_or_claim_first_free_spk_history(s32 n);
u16 func_001ADEF0(s32 n);

/* Picks a random value from a list and returns it reduced by 0x6E, or 0. */
s32 func_00679460(Thing *t) {
    IdList2 list = D_0023AE40;
    s32 r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, list.v);

    if (r != 0) {
        r -= 0x6E;
    }
    return r;
}

/* Looks up the floor class at a position and picks the two strongest lights there. */
void sample_position_sector(f32 *p) {
    u8 sub;

    query_floor_height_and_return_class_with_local_scratch_candidate(p, &sub, 0xFF);
    select_top_two_eligible_lights(p, sub);
}

/* Turns on the auxiliary collision boundary with the given value. */
void register_auxiliary_collision_boundary(s8 kind, s32 *p) {
    AuxBoundary *b;

    switch (kind) {
    case 0:
        b = (AuxBoundary *)D_00386610;
        b->on = 1;
        b->kind = kind;
        b->value = *p;
        break;
    }
}

/* Script command: stores a byte at an index in the session byte table and runs a follow-up routine. */
s32 func_006CE2C0(s32 *args) {
    D_0048AEB0[args[0]] = args[1];
    func_00825E30(2);
    return 0;
}

/* Clears the actor's reaction selector when it plays one of a few motions. */
void clear_reaction_selector140(void *o) {
    u16 m;

    if (FIELD(o, u8, 0x148) != 2) {
        m = FIELD(o, u16, 0x1F2);
        if (m == 0x66 || (u32)(m - 0xC8) <= 1U || m == 0xD3) {
            FIELD(o, u8, 0x140) = 0;
        }
    }
}

/* When the sequence's flag is clear, sets event flag 0x7A and advances the actor's scenario sequence. */
void finish_actor_6d6de0_scenario_sequence(void *o) {
    if (FIELD(o, s8, VER(0xFCC, 0xFE8)) == 0) {
        EvFlag_PutAsOurs(0x7A, 1);
        advance_actor_6d6de0_scenario_sequence_clear_substates(o);
        save_actor_6d6de0_transform_and_sequence();
    }
}

/* Counts one more use in the selected speaker's history, up to 9999. */
void increment_selected_spk_history_counter(void) {
    s16 *e = find_or_claim_first_free_spk_history(D_00719590[0]);

    if (e != NULL) {
        e[1] = e[1] + 1;
        if (e[1] > 0x270F) {
            e[1] = 0x270F;
        }
    }
}

/* Picks a random value for a session variable and puts the actor in action 2, substate 3. */
void func_006D4330(u8 *o) {
    D_0023C02C = func_001ADEF0(1) & 0xF;
    o[8] = 2;
    o[9] = 3;
    o[10] = 0xFF;
}
