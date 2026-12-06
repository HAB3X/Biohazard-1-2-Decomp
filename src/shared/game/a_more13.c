/* GAME.BIN: small dispatchers, resource and actor helpers (run 9). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"

s32 initialize_record_route_work_phase_from_flags_candidate(void *a, void *b);
s32 advance_record_route_work_phase_and_select_next_segment_candidate(void *a, void *b);

s32 dispatch_optional_pair_handler_candidate_00543300(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = advance_record_route_work_phase_and_select_next_segment_candidate(a, b);
            break;
        }
    }
    return r;
}

s32 dispatch_optional_pair_handler_candidate_0058A9E0(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = advance_record_route_work_phase_and_select_next_segment_candidate(a, b);
            break;
        }
    }
    return r;
}

s8 consume_or_transform_resource_by_template_flags_candidate(DrawObjFull *o, s32 slot);
void route_resource_operation_state_message_candidate(u16 a, u8 b, u8 c);
extern ItemSlot D_003967D0[];

/* match: the slot is reached through a pointer local, which puts the compare operands in the original's order. */
void consume_or_transform_matching_primary_inventory_content_candidate(DrawObjFull *o, u16 id) {
    s32 i;
    u8 s;
    u16 slot;
    ItemSlot *it;

    if (o != NULL) {
        for (i = 0; i < 4; i++) {
            s = o->unkC84[i];
            if (s != 0) {
                it = &D_003967D0[s];
                if (it->unk6 == id) {
                    slot = s;
                    if (consume_or_transform_resource_by_template_flags_candidate(o, slot) != 0) {
                        route_resource_operation_state_message_candidate(slot, o->kind, 1);
                        return;
                    }
                }
            }
        }
    }
}

extern s16 D_0023A7E8;
extern u32 D_0048AD90[];
extern u8 D_0071A050[][0x60];

void initialize_linked_sequence_actor_flags_timers_and_saved_completion_state(DrawObjFull *o) {
    o->act[0] = 1;
    o->visible = 1;
    o->unk54A = 0x13;
    FIELD(o, u8, 0xBA5) = 1;
    FIELD(o, u32, 0xC94) |= 0x1301;
    o->unk1D8 = 0;
    o->unkC = 0x1E;
    o->unkE = D_0023A7E8;
    FIELD(o, s16, 0x12) = 0x2328;
    if (D_0048AD90[0] & 0x10000000) {
        D_0071A050[o->unkB98][0] = 1;
    }
    if (D_0071A050[o->unkB98][0] == 1) {
        o->visible = 0;
        o->act[0] = 4;
    }
}

/* match: the row is shifted as an unsigned value, `(u32)(u16)(w & 0xE000) >> 13`, and the loaded word goes through an s32 local first. */
void restore_sparse_target_score_rows_from_four_compact_rank_words_candidate(DrawObjFull *o, u16 *words) {
    s16 i;
    s16 k;
    s32 v;
    u16 w;
    u16 row;
    

    for (i = 0; i < 4; i++) {
        *(s16 *)((u8 *)o + 0xBF8 + i * 2) = 0;
    }
    for (i = 0; i < 10; i++) {
        *(s16 *)((u8 *)o + 0xC0C + i * 2) = 0;
    }
    for (k = 0; k < 4; k++, words++) {
        v = *words;
        if (v != 0) {
            w = v;
            row = (u32)(u16)(w & 0xE000) >> 13;
            *(s16 *)((u8 *)o + row * 20 + (w & 0xF) * 2 + 0xBF8) = w & 0x1FF0;
        }
    }
}

extern u8 D_00341EB0[];
extern u8 D_00363950[];
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void follow_active_type_f_parent_matrix_and_emit_effect10_each_update(Obj250L *e);

