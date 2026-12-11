/* GAME.BIN: the secondary-actor handler groups (5fa, 60bd20, 60f710, 61c3e0): the dispatchers that jump through a handler table by the primary state, and the tick handlers that follow them. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"

extern u8 D_0071A075[];
extern void (*jtbl_006DA910[])(Thing *t);
extern void (*jtbl_006DA930[])(Thing *t);
extern void (*jtbl_006DA950[])(Thing *t);
extern void (*jtbl_006DAEB0[])(Thing *t);
extern void (*jtbl_006DAEE0[])(Thing *t);
extern void (*jtbl_006DAE90[])(Thing *t);
extern void (*jtbl_006DAF30[])(Thing *t);
extern void (*jtbl_006DBC20[])(Thing *t);
extern void (*jtbl_006DBC30[])(Thing *t);
extern void (*jtbl_006DBC50[])(Thing *t);
extern void (*jtbl_006DBC80[])(Thing *t);

void dispatch_actor_primary_three_and_tick_merged_variant_recoil_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xCCE) = 0xFF;
        FIELD(t, u8, 0xCCD) = 0xFF;
        FIELD(t, u8, 0xCCC) = 0xFF;
        FIELD(t, u8, 0xCCF) = 0xFF;
    }
    jtbl_006DA910[t->act[1]](t);
}

void dispatch_actor_primary_four_and_tick_merged_motion26_terminal_transition_candidate(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xCCE) = 0xFF;
        FIELD(t, u8, 0xCCD) = 0xFF;
        FIELD(t, u8, 0xCCC) = 0xFF;
        FIELD(t, u8, 0xCCF) = 0xFF;
    }
    jtbl_006DA930[t->act[1]](t);
}

void dispatch_actor_60f710_primary_three_and_tick_merged_recoil_variant_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    jtbl_006DAEB0[t->act[1]](t);
}

void dispatch_actor_60f710_primary_four_and_tick_merged_direction_two_restore_candidate(Thing *t) {
    jtbl_006DAEE0[t->act[1]](t);
}

void dispatch_actor_60f710_primary_two_and_tick_merged_motion12_action_candidate(Thing *t) {
    jtbl_006DAE90[t->act[1]](t);
}

void dispatch_actor_60f710_primary_seven_and_tick_merged_interaction_proxy_candidate(Thing *t) {
    jtbl_006DAF30[t->act[1]](t);
}

void dispatch_actor_61c3e0_primary_two_and_tick_merged_motion18_19_action_candidate(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xCCE) = 0xFF;
        FIELD(t, u8, 0xCCD) = 0xFF;
        FIELD(t, u8, 0xCCC) = 0xFF;
        FIELD(t, u8, 0xCCF) = 0xFF;
    }
    jtbl_006DBC20[t->act[1]](t);
}

void dispatch_actor_61c3e0_primary_four_and_tick_merged_ground_recovery_candidate(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xBA3) = 0;
        FIELD(t, u8, 0xCCE) = 0xFF;
        FIELD(t, u8, 0xCCD) = 0xFF;
        FIELD(t, u8, 0xCCC) = 0xFF;
        FIELD(t, u8, 0xCCF) = 0xFF;
    }
    jtbl_006DBC50[t->act[1]](t);
}

void dispatch_actor_61c3e0_primary_three_and_tick_merged_recoil_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xCCE) = 0xFF;
        FIELD(t, u8, 0xCCD) = 0xFF;
        FIELD(t, u8, 0xCCC) = 0xFF;
        FIELD(t, u8, 0xCCF) = 0xFF;
    }
    jtbl_006DBC30[t->act[1]](t);
}

void dispatch_actor_primary_five_and_tick_merged_owned_activation_gate_candidate(Thing *t) {
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x301;
    if (t->act[2] == 0) {
        FIELD(t, u8, 0xCCE) = 0xFF;
        FIELD(t, u8, 0xCCD) = 0xFF;
        FIELD(t, u8, 0xCCC) = 0xFF;
        FIELD(t, u8, 0xCCF) = 0xFF;
    }
    jtbl_006DA950[t->act[1]](t);
}

void dispatch_actor_61c3e0_primary_five_and_tick_merged_owner_activation_wait_candidate(Thing *t) {
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    FIELD(t, s32, 0xC94) |= 0x301;
    if (t->act[2] == 0) {
        FIELD(t, u8, 0xCCE) = 0xFF;
        FIELD(t, u8, 0xCCD) = 0xFF;
        FIELD(t, u8, 0xCCC) = 0xFF;
        FIELD(t, u8, 0xCCF) = 0xFF;
    }
    jtbl_006DBC80[t->act[1]](t);
}

void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(Thing *t, s32 motion);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(Thing *t);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

void func_005E07C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, FIELD(t, u8, 0xB1F) != 0 ? 9 : func_001ADEF0(1) % 3 + 6);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
            } else {
                choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
            }
        }
        break;
    }
}

void save_actor_60f710_state_transition_and_select_event_code_candidate(Thing *t, s32 act, s32 step);
void activate_actor_animation_track_banks(Thing *t);
extern u8 D_00386310[];
extern u8 D_0071A04C[];
extern u8 D_0071A04E[];

void func_005E1470(Thing *t) {
    FIELD(t, s32, 0xC94) |= 1;
    t->unk54A = 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0xBA3) = 2;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0xF);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (D_00386310[t->set] == 0xFF) {
            D_0071A075[t->set * 0x60] = 0;
            t->hp = *(s16 *)&D_0071A04E[t->set * 0x60];
            *(s16 *)&D_0071A04C[t->set * 0x60] = *(s16 *)&D_0071A04E[t->set * 0x60];
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 1);
        }
        break;
    }
}

void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 bank, s32 a);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
extern f32 D_006F4DC8[][3];

void func_005EDBB0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0x115) &= 0xFE;
        if (t->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x18, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 4, 1);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x19, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 5, 1);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[FIELD(t, u8, 0xBA1)][0]) > 0) {
            FIELD(t, u8, 0x115) |= 1;
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        }
        break;
    case 0xC:
        t->act[2] = 0;
        break;
    }
}

u8 Thing_TurnBy(Thing *t, s16 diff, s16 step);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(Thing *t, s32 motion);
s32 get_first_room_owner(u16 room);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t);
void route_actor_61c3e0_secondary_zero_or_four_by_health_candidate(Thing *t);
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];

void func_005EEC80(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0x23) {
            t->rot[1] += -0x8000;
        }
        t->pos[1] = FIELD(t, f32, 0xD2C);
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x29, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_61c3e0_secondary_zero_or_four_by_health_candidate(t);
        }
        break;
    }
}

void func_005EF5A0(Thing *t) {
    t->unk54A |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        switch (FIELD(t, u8, 0xBA3)) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 1, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (D_0048BF60.unk1D == get_first_room_owner(t->scenario)) {
            if (D_0071A05E[t->set * 0x60] != 0) {
                FIELD(t, u8, 0xC2B) = 0;
                D_0071A05A[t->set * 0x60] = 0;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
                select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(t);
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void func_005DFD40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        FIELD(t, s16, 0x10) = FIELD(t, s16, 0xBD8) + t->rot[1];
        if (FIELD(t, s16, 0xBD8) >= 0x5000 || FIELD(t, s16, 0xBD8) < -0x4FFF) {
            t->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1C);
        } else {
            t->act[2] += 2;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0);
        }
        FIELD(t, u8, 0x115) &= 0xFE;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] += -0x8000;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(t, 0);
        }
        break;
    case 2:
        if (Thing_TurnBy(t, FIELD(t, s16, 0x10) - t->rot[1], 0x800)) {
            t->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x12);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            FIELD(t, u8, 0x115) |= 1;
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 1, 2);
        }
        break;
    }
}

void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(Thing *t, s32 act, s32 step);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
void select_health_or_counter_reaction_transition_candidate(Thing *t);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(Thing *t);
void route_actor_61c3e0_health_or_motion_completion_candidate(Thing *t);

void func_005D72E0(Thing *t) {
    t->unk54A |= 5;
    t->unkBA5 = 1;
    FIELD(t, u8, 0xC82) = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        break;
    case 1:
        if (D_0048BF60.unk1D == get_first_room_owner(t->scenario)) {
            if (D_0071A05E[t->set * 0x60] != 0) {
                FIELD(t, u8, 0xC2B) = 2;
                D_0071A05A[t->set * 0x60] = 2;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 5, 1);
            }
        }
        break;
    }
}

void func_005D64E0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, t->act[3] + 0x1C, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_or_counter_reaction_transition_candidate(t);
        }
        break;
    }
}

void func_005EE410(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, t->act[3] + 0x1F, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_61c3e0_health_or_motion_completion_candidate(t);
        }
        break;
    }
}

void play_motion_22_then_pick_follow_up(Thing *t) {
#ifdef VERSION_F2
    FIELD(t, s32, 0xCB0) |= 0x201;
#else
    FIELD(t, s32, VER(0xC94, 0xCB0)) |= 0x201;
#endif
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
#ifdef VERSION_F2
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x22, 0.0f);
#else
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, VER(0x26, 0x22), 0.0f);
#endif
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
        }
        break;
    }
}

extern void (*jtbl_006D62A0[])(Thing *t);
extern void (*jtbl_006D62B0[])(Thing *t);
extern void (*jtbl_006D64A8[])(Thing *t);
extern void (*jtbl_006D64C0[])(Thing *t);
extern void (*jtbl_006D64D0[])(Thing *t);
extern void (*jtbl_006D8000[])(Thing *t);
extern void (*jtbl_006D81B8[])(Thing *t);
extern void (*jtbl_006D8C20[])(Thing *t);
extern void (*jtbl_006D6F90[])(Thing *t);
extern void (*jtbl_23A890)(Thing *t);
extern void (*jtbl_006DE630[])(Thing *t);
extern void (*jtbl_006DE640[])(Thing *t);
extern void (*jtbl_006DE660[])(Thing *t);
extern void (*jtbl_006DE680[])(Thing *t);

void dispatch_primary_three_and_state0_paired_response_descriptor_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    jtbl_006D62A0[t->act[1]](t);
}

void dispatch_primary_four_and_state0_descriptor2c_countdown_candidate(Thing *t) {
    jtbl_006D62B0[t->act[1]](t);
}

void dispatch_related_actor_idle_turn_and_timed_wait_with_embedded_idle_policy_candidate(Thing *t) {
    jtbl_006D64A8[t->act[1]](t);
}

void dispatch_related_actor_attack_and_apply_pitch_blended_joint_scale_candidate(Thing *t) {
    jtbl_006D64C0[t->act[1]](t);
}

void related_actor_variant_motion_dispatch_with_class_flag_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    jtbl_006D64D0[t->act[1]](t);
}

void dispatch_variant_e_reaction_state_and_embedded_motion10_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    jtbl_006D8000[t->act[1]](t);
}

void dispatch_room_gated_effect_and_initialize_owner_node_matrix_candidate(Thing *t) {
    jtbl_006D81B8[t->act[0]](t);
}

void dispatch_actor_5fa_primary_three_and_run_embedded_directional_recoil_handler_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    jtbl_006D8C20[t->act[1]](t);
}

void dispatch_secondary_actor_recovery_and_pause_resume_motion_one_f_by_random_timer_candidate(Thing *t) {
    FIELD(t, u8, 0xC37) = 0;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    jtbl_006D6F90[t->act[1]](t);
}

void dispatch_secondary_actor_reactions_and_tick_low_bit_selected_motion_seventeen_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    FIELD(t, u8, 0xC37) = 1;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    (&jtbl_23A890)[t->act[1]](t);
}

void dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, VER(0xCCE, 0xCE6)) = 0xFF;
        FIELD(t, u8, VER(0xCCD, 0xCE5)) = 0xFF;
        FIELD(t, u8, VER(0xCCC, 0xCE4)) = 0xFF;
        FIELD(t, u8, VER(0xCCF, 0xCE7)) = 0xFF;
    }
    jtbl_006DE630[t->act[1]](t);
}

void mark_actor_record_status_bit10_dispatch_reaction_table_and_run_internal_variant_motion(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xCCE) = 0xFF;
        FIELD(t, u8, 0xCCD) = 0xFF;
        FIELD(t, u8, 0xCCC) = 0xFF;
        FIELD(t, u8, 0xCCF) = 0xFF;
    }
    jtbl_006DE640[t->act[1]](t);
}

void dispatch_recovery_table712580_and_run_internal_motion25_hold_or_completion_path(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xBA3) = 0;
        FIELD(t, u8, 0xCCE) = 0xFF;
        FIELD(t, u8, 0xCCD) = 0xFF;
        FIELD(t, u8, 0xCCC) = 0xFF;
        FIELD(t, u8, 0xCCF) = 0xFF;
    }
    jtbl_006DE660[t->act[1]](t);
}

void dispatch_surface_reentry_table7125a0_and_run_internal_motion29_attachment_sequence(Thing *t) {
    t->unk54A |= 5;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x301;
    if (t->act[2] == 0) {
        FIELD(t, u8, 0xCCE) = 0xFF;
        FIELD(t, u8, 0xCCD) = 0xFF;
        FIELD(t, u8, 0xCCC) = 0xFF;
        FIELD(t, u8, 0xCCF) = 0xFF;
    }
    jtbl_006DE680[t->act[1]](t);
}

void select_related_actor_motion_or_tick_when_already_selected_candidate(Thing *t, s32 motion, f32 start);
void finish_related_actor_reaction_by_health_candidate(Thing *t);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
void choose_postreaction_state_from_health_and_secondary_or_stochastic_recovery_policy(Thing *t);
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(Thing *t, s32 motion, f32 start);
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(Thing *t, s32 a, s32 b);
void func_005B4600(Thing *t, s32 motion, f32 start);
void set_variant_e_action_and_initialize_transition_candidate(Thing *t, s32 act, s32 step);

void func_00580100(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, t->act[3] + 0xB, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            finish_related_actor_reaction_by_health_candidate(t);
        }
        break;
    }
}

void func_00626CF0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, t->act[3] + 0x1C);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_postreaction_state_from_health_and_secondary_or_stochastic_recovery_policy(t);
        }
        break;
    }
}

void func_0059DA00(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, (FIELD(t, u8, 0xB1F) & 1) + 0x17, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 4);
            t->act[2] = 0xA;
        }
        break;
    }
}

void func_005B2FE0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 0x10, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005B4600(t, 7, 20.0f);
            activate_actor_animation_track_banks(t);
            set_variant_e_action_and_initialize_transition_candidate(t, 1, 8);
        }
        break;
    }
}

void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, s32 motion, f32 start);
void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(Thing *t);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);

void func_0057C040(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, u8, 0x188) != 0) {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, (t->act[3] & 1) + 0x1F, 0.0f);
        } else {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, (t->act[3] & 1) + 0x1D, 0.0f);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        }
        break;
    }
}

void play_target_motion_then_respond(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            FIELD(t, u8, 0x115) &= 0xFE;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x12);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x17, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[FIELD(t, u8, VER(0xBA1, 0xBB9))][0]) > 0) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            }
            break;
        }
    }
}

s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, void *p, u32 range, s32 a, f32 far);
void set_related_actor_action_and_initialize_transition_candidate(Thing *t, s32 act, s32 step);

void func_0057F400(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->unkE > 0) {
            t->unkE--;
        } else if (Thing_PickTarget(t, 0xFA)) {
            if (test_and_apply_related_actor_interaction_admission_candidate(t, t->target, 0x10000, 0xE, 400.0f)) {
                set_related_actor_action_and_initialize_transition_candidate(t, 1, 1);
            }
        }
        break;
    }
}

void choose_related_actor_pitch_blend_from_node_direction_candidate(Thing *t);
u8 tick_related_actor_blended_motion_and_consume_root_delta_candidate_00580E50(Thing *t, f32 speed);
void flmatScaleFactor33(Mat44 *m, f32 sx, f32 sy, f32 sz);

void func_0057F680(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        choose_related_actor_pitch_blend_from_node_direction_candidate(t);
        FIELD(t, u8, 0x115) &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x3E, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[FIELD(t, u8, VER(0xBA1, 0xBB9))][0]) > 0) {
            set_related_actor_action_and_initialize_transition_candidate(t, 1, 0);
        }
        if (FIELD(t, f32, VER(0xC40, 0xC5C)) != 1.0f) {
            flmatScaleFactor33((Mat44 *)(*(u8 **)((u8 *)t->model + 0x890) + 0x40), 1.0f, 1.0f, FIELD(t, f32, VER(0xC40, 0xC5C)));
        }
        break;
    case 2:
        if (tick_related_actor_blended_motion_and_consume_root_delta_candidate_00580E50(t, D_006F4DC8[FIELD(t, u8, VER(0xBA1, 0xBB9))][0]) > 0) {
            set_related_actor_action_and_initialize_transition_candidate(t, 1, 0);
        }
        if (FIELD(t, f32, VER(0xC40, 0xC5C)) != 1.0f) {
            flmatScaleFactor33((Mat44 *)(*(u8 **)((u8 *)t->model + 0x890) + 0x40), 1.0f, 1.0f, FIELD(t, f32, VER(0xC40, 0xC5C)));
        }
        break;
    }
}

void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
void func_006050D0(Thing *t);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void set_actor_family_primary_substate_and_reinitialize_phase_timer(Thing *t, s32 a, s32 b);
void func_0057E760(Thing *t, s32 a);
extern u8 D_00386310[];

void func_0057C840(Thing *t) {
    s16 n;

    FIELD(t, s32, 0xC94) |= 0x201;
    t->unk54A |= 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0x25 || t->unk520 == 0x2A) {
            t->rot[1] += -0x8000;
        }
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        func_006050D0(t);
        if (t->unkE < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (D_00386310[t->set] == 0xFF) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
    func_0057E760(t, 0);
}

s32 admit_room_owned_actor_record_flag_then_select_related_target_by_score(Thing *t);
s32 attach_primary5_state0_actor_to_forward_surface_and_cache_hit_pose(Thing *t);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void func_006290E0(Thing *t, s32 act, s32 step);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s32 mode);
void *memset(void *p, s32 c, u32 n);
extern u8 D_0071A05A[];

void func_00627B10(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 1;
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x29);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (admit_room_owned_actor_record_flag_then_select_related_target_by_score(t) && (s8)attach_primary5_state0_actor_to_forward_surface_and_cache_hit_pose(t)) {
            t->act[2]++;
            func_006050D0(t);
            FIELD(t, u8, 0xC36) = 7;
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        break;
    case 2:
        t->act[2]++;
        FIELD(t, u8, 0xC82) = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0xA);
        FIELD(t, u8, 0xC2B) = 0;
        D_0071A05A[t->set * 0x60] = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            FIELD(t, u8, 0xC82) = 1;
            func_006290E0(t, 1, 2);
            t->act[2] = 1;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
            activate_actor_animation_track_banks(t);
            FIELD(t, u8, 0xBA3) = 1;
            build_up_alignment_quaternion_for_one_or_two_modes_candidate((f32 *)((u8 *)t + 0xD18), (f32 *)((u8 *)t + 0xD00), FIELD(t, s8, 0xBA3));
            memset((u8 *)t + 0x4E4, 0, 0xC);
        }
        FIELD(t, f32, 0x80) = t->pos[0];
        FIELD(t, f32, 0x84) = t->pos[1];
        FIELD(t, f32, 0x88) = t->pos[2];
        break;
    }
}

s32 func_00346C50(f32 *from, f32 *to);
void request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(Thing *t, s32 motion);
void save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(Thing *t, s32 act, s32 step);
void choose_side_step(Thing *t, s32 a);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005CC6A0(Thing *t, s32 motion);
extern void *D_0023AB5C[];
extern struct {
    s32 unk0;
    Vec4f *unk4;
} *D_006F4CA4[];

void func_005CAC10(Thing *t) {
    Thing *other = (Thing *)FIELD(t, s32, 0x11C);
    s16 d;

    t->unk1D8 = D_0023AB5C[0];
    FIELD(t, Vec4f, 0xC70) = *D_006F4CA4[0]->unk4;
    t->unk1AC = FIELD(t, Vec4f, 0xC70);
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        d = (s16)func_00346C50(t->pos, other->pos) - t->rot[1];
        if (d >= 0) {
            request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(t, 8);
        } else {
            request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(t, 9);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp < 0) {
                save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(t, 3, 6);
            } else {
                t->act[2]++;
                choose_side_step(t, 0);
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1; /* match: half a turn as 0x7FFF + 1 */
            FIELD(t, u8, 0xBA3) = 1;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005CC6A0(t, 5);
            activate_actor_animation_track_banks(t);
            save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(t, 1, 2);
        }
        break;
    }
}

