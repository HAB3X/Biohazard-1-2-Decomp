/* GAME.BIN: small dispatchers, resource and actor helpers (run 9). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"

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

#ifdef VERSION_F2
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
s32 func_00588F90(DrawObjFull *o, u16 slot);
#endif
/* match: the slot is reached through a pointer local, which puts the compare operands in the original's order. */
void consume_or_transform_matching_primary_inventory_content_candidate(DrawObjFull *o, u16 id) {
#ifdef VERSION_F2
    u8 v;
#else
    s32 i;
    u8 s;
#endif
    u16 slot;
#ifndef VERSION_F2
    ItemSlot *it;
#endif

    if (o != NULL) {
#ifdef VERSION_F2
        v = Char_FindItemSlot(o, id);
        if (v != 0) {
            slot = v;
            if ((s8)func_00588F90(o, slot)) {
                route_resource_operation_state_message_candidate(slot, ((u8 *)o)[3], 1);
#else
        for (i = 0; i < 4; i++) {
            s = o->unkC84[i];
            if (s != 0) {
                it = &D_003967D0[s];
                if (it->unk6 == id) {
                    slot = s;
                    if (consume_or_transform_resource_by_template_flags_candidate(o, slot) != 0) {
                        route_resource_operation_state_message_candidate(slot, o->kind, 1);
                        return;
#endif
                    }
                }
            }
        }
#ifndef VERSION_F2
    }
}
#endif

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

#ifdef VERSION_F2
extern u8 func_00341EB0[];
#endif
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
#ifdef VERSION_F2
        p->draw = func_00341EB0;
#else
        p->draw = D_00341EB0;
#endif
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

extern DrawObjFull D_00476DD0[];
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void func_0034B7D0(s32 a, s32 b, s32 c);

s32 admit_snapshot_response_mode_by_entity_class_state_and_record_flag_candidate(u8 *a, u8 *b, u8 cls) {
    if (b == NULL) {
        return 1;
    }
    if (cls == 0) {
        return 1;
    }
    if (cls == 1) {
        if (b[3] == 1) {
            if (b[8] == 7) {
                return 0;
            }
            if (a[0x45] & 1) {
                return 0;
            }
            if (b[8] == 5) {
                return 0;
            }
        }
        return 1;
    }
    if (cls == 2) {
        if (b[3] == 1) {
            if (b[8] == 7) {
                return 0;
            }
            if (a[0x45] & 1) {
                return 0;
            }
        }
        return 1;
    }
    if (cls == 3) {
        if (b[3] == 1) {
            if (b[8] == 7) {
                return 0;
            }
            if (a[0x45] & 1) {
                return 0;
            }
        }
    }
    return 1;
}

void record_local_owner_resource_effect_event_candidate(ItemSlot *it, s32 mode, DrawObjFull *p) {
    s32 id;

    if (is_locally_controlled_actor_candidate(&D_00476DD0[FIELD(it, u16, 0x28) - 1])) {
        if (*(u16 *)((s32)it + 0x28) - 1 != p->kind) {
            func_0034B7D0(0x1F, p->unkB98, 0);
            return;
        }
        if (mode & 8) {
            func_0034B7D0(4, it->unk6, 0);
        } else if (mode & 4) {
            func_0034B7D0(3, it->unk6, 0);
        } else {
            if (mode & 2) {
                id = it->unk6;
                if (id == 0x13C || id == 0x13D) {
                    func_0034B7D0(2, id, 0);
                    return;
                }
            }
            if (mode & 3) {
                func_0034B7D0(1, it->unk6, 0);
            }
        }
    }
}

/* match: the second read of the job's mode word goes through an integer address (one address register otherwise). */
void consume_session_flag_with_one_in_sixteen_audio_response_candidate(s8 *job) {
    s8 step = job[4];
    u32 n;
    s16 r;

    switch (step) {
    case 0:
        job[4] = step + 1;
        break;
    case 1:
        n = FIELD(job, u32, 0x64);
        if ((1 << (n & 0x1F)) & ((u32 *)&D_0048AC10)[n >> 5]) {
            r = (u16)func_001ADEF0(1) % 16;
            if (r == 1) {
                job[4]++;
                if (FIELD(job, s32, 0x70) == 8) {
                    request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0x85 + ((u16)func_001ADEF0(1) & 1));
                    PlayerFlag_Put(0x32, 1, FIELD(job, u8, 0x100));
                }
                if (*(s32 *)((s32)job + 0x70) == 0x12) {
                    request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0x85 + ((u16)func_001ADEF0(1) & 1));
                    PlayerFlag_Put(0x33, 1, FIELD(job, u8, 0x100));
                }
            } else {
                job[4]++;
            }
        }
        break;
    case 2:
        Job_Clear(job);
        break;
    }
}

