/* GAME.BIN: small first-half helpers (room tests, byte-table lookups, cooldown counters, action transitions). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"

extern u8 D_0071A052[];
extern u8 D_006D8AB0[][8];
extern u8 *D_0023BEC0;
extern void Char_SaveStart(DrawObjFull *o);

/* True when the actor's character record (stride 0x60) names another room than the current one. */
s32 compare_actor_snapshot_room_with_current_room_candidate(DrawObjFull *o) {
    return D_00306590.unk1C != D_0071A052[o->unkB98 * 96];
}

/* Counts the first two 16-bit cooldowns of the workspace down while they are positive. */
void decrement_two_positive_actor_60f710_workspace_action_cooldowns(void) {
    u16 i;

    for (i = 0; i < 2; i++) {
        s16 *c = (s16 *)(D_0023BEC0 + i * 2 + 0x5C);

        if (*c > 0) {
            *c = *c - 1;
        }
    }
}

u8 test_byte_membership_in_eight_entry_inventory_menu_row_candidate(u8 row, u8 value) {
    u8 found = 0;
    u8 i;

    for (i = 0; i < 8; i++) {
        if (value == D_006D8AB0[row][i]) {
            found = 1;
        }
    }
    return found;
}

/* match: a one-case switch for the original's branch over the return */
s32 actor_action_one_primary_state1d_to_1e_input_transition(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0x14:
        if (FIELD(o, u32, VER(0xF78, 0xF88)) & 0x20) {
            o->act[0] = 1;
            o->act[1] = 0x1E;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    }
    return 0;
}

void func_006290E0(DrawObjFull *o, s32 act, s32 step);
void func_00628FA0(DrawObjFull *o);
void flmatInit(f32 *m);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
void dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate(s32 a, Mat44 *m, f32 *pos, s32 b);
f32 flArcTan(f32 x);

extern f32 D_00239EA0;
extern f32 D_00239EA4;
extern f32 D_00239EA8;
extern s32 *D_0023BE88;

void choose_postreaction_state_from_health_and_secondary_or_stochastic_recovery_policy(DrawObjFull *o) {
    if (o->unk544 <= 0) {
        func_006290E0(o, 4, 2);
    } else if (o->act[1] == 1) {
        func_006290E0(o, 1, 0);
    } else {
        func_00628FA0(o);
    }
}

/* match: the switch cases are written in the reverse of the original's compare order (2, 0, 1) */
s32 classify_substate_eighty_bcd_modes_into_one_two_three_candidate(DrawObjFull *o) {
    if (o->unk54F != 0x80) {
        return 0;
    }
    switch (FIELD(o, u8, VER(0xBCD, 0xBE5))) {
    case 1:
        return 2;
    case 0:
        return 1;
    case 2:
        return 3;
    }
    return 0;
}

void emit_type_one_visual_effect_from_world_position_and_euler_halves_candidate(f32 *pos, s16 *angles) {
    Mat44 m;

    flmatInit((f32 *)&m);
    func_00340310(angles[0], angles[1], angles[2], &m);
    dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate(0, &m, pos, 1);
}

f32 func_00590AE0(f32 x) {
    f32 a;
    if (x == 0.0f) {
        x = 1.0f;
    }
    a = 2.0f * flArcTan(D_00239EA4 / (D_00239EA0 * x));
    return a * D_00239EA8;
}

/* The offset of record idx in the table of 0x20 length-prefixed records. */
s32 *func_005C0C00(s32 idx) {
    s32 *p = D_0023BE88;
    s32 i;

    for (i = 0; i < 0x20; i++) {
        s32 n = *p++;

        if (i == idx) {
            return p;
        }
        if (n != 0) {
            p += n / 4;
        }
    }
    return 0;
}

s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_RunAction(DrawObjFull *o);
s16 func_00346C50(const f32 *a, const f32 *b);
u8 Thing_TurnBy(void *t, s16 diff, s16 step);
s32 convert_actor_gauge_cap_percentage_to_integer_threshold_plus_five_candidate(f32 pct);