extern u8 D_0023BF7C;
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(Thing *t, s32 motion, f32 start);
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(Thing *t, s32 a, s32 b);

void func_0059DC50(Thing *t) {
    s16 n;

    FIELD(t, s32, 0xC94) |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x1F, 0.0f);
        activate_actor_animation_track_banks(t);
        func_006050D0(t);
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        FIELD(t, s16, 0x12) = (func_001ADEF0(1) % 30 + 30) / D_0023BF7C;
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 4, 1);
        } else {
            n = FIELD(t, s16, 0x12) - 1;
            FIELD(t, s16, 0x12) = n;
            if (n < 0) {
                t->act[2] = 2;
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 4, 1);
        } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2] = 1;
            FIELD(t, s16, 0x12) = (func_001ADEF0(1) % 120 + 60) / D_0023BF7C;
        }
        break;
    case 5:
        t->act[2] = 1;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x1F, 0.0f);
        activate_actor_animation_track_banks(t);
        FIELD(t, s16, 0x12) = (func_001ADEF0(1) % 30 + 30) / D_0023BF7C;
        break;
    }
}

extern u8 D_0071A074[];

#ifdef VERSION_F2
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(Thing *t, s32 motion);
#endif
void tick_actor_60f710_primary_three_secondary_four_exact_completion_recovery_candidate(Thing *t) {
#ifdef VERSION_F2
    FIELD(t, s32, 0xCB0) |= 0x201;
    FIELD(t, s16, 0x546) = 4;
#else
    FIELD(t, s32, 0xC94) |= 1;
    t->unk54A = 4;
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
#ifdef VERSION_F2
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(t, FIELD(t, u8, 0xB37) ? 0xD : 0xC);
#else
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, FIELD(t, u8, 0xB1F) ? 0xD : 0xC);
#endif
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp <= 0) {
#ifdef VERSION_F2
                if (FIELD(t, u8, 0xBBB) == 1) {
#else
                if (FIELD(t, u8, 0xBA3) == 1) {
#endif
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 2);
                } else {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 0);
                }
            } else {
#ifdef VERSION_F2
                if (FIELD(t, u8, 0xBBB) == 1) {
#else
                if (FIELD(t, u8, 0xBA3) == 1) {
#endif
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 3);
                } else {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 1);
                }
            }
        }
        break;
    }
}