void construct_type1a_effect_copying_parent_matrix_candidate(DrawObjFull *o) {
    Obj250L *p;

    if ((p = create_render_work_for_resolved_resource_candidate(0x12)) != NULL) {
        p->unk0 = 1;
        p->unk2 = 6;
        p->unk1 = 0;
        p->unk30 = 0;
        p->id = 0x12;
        p->unk1F4 = D_00363950;
        p->kind = 0x1A;
        p->update = follow_active_type_f_parent_matrix_and_emit_effect10_each_update;
        p->unk4 = 0;
        p->draw = D_00341EB0;
        p->target = o;
        p->unk50 = *(Mat44 *)((u8 *)o + 0x50);
        p->mtx = &p->unk50;
        p->flags = 0x8193;
    }
}

void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 a);
void Job_Clear(void *j);

void sequence_audio35_36_after_flag2000_with_twenty_tick_gap_candidate(s8 *job) {
    s8 step = job[4];

    switch (step) {
    case 0:
        if (D_0048AD90[3] & 0x2000) {
            job[4] = step + 1;
        }
        break;
    case 1:
        job[4] = step + 1;
        job[5] = 0x14;
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0x35);
        break;
    case 2:
        if (--job[5] <= 0) {
            job[4]++;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0x36);
        }
        break;
    case 3:
        Job_Clear(job);
        break;
    }
}

u16 func_001ADEF0(s32 n);

void randomize_actor_family_secondary_variant_for_selected_states_candidate(DrawObjFull *o) {
    if (o->act[0] == 1) {
        switch (o->act[1]) {
        case 0:
            o->act[3] = (u16)func_001ADEF0(1) & 1;
            break;
        case 6:
        case 7:
            o->act[3] = (u16)func_001ADEF0(1) & 1;
            break;
        case 2:
            o->act[3] = (u16)func_001ADEF0(1) & 1;
            break;
        }
    } else if (o->act[0] == 3) {
        if (o->act[1] == 0) {
            o->act[3] = (u16)func_001ADEF0(1) & 1;
        }
    }
}

void seed_actor_action_variant_from_rng_or_cached_bearing_sign_candidate(DrawObjFull *o) {
    if (o->act[0] == 1) {
        switch (o->act[1]) {
        case 0:
            o->act[3] = (u16)func_001ADEF0(1) & 1;
            break;
        case 9:
            if (o->unkBD8[0] < 0) {
                o->act[3] = 1;
            } else {
                o->act[3] = 0;
            }
            break;
        case 0xD:
            if (o->unkBD8[0] < 0) {
                o->act[3] = 1;
            } else {
                o->act[3] = 0;
            }
            break;
        }
    } else if (o->act[0] == 3) {
        if (o->act[1] == 0) {
            o->act[3] = (u16)func_001ADEF0(1) % 3;
        }
    }
}

void spawn_actor_effect82_with_mode_selected_multiplicity_candidate(DrawObjFull *o, s32 mode);
void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, s32 a, s32 b);
void request_spatial_actor_sound_in_bank_twelve_candidate(DrawObjFull *o, s32 a, s32 b);

/* match: the countdown byte is read through FIELD and written back through an integer address (one address register otherwise). */
void tick_actor_5fa_state_dependent_effect_timer_and_emit_model_channel_candidate(DrawObjFull *o) {
    s32 mode;
    s32 timer;

    timer = o->act[0];
    switch (timer) {
    case 1:
        if (o->act[1] > 0) {
            mode = 0;
            timer = 0xF;
        } else {
            mode = 0;
            timer = 0x3C;
        }
        break;
    case 2:
    case 3:
        mode = 1;
        timer = 0xF;
        break;
    default:
        return;
    }
    if (--FIELD(o, s8, 0xD31) <= 0) {
        *(s8 *)((s32)o + 0xD31) = timer;
        spawn_actor_effect82_with_mode_selected_multiplicity_candidate(o, mode);
        func_005524F0((Thing *)o, (f32 *)((u8 *)o + 0x50), (f32 *)(*(u8 **)((u8 *)o->model + 0x82C) + 0x30), (s16 *)((u8 *)o + 0x90), 5, 0);
        request_spatial_actor_sound_in_bank_twelve_candidate(o, 8, 0);
    }
}