typedef struct {
    u32 v[8];
} Tbl8;

extern Tbl8 D_006D79D0;
extern u8 D_0048BF7D[];
void start_owned_resource_action_nine_at_owner_location_candidate(s32 slot);
s32 is_idle(void);
void request_mode2_spk_text_with_sixty_lifetime_and_priority_one(s32 text);
s32 request_actor_voice_stream_when_loaded_and_channel_two_admits_candidate(DrawObjFull *who, s32 a, s32 b);
void ItemSlot_RemoveObj(u8 i);
s32 func_005436F0(void *p);

void start_owned_resource_action_nine_and_request_remote_actor_voice_then_cleanup_models_candidate(DrawObjFull *o) {
    DrawObjFull *p = FIELD(o, DrawObjFull *, 0x28);
    Tbl8 voices = D_006D79D0;

    if (p->act[0] != 1 || p->act[1] != 0x24) {
        o->act[0] = 0xFF;
    }
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        FIELD(o, u8, 0x80) = FIELD(p, u8, 0xC7F);
        start_owned_resource_action_nine_at_owner_location_candidate(FIELD(o, u8, 0x80));
        if (is_idle() == 1) {
            if (p->kind != 0) {
                request_mode2_spk_text_with_sixty_lifetime_and_priority_one(0);
                request_actor_voice_stream_when_loaded_and_channel_two_admits_candidate(p, 0, voices.v[p->unkB98]);
            }
        } else if (p->kind != D_0048BF7D[0]) {
            request_mode2_spk_text_with_sixty_lifetime_and_priority_one(0);
            request_actor_voice_stream_when_loaded_and_channel_two_admits_candidate(p, 0, voices.v[p->unkB98]);
        }
        break;
    case 1:
        break;
    default:
        if (FIELD(o, u8, 0x80) != 0) {
            ItemSlot_RemoveObj(FIELD(o, u8, 0x80));
        }
        func_005436F0(o);
        break;
    }
}

extern ItemSlot D_003967D0[];
extern u8 D_0030659C[];
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
void Char_SaveStart(DrawObjFull *o);
void func_00346DE0(DrawObjFull *o, DrawObjFull *p, s16 *ang);
s32 apply_owned_resource_effect_by_exact_template_mask_candidate(s32 slot, DrawObjFull *p);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, s32 slot);
void Char_TidyItems(DrawObjFull *o);

s32 admit_target_actor_resource_use_set_turn_delta_and_apply_effect_candidate(DrawObjFull *o, DrawObjFull *p, s32 slot) {
    u16 ang[4];
    s8 r;

    if (D_003967D0[(u8)slot].active == 0) {
        return 1;
    }
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 9) != 0) {
        return 1;
    }
    FIELD(o, u8, VER(0x54F, 0x54B)) = 0x12;
    o->act[0] = 1;
    o->act[1] = 0x21;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    func_00346DE0(o, p, (s16 *)ang);
    o->unkC = D_0030659C[0] ? 5 : 10;
    FIELD(o, s16, VER(0xC4E, 0xC5E)) = (s16)(ang[1] - FIELD(o, u16, 0x92)) / o->unkC;
    r = apply_owned_resource_effect_by_exact_template_mask_candidate(slot, p);
    switch (r) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, slot);
        Char_TidyItems(o);
        break;
    case 3:
        break;
    }
    return 0;
}