void tick_actor_60f710_primary_three_secondary_six_motion1e_or1d_terminal_variant_candidate(Thing *t) {
    FIELD(t, s32, 0xC94) |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, u8, 0xB1F) == 0) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1E);
        } else {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1D);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (D_0071A074[t->set * 0x60] == 1) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 4);
            } else if (FIELD(t, u8, 0xBA3) == 1) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 2);
            } else {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 0);
            }
        }
        break;
    }
}

void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t);
void select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
extern f32 D_006F4DC0[][3];

void tick_actor_61c3e0_primary_one_secondary_eight_motion_completion_selection_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch (FIELD(t, u8, 0xBA3)) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 1, 0.0f);
            break;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        }
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

void tick_actor_61c3e0_primary_one_secondary_nine_timed_opposite_side_step_candidate(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xB, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xA, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[FIELD(t, u8, 0xBA1)][0]);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

void tick_actor_61c3e0_primary_one_secondary_zero_idle_loop_candidate(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch (FIELD(t, u8, 0xBA3)) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 1, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n <= 0) {
                select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(t);
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(t);
        }
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

extern void (*jtbl_006D4F10[])(Thing *t);
extern void (*jtbl_006D53C8[])(Thing *t);
extern void (*jtbl_006D5480[])(Thing *t);
extern void (*jtbl_006D5BD8[])(Thing *t);
extern void (*jtbl_006D5BE8[])(Thing *t);
extern void (*jtbl_006D6280[])(Thing *t);
extern void (*jtbl_006D7FE8[])(Thing *t);
extern void (*jtbl_006D8020[])(Thing *t);
extern void (*jtbl_23A8C8)(Thing *t);
extern void (*jtbl_23A968)(Thing *t);
extern void (*jtbl_23AB48)(Thing *t);
extern void (*jtbl_006DA900[])(Thing *t);
extern void (*jtbl_23A930)(Thing *t);
extern void (*jtbl_006D6F80[])(Thing *t);
extern void (*jtbl_006D5FE0[])(Thing *t);
extern void (*jtbl_23A850)(Thing *t);