s32 synthesize_f78_bit20_for_action_b2_and_probe_contact_transition_candidate(DrawObjFull *o) {
    if (o->act[3] == 2) {
        FIELD(o, u32, VER(0xF78, 0xF88)) |= 0x20;
        if (o->type == 0 && Char_CheckObstacle(o)) {
            return 1;
        }
    }
    return 0;
}

void turn_actor_toward_xyz_via_signed_heading_error_and_bounded_step_candidate(DrawObjFull *o, f32 *to, s16 step) {
    Thing_TurnBy(o, func_00346C50(o->unk38, to) - o->unk92, step);
}

s32 actor_action_one_ce2_f80_transition(DrawObjFull *o) {
    u8 flags = o->unkCE2;

    if (flags & 0x80) {
        if (FIELD(o, u32, 0xF80) & 0xF3F) {
            o->unkCE2 = flags | 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
    }
    return 0;
}

s32 actor_gauge_threshold_adapter_for_zero_fifty_eighty_ninety_percent_candidate(s32 unused, u8 level) {
    f32 pct;

    switch (level) {
    case 0:
        pct = 0.0f;
        break;
    case 1:
        pct = 50.0f;
        break;
    case 2:
        pct = 80.0f;
        break;
    case 3:
        pct = 90.0f;
        break;
    }
    return convert_actor_gauge_cap_percentage_to_integer_threshold_plus_five_candidate(pct);
}

void queue_actor_command_secondary_selector_byte_candidate(void *o, u8 sel);
void Job_Clear(void *j);
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(Thing *t);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);

extern DrawObjFull *D_0023BE04;
extern DrawObjFull D_00476DD0[];
extern u8 D_003AEF55[];
extern s16 D_003AEF56[];
extern struct {
    u8 used;
    u8 unk1[0x197];
} D_003AEF84[];

#define OUR_ACTOR (&D_00476DD0[D_0048BF60.unk1D])

/* Sends the first live kind-0x6A entity its command, then frees the calling task. */
void activate_first_linked_entity_kind6a_then_recycle_task_candidate(void *job) {
    DrawObjFull *p;

    for (p = D_0023BE04; p != NULL; p = p->next) {
        if (FIELD(p, s8, 0) != 0 && p->unkBB4 == 0x6A) {
            queue_actor_command_secondary_selector_byte_candidate(p, 1);
            break;
        }
    }
    Job_Clear(job);
}

void choose_actor_6055e0_close_target_transition_by_current_motion_candidate(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[1] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk520 == 0x11) {
        t->act[1] = 2;
        t->act[3] = 3;
    }
    clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(t);
    t->unkC36 = 1;
}

void clear_matching_notification_and_reset_selected_player_request_candidate(u8 n) {
    if (D_003AEF55[0] == n) {
        D_003AEF56[0] = 0;
        D_003AEF84[D_003AEF55[0]].used = 0;
    }
    publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 0);
}

/* match: a one-case switch for the original's branch over the return */
s32 end_actor_phase4_when_f80_bit10_released_candidate(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 4:
        if (!(FIELD(o, u32, VER(0xF80, 0xF90)) & 0x10)) {
            o->act[2] = 0xFF;
        }
        break;
    }
    return 0;
}

u8 find_first_active_player_index_from_actor_bb6_slot_list_candidate(DrawObjFull *o) {
    s16 i;

    for (i = 0; i < 4; i++) {
        u8 id = FIELD((u8 *)o + i, u8, 0xBB6);

        if (FIELD(&D_00476DD0[id], s8, 0) != 0) {
            return id;
        }
    }
    return 0;
}

extern u8 D_00385496[][400];
extern s16 D_00472FB0[][24];
extern u16 D_00470928[];
extern u8 D_0048AEB0[];
extern f32 D_0023A7B4;

