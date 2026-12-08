/* GAME.BIN: small resource, claim and actor helpers (run 10). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

typedef struct {
    u8 pad0[4];
    u8 unk4;
    s8 unk5;
    u8 unk6;
    u8 pad7;
    u8 unk8;
    u8 pad9[0x57];
    s32 unk60;
    u8 pad64[4];
    s32 unk68;
    u8 pad6C[4];
    u16 unk70;
} TimedClaimWork;

typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0xFEC];
    u8 unkFF0;
} TimedClaimOwner;

void claim_timed_slot(s32 slot, s32 a, s32 b, s32 owner);
s32 classify_timed_claim_slot_with_explicit_owner_fallback(s32 slot, s32 owner);
void request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(u16 text, s32 life, s32 delay);

/* match: the claim slot is read into a local before the first test (the original loads it in the branch delay slot). */
void func_00571820(TimedClaimWork *w, TimedClaimOwner *p) {
    s32 slot = w->unk68;

    if (w->unk5 == 0) {
        claim_timed_slot(slot, 1, 300, p->unk3);
        w->unk5++;
        w->unk8 = 1;
        return;
    }
    switch (classify_timed_claim_slot_with_explicit_owner_fallback(slot, p->unk3)) {
    case 0:
        w->unk4 = 2;
        w->unk5 = 0;
        if (p->unkFF0 == 0) {
            if (w->unk60 == 10) {
                request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(w->unk70, 0x3C, 0);
            }
        }
        break;
    case 1:
        w->unk4 = 3;
        w->unk6 = 1;
        break;
    case 2:
        break;
    }
}

s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);

/* match: case 0x21 falls into default. */
s32 actor_action_one_primary_state1a_phase_gated_transition(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0x15:
        if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
            return 1;
        }
    case 0x20:
    case 0x21:
        if (FIELD(o, u32, VER(0xF78, 0xF88)) & 0x20) {
            o->act[0] = 1;
            o->act[1] = 0x1B;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    default:
        return 0;
    }
}

typedef struct {
    s16 ids[16];
    void *parts[16];
} PartTab;

s32 apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate(Obj250L *e, void *part, s16 id);

void func_005426E0(Obj250L *e) {
    PartTab *t;
    s32 i;
    s32 id;

    e->unk50 = *e->mtx;
    flvecApplyMat33(e->ofs, (f32 *)((u8 *)e + 0xD8), (f32 *)e->mtx);
    if (e->unkE < 0) {
        e->unkE = e->unk240;
        e->unk10 = 0;
    }
    t = (PartTab *)e->partIds;
    for (i = 0; i < e->nparts; i++) {
        id = t->ids[i];
        e->unkF4[i] = apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate(e, t->parts[i], id);
    }
    e->unkE -= 2;
    e->unk10 += 2;
}

typedef struct {
    u8 pad0[0x34];
    s16 unk34;
} EffectPart;

/* match: s32 local for the s16 part id (loaded before the part pointer), declaration order from perm2. */
void update_effect_subrecords_candidate(Obj250L *e) {
    PartTab *t;
    s32 id;
    EffectPart *p;
    s32 i;

    if (e->unkE < 0) {
        e->unkE = e->unk240;
        e->unk10 = 0;
    }
    t = (PartTab *)e->partIds;
    for (i = 0; i < e->nparts; i++) {
        id = t->ids[i];
        p = t->parts[i];
        e->unkF4[i] = apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate(e, p, id);
        p->unk34 += FIELD(e, s16, 0x9C);
    }
    e->unkE -= 2;
    e->unk10 += 2;
}

s32 is_session_submode_1_or_2(void);
u16 Char_GetNetId(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

/* match: a one-case switch for the `type == 0` test. */
void update_cooperation_request_fields_and_optional_notify_candidate(DrawObjFull *o, DrawObjFull *who) {
    if (is_session_submode_1_or_2() == 1 && o->type != 1) {
        switch (o->type) {
        case 0:
            o->unkC64 = 2;
            o->unkC65 = 2;
            o->unkC66 = Char_GetNetId(who);
            serialize_actor_state_message_candidate(o, 8);
            break;
        }
    }
    o->unkC64 = 0;
    o->unkC65 = 0;
    o->unkC66 = Char_GetNetId(who);
}

extern u8 D_003967D6[][0x3C];
void func_34B330(u16 id);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *o);
void ItemSlot_UseUp(u8 i);