void func_00542D00(Thing *t) {
    jtbl_006D4F10[t->act[0]](t);
}

void func_00547F30(Thing *t) {
    jtbl_006D53C8[t->act[0]](t);
}

void func_005488B0(Thing *t) {
    jtbl_006D5480[t->act[0]](t);
}

void func_0055F560(Thing *t) {
    jtbl_006D5BD8[t->act[0]](t);
}

void func_0055F870(Thing *t) {
    jtbl_006D5BE8[t->act[0]](t);
}

void func_0057B020(Thing *t) {
    jtbl_006D6280[t->act[1]](t);
}

#ifndef VERSION_F2
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_005B4600(Thing *t, s32 motion, f32 start);
void func_3404F0(f32 *out, f32 *a, f32 *b);

/* Slides the actor to its saved position over 20 frames, then restores its saved heading and action. */
void func_005B1E70(Thing *t) {
    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkCBC = 0x14;
        t->unkCB0[0] /= t->unkCBC;
        t->unkCB0[1] /= t->unkCBC;
        t->unkCB0[2] /= t->unkCBC;
        t->unkCC0 /= t->unkCBC;
        func_005B4600(t, 7, 20.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_3404F0(t->pos, t->unkCB0, t->pos);
        t->rot[1] += t->unkCC0;
        if (--t->unkCBC <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->unkCA4;
            t->rot[1] = t->unkCBE;
            t->act[0] = t->unkCC2[0];
            t->act[1] = t->unkCC2[1];
            t->act[2] = t->unkCC2[2];
            t->act[3] = t->unkCC2[3];
            *(s16 *)t->unkC = t->unkCC6;
            t->unkE = t->unkCC8;
        }
        break;
    }
}
#endif