u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
void EvFlag_PutAsOurs(u32 flag, s32 on, f32 *src);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void reload_current_scene_and_reinitialize_roster_actor_bindings_candidate(void);
void finalize_room_loading_and_recreate_actor_resource_instances_candidate(void);
void func_00345480(void);
void flCompact(void);
void reset_actor_5fa_state_counters_and_seed_primary_one_wait_candidate(Thing *t);

s32 condition_match_fixed_actor_excluded_status_to_operation_byte_candidate(TalkCond *c) {
    if (Char_IsOutOfGame(&D_00476DD0[c->arg], 0)) {
        return c->not == 1;
    }
    return c->not == 0;
}

void func_005457D0(s32 kind, s32 i) {
    u16 ids[2];
    f32 *p = (f32 *)ids;

    *p = D_0023A7B4;
    if (kind == 0x13 && D_00306590.unk1A == 0x1C && D_00306590.unk1C == 0x21 && (i == 0 || i == 1)) {
        EvFlag_PutAsOurs(ids[i], 1, p);
    }
}

s32 get_collision_header_dynamic_two_bit_state_candidate(u32 header) {
    if (header & 0x4000) {
        header = ((header >> 16) & 0xF00) >> 8;
        if (D_00472FB0[D_00306590.unk1C][header] > 0) {
            return (D_00470928[0] >> (header * 2)) & 3;
        }
    }
    return 0;
}

u8 read_cached_target_auxiliary_byte_unless_actor_flag10_candidate(DrawObjFull *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if (FIELD(o, u32, VER(0xC94, 0xCB0)) & 0x10) {
        return 0;
    }
    return D_00385496[k & 3][FIELD(o, u8, 6) * 8];
}

void reload_current_room_resources_and_publish_room_group_under_loading_gate_candidate(void) {
    D_00306590.unk10[2] = 1;
    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    D_00306590.unk1E = D_0048AEB0[D_00306590.unk1C];
    reload_current_scene_and_reinitialize_roster_actor_bindings_candidate();
    finalize_room_loading_and_recreate_actor_resource_instances_candidate();
    func_00345480();
    flCompact();
    D_00306590.unk10[2] = 0;
}

void save_actor_5fa_state_then_select_primary_one_secondary_from_previous_zero_candidate(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBE8[1] == 0) {
        t->unkBA0 = 1;
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    reset_actor_5fa_state_counters_and_seed_primary_one_wait_candidate(t);
    t->unkC36 = 1;
}

extern u8 *D_00360104[];
extern Thing D_003FFCA0[50];
extern s16 D_006F6EE0[][8];
extern s8 D_006FC010[];
extern f32 *D_006FC040[];
extern f32 D_00239E1C;

void initialize_category_ten_work_matrix_then_service_state_one_model_update(u8 *t);
typedef struct XMover XMover;
void integrate_clamped_x_velocity_and_update_sliding_bounds_candidate(void *t);
void apply_x_displacement_to_bound_pose_and_linked_entity_candidate(XMover *o);
s32 test_room_grid_object_counter_below_capacity_and_not_transitioning_candidate(u8 n);

void service_active_category_ten_model_records_in_fixed_sixteen_slot_bank(void) {
    u8 *t;
    s32 i;

    if (D_0048BF60.unk28 == 0) {
        return;
    }
    t = D_00360104[0];
    if (t == NULL) {
        return;
    }
    for (i = 0; i < 16; i++, t += 0x11A0) {
        if (*(s8 *)t != 0) {
            initialize_category_ten_work_matrix_then_service_state_one_model_update(t);
        }
    }
}

s32 test_actor_current_player_target_score_against_class_threshold_candidate(s32 unused, Thing *t) {
    u8 *target = t->target;
    s32 limit;

    if (target == NULL) {
        return 0;
    }
    if (target[2] != 0) {
        return 0;
    }
    if (t->kind == 1) {
        limit = 0xFA0;
    } else {
        limit = 0xFA;
    }
    if (((s16 *)((u8 *)t + VER(0xBF8, 0xC00)))[target[3]] < limit) {
        return 0;
    }
    return 1;
}