extern s32 D_0023BE94;
extern s16 D_0023BE90;
extern u8 D_00389740[];
extern u8 D_00389748[];
s32 apply_owned_resource_effect_by_exact_template_mask_candidate(s32 slot, DrawObjFull *p);
void Char_TouchZones(DrawObjFull *o, u8 what, s32 kind);
char *copy_default_or_content_3201_item_use_rejection_text_to_shared_buffer_candidate(s32 slot);
char *format_inventory_item_use_confirmation_in_shared_buffer_candidate(void);
void copy_fixed_scene_text_and_set_clock_scaled_counter_candidate(void *src, s32 v);

s8 func_005C1270(s32 slot, DrawObjFull *o, DrawObjFull *p) {
    s8 r = apply_owned_resource_effect_by_exact_template_mask_candidate(slot, p);

    FIELD(o, u8, 0xC82) = slot;
    FIELD(o, u8, 0xC7F) = slot;
    o->unkD92 |= 0x10;
    o->unkDA2 = p->kind;
    Char_TouchZones(o, 1, 2);
    switch (r) {
    case 0:
        D_0023BE94 = (s32)copy_default_or_content_3201_item_use_rejection_text_to_shared_buffer_candidate(slot);
        D_0023BE90 = 0x78;
        copy_fixed_scene_text_and_set_clock_scaled_counter_candidate((void *)D_0023BE94, 0x78);
        break;
    case 1:
        if (D_00389748[D_00389740[1]] != 7) {
            D_0023BE94 = (s32)format_inventory_item_use_confirmation_in_shared_buffer_candidate();
            D_0023BE90 = 0x78;
            copy_fixed_scene_text_and_set_clock_scaled_counter_candidate((void *)D_0023BE94, 0x78);
        }
        break;
    case 2:
        if (D_00389748[D_00389740[1]] != 7) {
            D_0023BE94 = (s32)format_inventory_item_use_confirmation_in_shared_buffer_candidate();
            D_0023BE90 = 0x78;
            copy_fixed_scene_text_and_set_clock_scaled_counter_candidate((void *)D_0023BE94, 0x78);
        }
        break;
    }
    return r;
}

void *memset(void *p, s32 c, u32 n);
void consume_scripted_motion_request_sequence_node_offsets_and_apply_counted_local_displacement(DrawObjFull *o);
void service_scripted_motion_callback_only_for_secondary23(DrawObjFull *o);

/* match: the step byte is read through FIELD and incremented through an integer address (one address register otherwise). */
void actor_action_six_secondary_initialize_and_tick(DrawObjFull *o) {
    u8 i;

    switch (*(s8 *)((s32)o + VER(0xB38, 0xB50))) {
    case 0:
        o->act[0] = 6;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        FIELD(o, s32, 0x4E4) = 0;
        FIELD(o, s32, 0x4E8) = 0;
        FIELD(o, s32, 0x4EC) = 0;
        for (i = 0; i < 12; i++) {
            memset((u8 *)o + (i << 5) + 0x1E4, 0, 0x20);
        }
        break;
    case 1:
        o->visible = 1;
        FIELD(o, s8, VER(0xB38, 0xB50))++;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
    case 2:
        consume_scripted_motion_request_sequence_node_offsets_and_apply_counted_local_displacement(o);
        service_scripted_motion_callback_only_for_secondary23(o);
        break;
    }
    if (o->unkBA4 & 2) {
        o->unk54A |= 0x40;
    }
}

extern Thing D_003FFCA0[50];
s32 Zone_Contains(Zone *z, f32 *p);
void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(void *j);

void consume_position_trigger_task_after_fifty_entity_scan_candidate(u8 *job) {
    Zone *z;
    Zone *found;
    Thing *t;
    s32 i;
    s32 hit;

    if (D_0023BD88 != 0x80) {
        found = NULL;
        z = D_0023BD90;
        while (z != NULL) {
            if (z->kind == 3) {
                if (z->u.id == FIELD(job, s32, 0x64)) {
                    found = z;
                    break;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
        if (found != NULL) {
            hit = 0;
            t = D_003FFCA0;
            for (i = 0; i < 50; i++, t++) {
                if (t->active != 0 && t->kind == 1 && Zone_Contains(found, (f32 *)((u8 *)t + 0x38)) != 0) {
                    hit = 1;
                }
            }
            if (hit != 0) {
                EvFlag_PutAsOurs(FIELD(job, s32, 0x64), 1);
            }
            Job_Clear(job);
        }
    }
}