void func_005B2000(Thing *t) {
    jtbl_006D7FE8[t->act[1]](t);
}

void func_005B3A60(Thing *t) {
    jtbl_006D8020[t->act[1]](t);
}

void func_005A28E0(Thing *t) {
    (&jtbl_23A8C8)[t->act[1]](t);
}

void func_005CA890(Thing *t) {
    (&jtbl_23A968)[t->act[1]](t);
}

void func_005E3090(Thing *t) {
    (&jtbl_23AB48)[t->act[1]](t);
}

void func_005D5BD0(Thing *t) {
    if (t->act[2] == 0) {
            t->visible = 1;
            FIELD(t, u8, 0xCCE) = 0xFF;
            FIELD(t, u8, 0xCCD) = 0xFF;
            FIELD(t, u8, 0xCCC) = 0xFF;
            FIELD(t, u8, 0xCCF) = 0xFF;
        }
    jtbl_006DA900[t->act[1]](t);
}

void func_005B3980(Thing *t) {
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x201;
    (&jtbl_23A930)[t->act[1]](t);
}

void func_0059D060(Thing *t) {
    FIELD(t, u8, 0xC37) = 1;
    if (t->act[2] == 0) {
            t->visible = 1;
        }
    jtbl_006D6F80[t->act[1]](t);
}