s32 test_any_type1e_primary_five_record_in_fifty_slot_actor_pool_candidate(void) {
    s32 found = 0;
    s32 i;
    Thing *t = D_003FFCA0;

#ifdef VERSION_F2
    for (i = 0; i < 50; i++, t = (Thing *)((u8 *)t + 0xDB0)) {
#else
    for (i = 0; i < 50; i++, t++) {
#endif
        if (t->active != 0 && t->kind == 0x1E && t->act[0] == 5) {
            found = 1;
            break;
        }
    }
    return found;
}

#ifdef VERSION_F2
extern u16 D_007374B0[][8];
#endif
s32 accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(Thing *t) {
#ifdef VERSION_F2
    s16 c;

    if (t->kind == 0x2B && FIELD(t, u16, 0xBD2) != 0) {
        FIELD(t, s16, 0xC4C) += 0xC8;
#else
    if (FIELD(t, s32, 0x138) > 0x28) {
        if (t->kind == 0x2B && FIELD(t, u16, 0xBBA) != 0) {
            FIELD(t, s16, 0xC2E) += 0xC8;
#endif
        } else {
#ifdef VERSION_F2
        c = FIELD(t, s16, 0xC52);
        if (c > 0) {
            FIELD(t, s16, 0xC4C) = FIELD(t, s16, 0xC4C) + (s16)(c * D_007374B0[(*(u8 *)0x49135A) & 3][FIELD(t, u8, 0xC45)] / 100);
            (*(s16 *)((s32)t + 0xC52)) = 0;
        }
#else
            FIELD(t, s16, 0xC2E) = FIELD(t, s16, 0xC2E) + D_006F6EE0[D_0048BF60.unkBA & 3][FIELD(t, u8, 0xC28)];
#endif
        }
        return 1;
    }
#ifndef VERSION_F2
    return 0;
}
#endif

void begin_negative_x_acceleration_after_signed_timer_expiry_candidate(DrawObjFull *o) {
    s16 timer = o->unkC - 1;

    o->unkC = timer;
    if (timer < 0) {
        o->act[1]++;
        FIELD(o, f32, 0xC0) = -1.0f;
        FIELD(o, f32, 0xCC) = D_00239E1C;
        FIELD(o, f32, 0xF0) = -9.0f;
        FIELD(o, s32, 0xD8) = 0;
        o->unkC = 0xB4;
    } else {
        integrate_clamped_x_velocity_and_update_sliding_bounds_candidate(o);
        apply_x_displacement_to_bound_pose_and_linked_entity_candidate((XMover *)o);
    }
}

s32 copy_room_position_candidate_when_signed_index_in_range_candidate(f32 *out, u8 room, s8 index) {
    f32 *src;

    if (index >= 0 && index < D_006FC010[room]) {
        src = D_006FC040[room] + index * 3;
        *(Vec3 *)out = *(Vec3 *)src;
        return 1;
    }
    return 0;
}

u16 func_001ADEF0(s32 n);
u32 strlen(const char *s);
void emit_grid_sized_rectangle_from_signed_coordinates_candidate(s16 x, s16 y, s16 w, s16 h, u32 color);

extern u8 D_00386310[];
extern u8 D_006F75E0[4][8][8];
extern s8 D_006F7700[][8];
extern u8 D_0023BF7C;
extern s32 D_00387650[];
extern u8 *D_0023BEA4;



void func_00575030(void) {
    u8 *e = (u8 *)D_00387650[1];

    if (e != NULL && D_00387650[0] != 0) {
        if (FIELD(e, s16, 0xC) == 0) {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x188, 0x198, 2, 1, 0xC0C00000);
        } else {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x1D0, 0x198, 3, 1, 0xC0C00000);
        }
        D_00387650[0] = 0;
    }
}