void remove_compact_and_destroy_actor_resource_candidate(DrawObjFull *o, u16 slot) {
    if (o != NULL) {
        if (is_locally_controlled_actor_candidate(o) == 1) {
            func_34B330(*(u16 *)D_003967D6[slot]);
        }
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, slot);
        Char_TidyItems(o);
        ItemSlot_UseUp(slot);
    }
}

extern s32 D_006D8C40[];
extern u8 D_0023BF7C;
u16 func_001ADEF0(s32 n);
s16 func_00603480(void);

/* match: the unused read of act[2] stays only as a volatile read; both callee twins are static so the callers keep their registers. */
static void variant_e_transition_field_reads_without_state_mutation(Thing *t) {
    if (FIELD(t, s32, 0x24) != 0) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

static void variant_e_transition_field_reads_without_state_mutation_candidate_005CC190(Thing *t) {
    if (FIELD(t, s32, 0x24) != 0) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

void reset_actor_5fa_state_counters_and_seed_primary_one_wait_candidate(Thing *t) {
    t->unkE = 0;
    FIELD(t, s16, 0xC) = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = D_006D8C40[func_001ADEF0(1) & 7];
            break;
        case 1:
            t->unkE = func_00603480();
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
    variant_e_transition_field_reads_without_state_mutation_candidate_005CC190(t);
}

void initialize_variant_e_transition_counters_candidate(Thing *t) {
    t->unkE = 0;
    FIELD(t, s16, 0xC) = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 8:
            t->unkE = ((func_001ADEF0(1) % 9) + 2) * 60 / D_0023BF7C;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
    variant_e_transition_field_reads_without_state_mutation(t);
}

extern u8 D_00341EB0[];
extern u8 D_0036397C[];
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
void initialize_fixed_room_work_positions_then_scroll_z_and_periodically_wrap(Obj250L *e);

#ifdef VERSION_F2
extern u8 func_00341EB0[];
#endif
void allocate_eight_moving_work_variants_only_in_scenario1_room17(u8 variant) {
    s32 i;
    Obj250L *e;

    if (D_00306590.unk1A == 1 && D_00306590.unk1C == 0x17 && D_0023BDC0 >= 8) {
        for (i = 0; i < 8; i++) {
            e = func_00620280(NULL, 1, 0);
            if (e == NULL) {
                break;
            }
            e->unk0 = 1;
            e->unk4 = i;
            e->unk30 = i;
            FIELD(e, u8, 0x1FE) = variant;
            e->update = initialize_fixed_room_work_positions_then_scroll_z_and_periodically_wrap;
#ifdef VERSION_F2
            e->draw = func_00341EB0;
#else
            e->draw = D_00341EB0;
#endif
            e->unk1F4 = D_0036397C;
        }
    }
}

extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];

/* match: the local player index is the left operand of the kind test (`me != p->kind`). */
s32 condition_compare_enabled_other_actor_count_in_local_actor_room_candidate(TalkCond *c) {
    u8 n = 0;
    u8 i;
    u8 me = D_0048BF7D[0];
    u16 *room = &D_00476DD0[me].unk1E2;
    DrawObjFull *p;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        if (p->active != 0 && p->visible != 0 && me != p->kind && p->unk1E2 == *room) {
            n++;
        }
    }
    switch (c->not) {
    case 0:
        return n == c->val;
    case 1:
        return n != c->val;
    case 2:
        return n < c->val;
    case 3:
        return n > c->val;
    case 4:
        return n <= c->val;
    case 5:
        return n >= c->val;
    default:
        return 0;
    }
}

void seed_actor_60bd20_motion_variant_from_rng_range_or_nibbles_candidate(Thing *t);

void func_005DD730(Thing *t) {
    t->unkE = 0;
    FIELD(t, s16, 0xC) = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 1:
        case 2:
            t->unkE = func_00603480();
            break;
        case 3:
        case 5:
        case 6:
            t->unkE = (func_001ADEF0(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 4:
            t->unkE = (func_001ADEF0(1) % 0x1E + 0x1E) / D_0023BF7C;
            break;
        case 7:
            t->unkE = (func_001ADEF0(1) % 0x3C + 0x3C) / D_0023BF7C;
            break;
        }
        break;
    case 3:
        if (t->act[1] == 0) {
            t->unkE = func_001ADEF0(1) % 3;
        }
        break;
    }
    seed_actor_60bd20_motion_variant_from_rng_range_or_nibbles_candidate(t);
}