void dispatch_sliding_model_controller_and_two_stage_initialization_candidate(Thing *t) {
    t->unk54A = 0x13;
    *(Vec3 *)((u8 *)t + 0x44) = *(Vec3 *)t->pos;
    t->unk32 = 0xFF;
    jtbl_006D5FE0[t->act[0]](t);
}

void func_00580290(Thing *t) {
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x301;
    (&jtbl_23A850)[t->act[1]](t);
}

void func_00548970(Thing *t);
extern f32 D_00239CBC;

void func_005488D0(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 0;
    t->visible = 0;
    FIELD(t, f32, 0xA8) *= 1.0f - D_00239CBC * (f32)(u32)t->unk5;
    FIELD(t, s32, 0x234) = func_001ADEF0(1);
    func_00548970(t);
}

void func_005B39C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 1;
        func_005B4600(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

s16 Thing_GetPlayerBackAngle(Thing *t, s32 a);

void func_005B3A80(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x201;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0071A05E[t->set * 0x60] != 0) {
            t->act[2]++;
            t->visible = 1;
            func_005B4600(t, 7, 20.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->rot[1] += (s16)(FIELD(t, s8, 0xBB1) << 8);
        break;
    }
}

void func_0057B040(Thing *t) {
    Thing *p = t->target;
    f32 d;

    if (p != NULL) {
        t->unkBA5 = 1;
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            FIELD(t, u8, 0x115) &= 0xFE;
            t->rot[1] = Thing_GetPlayerBackAngle(t, (s8)p->kind);
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0xF, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, VER(0x4D, 0x4E), 1);
            d = (*(f32 *)(*(u8 **)((u8 *)p->model + 0x844) + 0x34) - t->pos[1]) / 200.0f;
            /* match: the first store at 0xC40 (0xC5C in File 2) as an integer address keeps the second from sharing its base */
            *(f32 *)((s32)t + VER(0xC40, 0xC5C)) = d;
            if (d > 2.5f) {
                FIELD(t, f32, VER(0xC40, 0xC5C)) = 2.5f;
            }
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 1, 3);
            }
            break;
        }
    }
}