u8 *func_005D1F70(s32 page, s32 line) {
    s8 *src = *(s8 **)(D_0023BEA4 + 0x4C);
    u8 *dst = D_0023BEA4 + 0x50;
    s32 i;
    s32 n;

    src += page * 0x1000;
    src += line * 0x40;
    n = strlen((char *)src);

    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return D_0023BEA4 + 0x50;
}

void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(DrawObjFull *t, s32 motion);
void choose_postreaction_state_from_health_and_secondary_or_stochastic_recovery_policy(DrawObjFull *o);

void initialize_descriptor64_then_tick_animation_in_two_phases_candidate(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(o, 0x64, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void play_reaction_motion20_until_completion_then_select_health_dependent_recovery(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x20);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            choose_postreaction_state_from_health_and_secondary_or_stochastic_recovery_policy(o);
        }
        break;
    }
}

void play_reaction_motion21_until_completion_then_enter_primary4_secondary0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x21);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_006290E0(o, 4, 0);
        }
        break;
    }
}

void Char_Recover(DrawObjFull *o, s32 cond);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void request_actor_surface_sound_with_random_variant_and_optional_second_layer_candidate(DrawObjFull *o, s32 a);
void set_actor_action_one_secondary_b6_snapshot_and_publish_selector_1(void *o);
void set_actor_action_one_secondary_b8_snapshot_and_publish_selector_1(void *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

void restore_action_one_base_motion_after_actor_status_helper_three_candidate(DrawObjFull *o) {
    FIELD(o, u8, 0x32) = 0xFF;
    Char_Recover(o, 3);
    o->unk54F = 0;
    o->unk548 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
    activate_actor_animation_track_banks(o);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Angles16;

void rotate_xyz_by_three_packed_signed16_angles_candidate(Angles16 ang, f32 *v, f32 *out) {
    Vec3 in;
    f32 res[3];
    Mat44 m;

    in = *(Vec3 *)v;
    func_00340310(ang.x, ang.y, ang.z, &m);
    flvecApplyMat33(res, (f32 *)&in, (f32 *)&m);
    *(Vec3 *)out = *(Vec3 *)res;
}

/* The fields route_actor_f78_flag_to_d10_mode_and_optional_secondary6e_candidate reads. */
typedef struct {
    u8 unk0[8];
    u8 act[4];
    u8 unkC[0xD10 - 0xC];
    u8 unkD10;
    u8 unkD11[0xF78 - 0xD11];
    u32 unkF78;
} ActorF78;

s32 route_actor_f78_flag_to_d10_mode_and_optional_secondary6e_candidate(ActorF78 *o) {
    if (o->unkF78 != 0) {
        o->unkD10 = 5;
        request_actor_surface_sound_with_random_variant_and_optional_second_layer_candidate((DrawObjFull *)o, 0);
    } else {
        o->unkD10 = 1;
    }
    if (o->unkF78 & 0x20) {
        o->act[0] = 1;
        o->act[1] = 0x6E;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart((DrawObjFull *)o);
        return 1;
    }
    return 0;
}

void set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate(DrawObjFull *o, u8 sel) {
    switch (FIELD(o, u8, 0xAD5)) {
    case 0xD:
        sel = 0x71;
        break;
    case 0xE:
        sel = 0x72;
        break;
    }
    o->act[0] = 1;
    o->act[1] = sel;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

typedef struct Victim Victim;
s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, Victim *p, u32 range, s32 a, f32 far);
s32 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
void choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(Thing *t);
s8 *find_route_graph_node_list_by_signed_id_candidate(s8 from, s8 *tbl);
void *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void spawn_table_counted_directional_type19_effect_burst_candidate(f32 *pos, s32 yaw, s32 n);
void func_00340210(s16 rx, s16 ry, s16 rz, Mat44 *m);

extern u8 *D_0070E2A4[];
extern u8 D_0023A820[2];
extern s8 D_006D8190[];
extern u32 D_0048ADD0[];
extern u8 D_006DE4DC[];
extern s8 *D_006D8EB0[];



void switch_secondary_actor_to_target_policy_or_substate_seven_candidate(Thing *t) {
    void *target = t->target;

    if (target == NULL) {
        return;
    }
    switch (t->act[1]) {
    case 8:
        return;
    }
    FIELD(t, s16, 0xD2E) = 0;
    if (!(FIELD(target, u32, 0xBA0) & 2)) {
        choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[1] = 7;
    t->act[2] = 0;
    t->act[3] = 0;
    t->unkC36 = 1;
}


void spawn_yaw_effect5c_then_selector5_directional_burst_candidate(f32 *pos, s32 yaw) {
    Mat44 m;

    flmatInit((f32 *)&m);
    func_00340210(0, yaw, 0, &m);
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, pos, D_006DE4DC[0], 0x5C, 0, 0x1A193);
    spawn_table_counted_directional_type19_effect_burst_candidate(pos, yaw, 5);
}

s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
s32 transition_substates_0f_10_34_from_selector_gates_candidate(DrawObjFull *o);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void flmatCopy(Mat44 *dst, Mat44 *src);
extern u8 D_00470090[];

s32 activate_first_type1e_primary_five_pool_record_at_position_yaw_countdown_candidate(f32 *pos, s16 yaw, s16 countdown) {
    s32 found = 0;
    s32 i;
    Thing *t = D_003FFCA0;

    for (i = 0; i < 50; i++, t++) {
        if (t->active != 0 && t->kind == 0x1E && t->act[0] == 5) {
            found = 1;
            FIELD(t, u8, 0xC2B) = 1;
            *(Vec3 *)t->pos = *(Vec3 *)pos;
            t->rot[1] = yaw;
            t->unkE = countdown;
            break;
        }
    }
    return found;
}

s32 actor_action_one_primary_states_0f_10_34_priorities(DrawObjFull *o) {
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && transition_substates_0f_10_34_from_selector_gates_candidate(o)) {
        return 1;
    }
    return 0;
}


void actor_action_one_state30_clear_actor_active1_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x18;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        FIELD(o, f32, VER(0xBA8, 0xBC0)) = 1.0f;
    case 1:
        FIELD(o, u8, 1) = 0;
        break;
    }
}