s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 p);
void seed_actor_action_variant_from_rng_or_cached_bearing_sign_candidate(Thing *t);

/* match: the unkC halfword is written through a cast of the byte pair (`*(s16 *)t->unkC`), which avoids an address register. */
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 1:
        case 7:
        case 9:
            t->unkE = (func_001ADEF0(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 12:
            t->unkE = (func_001ADEF0(1) % 0xB4 + 0x78) / D_0023BF7C;
            *(s16 *)t->unkC = FIELD(t, s16, 0x12);
            break;
        case 4:
        case 5:
            t->unkE = (func_001ADEF0(1) % 0x1E0 + 0x78) / D_0023BF7C;
            break;
        case 0:
        case 10:
        case 11:
            t->unkE = func_001ADEF0(1) % 3 + 1;
            break;
        }
        break;
    case 4:
        if (t->act[1] == 1) {
            if (FIELD(t, s16, 0x544) > 0) {
                t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, FIELD(t, u8, 0xC2A));
            } else {
                t->unkE = -1;
            }
        }
        break;
    }
    seed_actor_action_variant_from_rng_or_cached_bearing_sign_candidate(t);
}

void clear_actor_60f710_timers_and_seed_primary_one_secondary_countdowns_candidate(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
            t->unkE = ((func_001ADEF0(1) & 3) * 60 + 0x78) / D_0023BF7C;
            break;
        case 2:
            *(s16 *)t->unkC = 0x3C / D_0023BF7C;
            t->unkE = ((func_001ADEF0(1) & 3) * 60 + 0x3C) / D_0023BF7C;
            break;
        case 3:
            *(s16 *)t->unkC = 0x3C / D_0023BF7C;
            t->unkE = 0x78 / D_0023BF7C;
            break;
        case 4:
            *(s16 *)t->unkC = 0x3C / D_0023BF7C;
            t->unkE = 0x168 / D_0023BF7C;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
}

void initialize_variant_f_turn_or_effect_nibble_phase_byte_candidate(Thing *t);

/* match: the unkC halfword is written through a cast of the byte pair. */
void func_005B7E40(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
        case 4:
            t->unkE = (func_001ADEF0(1) % 0x12C + 0x12C) / D_0023BF7C;
            break;
        case 2:
        case 6:
            t->unkE = (func_001ADEF0(1) % 0x3C + 0x1E) / D_0023BF7C;
            break;
        case 3:
            t->unkE = (func_001ADEF0(1) % 0x3C + 0x3C) / D_0023BF7C;
            break;
        case 5:
            t->unkE = (func_001ADEF0(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 7:
        case 8:
            t->unkE = (func_001ADEF0(1) % 0x3C) / D_0023BF7C;
            break;
        }
        break;
    case 2:
        if (t->act[1] == 0) {
            t->unkE = func_001ADEF0(1) % 0x64 + 0x64;
        }
        break;
    case 5:
        if (t->act[1] == 8) {
            t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, FIELD(t, u8, 0xC2A));
        }
        break;
    }
    initialize_variant_f_turn_or_effect_nibble_phase_byte_candidate(t);
}

typedef struct {
    s16 v[8];
} Delays8;

extern Delays8 D_006D7020;
void randomize_actor_6d_phase_b_for_state_one_two_candidate_0059F1A0(Thing *t);

void func_0059F200(Thing *t) {
    Delays8 tbl;

    t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            tbl = D_006D7020;
            t->unkE = tbl.v[func_001ADEF0(1) & 7];
            break;
        case 2:
        case 4:
        case 7:
            t->unkE = (func_001ADEF0(1) % 0x3C + 0x1E) / D_0023BF7C;
            break;
        case 5:
            t->unkE = (func_001ADEF0(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 3:
            t->unkE = (func_001ADEF0(1) % 0x12C + 0x12C) / D_0023BF7C;
            break;
        }
        break;
    case 4:
        if (t->act[1] < 8) {
            if ((t->act[1] & 1) == 0) {
                t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, FIELD(t, u8, 0xC2A));
            }
        }
        break;
    }
    randomize_actor_6d_phase_b_for_state_one_two_candidate_0059F1A0(t);
}