void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
void turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(Thing *t, f32 *to, s32 limit);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
s16 func_00603420(s32 a);

void tick_actor_60f710_secondary_twelve_repeated_half_turn_animation_candidate(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0x1E;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        n = t->unkE - 1;
        t->unkE = n;
        if (n <= 0) {
            t->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1C);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 1;
            t->unkE = 0x1E;
            t->rot[1] += -0x8000;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(t, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    }
}

void tick_actor_60f710_secondary_eight_backstep_toward_required_target_candidate(Thing *t) {
    Thing *tgt = t->target;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603420(0x16); /* match: the original passes a stray 0x16 in a0 */
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 1);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        FIELD(t, u8, 0xC82) = 1;
        t->pos[0] -= 5.0f * func_003400C0(t->rot[1]);
        t->pos[2] -= 5.0f * func_00340100(t->rot[1]);
        turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(t, tgt->pos, 0x600);
        tick_actor_animation_tracks_candidate(t, 1.0f);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC38);
        break;
    }
}

s32 Thing_PickTarget(Thing *t, s32 a);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(Thing *t);

void tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(Thing *t) {
    s16 n;

    switch (t->act[3]) {
    case 0:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n < 0) {
                choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            t->act[3]++;
#ifdef VERSION_F2
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xCA2));
#else
            t->unkE = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xC86));
#endif
        }
        break;
    case 1:
#ifdef VERSION_F2
        n = FIELD(t, s16, 0xC) - 1;
        FIELD(t, s16, 0xC) = n;
#else
        n = t->unkE - 1;
        t->unkE = n;
#endif
        if (n < 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(t);
            } else {
                t->act[3] = 0;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
void choose_actor_6055e0_primary_one_idle_or_roam_by_rng_candidate(Thing *t);
void choose_actor_6055e0_close_target_transition_by_current_motion_candidate(Thing *t);
void select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(Thing *t, s32 a);

void tick_actor_6055e0_secondary_zero_wait_and_alternate_motion_candidate(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, t->act[3], 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n <= 0) {
                choose_actor_6055e0_primary_one_idle_or_roam_by_rng_candidate(t);
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            choose_actor_6055e0_close_target_transition_by_current_motion_candidate(t);
        }
        break;
    case 5:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x10, 0.0f);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
    select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 0);
}

void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 limit);
extern f32 D_006F4DC0[][3];