typedef struct {
    s8 live;            /* 0x00 */
    s8 shown;           /* 0x01 */
    u8 unk2[0x38 - 2];
    f32 x;              /* 0x38 */
} XLink;

typedef struct {
    u8 unk0[0x30];
    f32 x;              /* 0x30 */
    u8 unk34[0x64 - 0x34];
    XLink *link;        /* 0x64 */
} XBound;

struct XMover {
    u8 unk0[6];
    u8 index;           /* 0x06 */
    u8 unk7[0xD8 - 7];
    f32 dx;             /* 0xD8 */
    u8 unkDC[0xC40 - 0xDC];
    XBound *bound;      /* 0xC40 */
};

void apply_x_displacement_to_bound_pose_and_linked_entity_candidate(XMover *o) {
    flmatCopy((Mat44 *)o->bound, (Mat44 *)(D_00470090 + o->index * 64 + 0xB20));
    o->bound->x += o->dx;
    if (o->bound->link != NULL && o->bound->link->live != 0 && o->bound->link->shown != 0) {
        o->bound->link->x = o->dx;
    }
}


extern DrawObjFull D_00476DD0[];
extern u32 D_0023BE14;
extern DrawObjFull *D_0023BE58;
extern DrawObjFull *D_0023BF98;


void func_0055F470(DrawObjFull *o) {
    DrawObjFull *p;

    if ((D_0023BE58 = D_0023BF98) != NULL) {
        p = D_0023BE58;
        if (p->type == 2 && FIELD(p, u8, 3) == 0x13) {
            *(Vec3 *)o->unk38 = *(Vec3 *)(FIELD(FIELD(p, u8 *, 0x34), u8 *, 0x864) + 0x30);
            *(Mat44 *)((u8 *)o + 0x50) = *(Mat44 *)FIELD(FIELD(p, u8 *, 0x34), u8 *, 0x864);
        }
    }
}