void randomize_actor_family_secondary_variant_for_selected_states_candidate(Thing *t);

/* match: a one-sided case list in the original's compare order (2 and 5 last); the unkE store of the countdown families matches without tricks. */
void func_0057D780(Thing *t) {
    t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = (func_001ADEF0(1) & 1) + 1;
            break;
        case 1:
            t->unkE = (func_001ADEF0(1) % 0x12C + 0x12C) / D_0023BF7C;
            break;
        case 4:
            t->unkE = (func_001ADEF0(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 2:
        case 5:
            t->unkE = (func_001ADEF0(1) % 0x78 + 0x3C) / D_0023BF7C;
            break;
        }
        break;
    case 4:
        if (t->act[1] == 0 || t->act[1] == 3 || t->act[1] == 6) {
            if (FIELD(t, s16, VER(0x544, 0x540)) > 0) {
                t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, FIELD(t, u8, VER(0xC2A, 0xC47)));
            } else {
                t->unkE = -1;
            }
        }
        break;
    }
    randomize_actor_family_secondary_variant_for_selected_states_candidate(t);
}

void seed_actor_61c3e0_phase_variant_by_action_and_bearing_candidate(Thing *t);

void func_005F0900(Thing *t) {
    t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
        case 5:
            t->unkE = (func_001ADEF0(1) % 0x1E0 + 0x78) / D_0023BF7C;
            break;
        case 2:
            t->unkE = (func_001ADEF0(1) & 1) + 2;
            break;
        case 3:
            t->unkE = (func_001ADEF0(1) % 0xF + 0xF) / D_0023BF7C;
            break;
        case 4:
        case 10:
            t->unkE = (func_001ADEF0(1) % 0x1E + 0x1E) / D_0023BF7C;
            break;
        case 6:
        case 11:
        case 13:
            t->unkE = (func_001ADEF0(1) % 0x3C + 0x3C) / D_0023BF7C;
            break;
        case 7:
        case 9:
        case 12:
            t->unkE = (func_001ADEF0(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 19:
            t->unkE = (func_001ADEF0(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        }
        break;
    case 4:
        if (t->act[1] == 3 || t->act[1] == 7) {
            if (FIELD(t, s16, 0x544) > 0) {
                t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, FIELD(t, u8, 0xC2A));
            } else {
                t->unkE = -1;
            }
        }
        break;
    }
    seed_actor_61c3e0_phase_variant_by_action_and_bearing_candidate(t);
}

void func_00629130(Thing *t);

void func_00629340(Thing *t) {
    t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 2:
        case 4:
        case 6:
        case 10:
        case 11:
            t->unkE = (func_001ADEF0(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 3:
        case 5:
        case 7:
        case 8:
            t->unkE = (func_001ADEF0(1) % 0x3C + 0x3C) / D_0023BF7C;
            break;
        case 9:
            t->unkE = (func_001ADEF0(1) % 0x1E + 0x1E) / D_0023BF7C;
            break;
        case 17:
            t->unkE = (func_001ADEF0(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 18:
            t->unkE = (func_001ADEF0(1) % 0x12C + 0x12C) / D_0023BF7C;
            break;
        }
        break;
    case 2:
        if (t->act[1] == 1 || t->act[1] == 2) {
            t->unkE = (func_001ADEF0(1) % 0x5A) / D_0023BF7C;
        }
        break;
    case 4:
        if (t->act[1] == 0 || t->act[1] == 3) {
            if (FIELD(t, s16, 0x544) > 0) {
                t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, FIELD(t, u8, 0xC2A));
            } else {
                t->unkE = -1;
            }
        }
        break;
    case 5:
        if (t->act[1] == 6) {
            t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, FIELD(t, u8, 0xC2A));
        }
        break;
    }
    func_00629130(t);
}

typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[4];
    u8 priority;        /* 0x05 */
    u8 unk6[2];
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 unkC;           /* 0x0C */
    s16 unkE;           /* 0x0E */
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12 */
    void (*onKill)(void); /* 0x14 */
    u8 unk18[0x70 - 0x18];
    f32 unk70;          /* 0x70 */
    f32 unk74;          /* 0x74 */
} SpkTextTask;