void tick_actor_6055e0_secondary_seven_short_range_target_motion_candidate(Thing *t) {
    s16 n;

    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 7, 0.0f);
            activate_actor_animation_track_banks(t);
            break;
        case 1:
            n = t->unkE - 1;
            t->unkE = n;
            if (n < 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else if (FIELD(t, f32, 0xBD4) > 500.0f) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else {
                t->rot[1] += S16_ClampAbs(FIELD(t, s16, 0xBD8), 0x5B);
            }
            tick_actor_animation_tracks_candidate(t, D_006F4DC0[FIELD(t, u8, 0xBA1)][0]);
            break;
        }
    }
}

void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(Thing *t, s32 act, s32 step);
extern u8 D_0023BF7C;

void tick_actor_6055e0_secondary_twelve_timed_turn_then_saved_variant_candidate(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x13, 0.0f);
            FIELD(t, s16, 0x9A) = FIELD(t, s16, 0xBD8) / 0x17 * D_0023BF7C;
            break;
        case 1:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            if (FIELD(t, f32, 0x1E4) >= 34.0f) {
                if (FIELD(t, s16, 0xC) != 0) {
                    save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 2, t->act[3]);
                } else {
                    save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, t->act[3]);
                }
            } else if (FIELD(t, f32, 0x1E4) > 6.0f && FIELD(t, f32, 0x1E4) < 30.0f) {
                t->rot[1] += FIELD(t, s16, 0x9A);
            }
            break;
        }
        select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 0);
    }
}

void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion);
void choose_actor_60bd20_target_approach_or_contact_state_candidate(Thing *t);
void pick_random_step(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
extern u8 D_0071A05A[];
extern u8 D_00386310[];
extern u8 D_0071A075[];
extern u8 D_0071A04C[];
extern u8 D_0071A04E[];
extern f32 D_006F4DC4[][3];

void tick_actor_60bd20_secondary_two_motion1_then_motion2_idle_cycle_candidate(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 1);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n < 0) {
                t->act[2]++;
                switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 2);
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            pick_random_step(t);
        }
        break;
    }
}

void tick_actor_primary_five_secondary_one_timed_motion8_then_resume_actions_candidate(Thing *t) {
    s16 n;

    t->unk54A |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, VER(8, 7), 0.0f);
        activate_actor_animation_track_banks(t);
        t->unkE = FIELD(t, u8, VER(0xBAC, 0xBC4)) * 60 / D_0023BF7C;
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
            D_0071A05A[t->set * 0x60] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC4[FIELD(t, u8, VER(0xBA1, 0xBB9))][0]);
        break;
    }
}

void tick_actor_6055e0_secondary_nine_quarter_turn_target_orbit_candidate(Thing *t) {
    s16 n;

    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 6, 0.0f);
            activate_actor_animation_track_banks(t);
            if (t->act[3] != 0) {
                FIELD(t, s16, 0x9A) = 0x4000;
            } else {
                FIELD(t, s16, 0x9A) = -0x4000;
            }
            break;
        case 1:
            n = t->unkE - 1;
            t->unkE = n;
            if (n < 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else if (FIELD(t, f32, 0xBD4) > 800.0f) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else {
                t->rot[1] += S16_ClampAbs(FIELD(t, s16, 0xBD8) + FIELD(t, s16, 0x9A), 0x5B);
            }
            tick_actor_animation_tracks_candidate(t, D_006F4DC0[FIELD(t, u8, 0xBA1)][0]);
            break;
        }
        select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 1);
    }
}

void tick_actor_60f710_primary_four_direction_one_restore_candidate(Thing *t) {
    FIELD(t, s32, 0xC94) |= 1;
    t->unk54A = 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0xBA3) = 1;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0xE);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (D_00386310[t->set] == 0xFF) {
            D_0071A075[t->set * 0x60] = 0;
            t->hp = *(s16 *)&D_0071A04E[t->set * 0x60];
            *(s16 *)&D_0071A04C[t->set * 0x60] = *(s16 *)&D_0071A04E[t->set * 0x60];
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 3);
        }
        break;
    }
}

void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);

void tick_actor_61c3e0_primary_one_secondary_seven_bearing_side_step_candidate(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xA, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xB, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        } else {
            t->rot[1] += S16_ClampAbs(FIELD(t, s16, 0xBD8), FIELD(t, s16, 0xBDA));
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[FIELD(t, u8, 0xBA1)][0]);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

void tick_actor_61c3e0_primary_one_secondary_four_target_bearing_alignment_candidate(Thing *t) {
    s16 n;

    FIELD(t, u8, 0xC82) = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, s16, 0xBD8) < 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xD, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xC, 0.0f);
        }
        FIELD(t, s16, 0x9A) = D_0023BF7C * 585;
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0 || (FIELD(t, s16, 0xBD8) < 0x800 && FIELD(t, s16, 0xBD8) > -0x800)) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, t->act[3]);
        } else {
            t->rot[1] += S16_ClampAbs(FIELD(t, s16, 0xBD8), FIELD(t, s16, 0x9A));
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}