extern u8 D_0048BF9A[];
extern u8 D_00476DC4[];
extern SpkTextTask *D_00476DC0[];
void *create_callback_task(void *owner, void *fn);
void tick_delayed_spk_text_display_then_cancel_or_delete_task_candidate(void);
void clean_text_bank_entries_or_single_resolved_text_key_candidate(s32 a, s32 b);

void request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(s16 a, u8 b, s16 c, s16 d, u8 prio) {
    SpkTextTask *t;

    if (D_0048BF9A[0] != 0) {
        if (D_00476DC4[0] < prio) {
            return;
        }
        t = D_00476DC0[0];
        if (t->active != 0 && t->onKill == tick_delayed_spk_text_display_then_cancel_or_delete_task_candidate) {
            clean_text_bank_entries_or_single_resolved_text_key_candidate(t->unkE, t->unk12);
            t->step = 2;
            D_0048BF9A[0] = 0;
        }
    }
    t = create_callback_task(NULL, tick_delayed_spk_text_display_then_cancel_or_delete_task_candidate);
    if (t == NULL) {
        return;
    }
    D_00476DC0[0] = t;
    D_0048BF9A[0] = 1;
    t->priority = prio;
    D_00476DC4[0] = prio;
    t->unkC = d;
    t->unkE = b;
    t->unk10 = c;
    t->unk12 = a;
    t->unk70 = 64.0f;
    t->unk74 = 380.0f;
}

typedef struct {
    u16 flags;
    u8 unk2[10];
} RoomFlagWord;

typedef struct {
    u8 unk0[5];
    u8 unk5;
    u8 slot;            /* 0x06 */
    u8 unk7[0x28 - 7];
    s32 unk28;
    u8 unk2C[4];
    u8 pose[4];         /* 0x30 */
} PoseTask;

extern RoomFlagWord D_0048AFB4[];
extern u16 D_003065AC[];
extern u8 D_00472F10[];
Zone *Zone_FindDoor(u8 id);
void func_00682800(void);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);

/* match: `slot` is an s32 that the original leaves unset for door kinds other than 0 and 2; the clear mask is `(u16)~(1 << bit)`. */
void set_room_flag_channel_two_and_create_current_object_pose_task(u8 room, u8 bit, s32 on) {
    Zone *z;
    PoseTask *t;
    s32 slot;

    if (on) {
        D_0048AFB4[room].flags |= 1 << bit;
    } else {
        D_0048AFB4[room].flags &= (u16)~(1 << bit);
    }
    if (room == D_003065AC[0]) {
        z = Zone_FindDoor(bit);
        if (z != NULL) {
            switch (z->kind) {
            case 0:
                slot = (u8)z->unk4C;
                break;
            case 2:
                slot = (u8)z->unk44;
                break;
            }
            if ((t = create_callback_task(NULL, func_00682800)) != NULL) {
                bind_model_slot_to_external_pose_and_copy_current_pose(slot, t->pose);
                t->slot = slot;
                t->unk28 = 0;
                t->unk5 = D_00472F10[(u8)slot];
            }
        }
    }
}

typedef struct {
    u8 v;               /* 0x06: the sound it fires with */
    u8 pad[0x44 - 1];
} WeaponSoundByte;

extern WeaponSoundByte D_006E5946[];
s8 func_00584800(u8 i);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);

/* match: the byte store at +0x116 goes through an integer address (a repeated FIELD() makes an address register). */
void replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect(DrawObjFull *o) {
    s8 w = func_00584800(o->kind);

    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
        break;
    case 1:
        o->act[0]++;
        if (FIELD(o, u8, 0x116) != 0 && ((FIELD(o, u8, 0x117) != 0xFF && FIELD(o, u8, 0x118) != 0xFF) || (FIELD(o, u8, 0x119) != 0xFF && FIELD(o, u8, 0x11A) != 0xFF))) {
            *(u8 *)((s32)o + 0x116) = 0;
            FIELD(o, u8, 0x115) |= 1;
            FIELD(o, s16, 0x12) = 1;
        } else {
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, D_006E5946[w].v + 0x100, 0);
        }
        break;
    }
}
