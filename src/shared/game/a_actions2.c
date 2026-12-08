/* GAME.BIN: more character action states: held and played action-30 descriptors, the visual-34 plays, variant E and F states, the primary-two states, secondary-actor motion ticks of the 60bd20 and 61c3e0 handler groups, the target chase and retreat states and the interrupts on control loss. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"

extern u8 D_006D5958[];
extern u8 D_006D5968[];
extern u8 D_006D5998[];
extern u8 D_006D59A8[];
extern u8 D_006DC2C0[];
extern u8 D_006DC2C8[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
void route_matching_actor_event_record_to_request_completion_candidate_00571C80(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(DrawObjFull *o, s32 motion, f32 start);
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(DrawObjFull *t, s32 act, s32 step);
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(DrawObjFull *o, s32 motion);
void spawn_linked_effects_72_73_74(DrawObjFull *o);
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(DrawObjFull *t, s32 act, s32 step);
void request_room_owner_by_session_mode(s32 id);
s32 is_locally_controlled_actor(void *o);
void request_class0_actor_sound(DrawObjFull *o, s32 a);
extern u8 D_006D54B0[];
extern u8 D_006D54B8[];
extern u8 D_006DC1D8[];
extern u8 D_00386310[];
extern u8 D_0071A075[];
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *t, s32 act, s32 step);
extern u8 D_0071A074[];
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(DrawObjFull *t);
extern u8 D_006D59A0[];
extern u8 D_006D59B0[];
void func_005B4600(DrawObjFull *o, s32 motion, f32 start);
void choose_variant_e_state7_or_rotate_followup_candidate(DrawObjFull *o);
void rotate_variant_e_followup_state_using_category_cycle_candidate(DrawObjFull *o);
s32 Thing_PickTarget(DrawObjFull *o, s32 a);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void Char_ClearStart(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
extern u8 D_0023BF7C;
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(DrawObjFull *o, s32 motion, f32 start);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
void set_actor_family_primary_substate_and_reinitialize_phase_timer(DrawObjFull *o, s32 a, s32 b);
s32 Thing_TakeCandidateTarget(DrawObjFull *o);
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
s32 get_first_room_owner(u16 room);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
void set_variant_f_action_state_and_initialize_counters_candidate(DrawObjFull *o, s32 act, s32 step);
void Char_RunKindStep(DrawObjFull *o);
f32 Char_GetDistance(DrawObjFull *o, f32 *p);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(DrawObjFull *o, s32 motion, f32 start);
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(DrawObjFull *o);
s32 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(DrawObjFull *o);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(DrawObjFull *o);

/* Plays one motion of action 0x30 and ticks its animation. */
void hold_action30_descriptor7092c8(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unkBA4 |= 0x1000000;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5998, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays another motion of action 0x30 and ticks its animation. */
void hold_action30_descriptor7092d8(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unkBA4 |= 0x1000000;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D59A8, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void play_visual34_descriptor16d(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x34;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC2C0, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void play_visual34_descriptor16e(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x34;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC2C8, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void play_action30_descriptor709288(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5958, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        route_matching_actor_event_record_to_request_completion_candidate_00571C80(o);
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void play_action30_descriptor709298(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5968, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        route_matching_actor_event_record_to_request_completion_candidate_00571C80(o);
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Starts motion 0x21, then sends the actor to action 4 when the animation ends. */
void tick_motion_twenty_one(DrawObjFull *o) {
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x21, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 4, 0);
        }
        break;
    }
}

/* Starts motion 0x22, then sends the actor to action 4 when the animation ends. */
void tick_motion_twenty_two(DrawObjFull *o) {
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 4, 0);
        }
        break;
    }
}

/* Starts motion 0x10 with linked effects, then moves the actor to action 4, substate 3 when the animation ends. */
void tick_actor_60bd20_primary_four_effect(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    FIELD(o, u32, 0xC94) |= 0x201;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(o, 0x10);
        spawn_linked_effects_72_73_74(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(o, 4, 3);
        }
        break;
    }
}

/* Starts motion 0x13 with linked effects, then moves the actor to action 4, substate 7 when the animation ends. */
void tick_actor_60bd20_primary_effect(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    FIELD(o, u32, 0xC94) |= 0x201;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(o, 0x13);
        spawn_linked_effects_72_73_74(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(o, 4, 7);
        }
        break;
    }
}

/* Sets up an actor whose health is gone: flags it, stops its motion, requests its room owner and plays its death
   sound. */
void enter_zero_health_terminal_actor_and_request_authority_sound_zero_variant_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xA0;
        o->unkBA0 |= 0x120;
        FIELD(o, u8, 0xD10) = 1;
        o->unk544 = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            request_room_owner_by_session_mode(FIELD(o, u8, 3));
        }
        if (is_locally_controlled_actor(o) == 1) {
            D_0048BF60.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Sets up an actor whose health is gone: flags it, stops its motion, requests its room owner and plays its death
   sound. */
void enter_zero_health_terminal_actor_and_request_authority_sound_zero_second_variant_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xA0;
        o->unkBA0 |= 0x120;
        FIELD(o, u8, 0xD10) = 1;
        o->unk544 = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            request_room_owner_by_session_mode(FIELD(o, u8, 3));
        }
        if (is_locally_controlled_actor(o) == 1) {
            D_0048BF60.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Plays one motion of action 0x25 (reference 0x6D54B0) and ticks its animation. */
void actor_phase_sequence_motion02fc(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x25;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D54B0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Starts motion 0x2A and clears the actor's counters, then picks its next action when the animation ends. */
void tick_actor_61c3e0_primary_four_motion2a(DrawObjFull *o) {
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x2A, 0.0f);
        D_00386310[o->unkB98] = 0xFF;
        if (o->unk544 <= 0) {
            o->unk544 = o->unk546;
        }
        FIELD(o, s16, 0xC2E) = 0;
        D_0071A075[o->unkB98 * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(o);
        }
        break;
    }
}

/* Plays another motion of action 0x25 (reference 0x6D54B8) and ticks its animation. */
void actor_phase_sequence_motion02fd(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x25;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D54B8, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays the looping motion of action 0x31 and ticks its animation. */
void initialize_visual31_and_loop(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x31;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC1D8, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Starts motion 0x2E and clears the actor's counters, then picks its next action when the animation ends. */
void tick_actor_61c3e0_primary_four_motion2e(DrawObjFull *o) {
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x2E, 0.0f);
        D_00386310[o->unkB98] = 0xFF;
        if (o->unk544 <= 0) {
            o->unk544 = o->unk546;
        }
        FIELD(o, s16, 0xC2E) = 0;
        D_0071A075[o->unkB98 * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(o);
        }
        break;
    }
}

/* Starts motion 0x2B, then moves the actor to action 4, substate 8 or 3 by a saved flag when the animation ends. */
void tick_actor_61c3e0_primary_four_motion2b(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    FIELD(o, u32, 0xC94) |= 0x201;
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x2B, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (D_0071A074[o->unkB98 * 0x60] == 1) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 4, 8);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 4, 3);
            }
        }
        break;
    }
}

/* Starts motion 0x2F, then moves the actor to action 4, substate 8 or 7 by a saved flag when the animation ends. */
void tick_actor_61c3e0_primary_four_motion2f(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    FIELD(o, u32, 0xC94) |= 0x201;
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x2F, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (D_0071A074[o->unkB98 * 0x60] == 1) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 4, 8);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 4, 7);
            }
        }
        break;
    }
}

typedef struct {
    f32 col0;
    f32 col1;
    f32 unk8;
} SpeedRow;

extern SpeedRow D_006F4DC0[];
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s16 S16_ClampAbs(s16 v, s16 lim);
s32 func_00346C50(const f32 *a, const f32 *b);
extern s32 D_0023BED8;
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(DrawObjFull *o, s32 a);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(DrawObjFull *o);
void func_0062A8A0(DrawObjFull *o);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(DrawObjFull *t, s32 motion);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(DrawObjFull *t);

/* Starts motion 8, turns the actor away from its target while its wait runs, then picks its next response. */
void retreat_with_motion8_opposite_target(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            o->unk92 += S16_ClampAbs(o->unkBD8[0] + 0x8000, o->unkBD8[1]);
            func_0062A8A0(o);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[FIELD(o, u8, 0xBA1)].col0);
        break;
    case 0xA:
        o->act[2] = 0;
        break;
    }
}

/* Starts motion 9, turns the actor away from its target while its wait runs, then picks its next response. */
void retreat_with_motion9_opposite_target(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 9);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            o->unk92 += S16_ClampAbs(o->unkBD8[0] + 0x8000, o->unkBDC[0]);
            func_0062A8A0(o);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[FIELD(o, u8, 0xBA1)].col1);
        break;
    case 0xA:
        o->act[2] = 0;
        break;
    }
}

void chase_target_using_motion8_route_goal(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
        activate_actor_animation_track_banks(o);
        if (D_0023BED8 > 0) {
            if (FIELD(o, u8, 0xBE8) != 1 || FIELD(o, u8, 0xBE9) != 6) {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 0);
            } else {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            }
        }
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else if (FIELD(o, f32, 0xBD4) < FIELD(o, f32, 0xBBC)) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            if (D_0023BED8 > 0) {
                o->unk92 += S16_ClampAbs((s16)func_00346C50(o->unk38, (f32 *)((u8 *)o + 0xC44)) - o->unk92, o->unkBD8[1]);
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            } else {
                o->unk92 += S16_ClampAbs(o->unkBD8[0], o->unkBD8[1]);
            }
            func_0062A8A0(o);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[FIELD(o, u8, 0xBA1)].col0);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(o);
        break;
    }
}

void chase_target_using_motion9_route_goal(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 9);
        activate_actor_animation_track_banks(o);
        if (D_0023BED8 > 0) {
            if (FIELD(o, u8, 0xBE8) != 1 || FIELD(o, u8, 0xBE9) != 7) {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 0);
            } else {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            }
        }
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else if (FIELD(o, f32, 0xBD4) < FIELD(o, f32, 0xBBC)) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            if (D_0023BED8 > 0) {
                o->unk92 += S16_ClampAbs((s16)func_00346C50(o->unk38, (f32 *)((u8 *)o + 0xC44)) - o->unk92, o->unkBDC[0]);
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            } else {
                o->unk92 += S16_ClampAbs(o->unkBD8[0], o->unkBDC[0]);
            }
            func_0062A8A0(o);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[FIELD(o, u8, 0xBA1)].col1);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(o);
        break;
    }
}

void play_ba0_ba4_flagged_action30(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= 0x800000;
    o->unkBA4 |= 0x40;
    o->unkBA4 |= 0x1000000;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D59A0, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0xC8;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

void play_ba0_ba4_flagged_action30_c5(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= 0x800000;
    o->unkBA4 |= 0x40;
    o->unkBA4 |= 0x1000000;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D59B0, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0xC5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Plays motion 3, then at each loop either picks the next state, or counts down a wait while it looks for a
   target. */
void variant_e_motion3_boundary(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_005B4600(o, 3, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (FIELD(o, s16, 0x12) != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(o);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            rotate_variant_e_followup_state_using_category_cycle_candidate(o);
        } else if (Thing_PickTarget(o, 0xFA)) {
            o->act[2]++;
            o->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(o, u8, 0xC86));
        }
        break;
    case 2:
        if (FIELD(o, s16, 0x12) != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(o);
        } else {
            t = o->unkC - 1;
            o->unkC = t;
            if (t < 0) {
                if (Thing_PickTarget(o, 0xFA)) {
                    choose_variant_e_state7_or_rotate_followup_candidate(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays motion 4, then at each loop either picks the next state, or counts down a wait while it looks for a
   target. */
void variant_e_motion4_boundary(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_005B4600(o, 4, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (FIELD(o, s16, 0x12) != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(o);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            rotate_variant_e_followup_state_using_category_cycle_candidate(o);
        } else if (Thing_PickTarget(o, 0xFA)) {
            o->act[2]++;
            o->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(o, u8, 0xC86));
        }
        break;
    case 2:
        if (FIELD(o, s16, 0x12) != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(o);
        } else {
            t = o->unkC - 1;
            o->unkC = t;
            if (t < 0) {
                if (Thing_PickTarget(o, 0xFA)) {
                    choose_variant_e_state7_or_rotate_followup_candidate(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void actor_action_one_states4d_4e_4f(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x4D:
        break;
    case 0x4E:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x4F:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->unk54F = 0x22;
        FIELD(o, u8, 0xD10) = 1;
        Char_ClearStart(o);
        FIELD(o, f32, 0xBA8) = 1.0f;
        if (o->unk520 != 0x1011) {
            Char_StartMotion(o, 0x1011, 0.0f, 40.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void actor_action_one_states50_51_52(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x50:
        break;
    case 0x51:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x52:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->unk54F = 0x24;
        FIELD(o, u8, 0xD10) = 1;
        Char_ClearStart(o);
        FIELD(o, f32, 0xBA8) = 1.0f;
        if (o->unk520 != 0x1015) {
            Char_StartMotion(o, 0x1015, 0.0f, 40.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays motion 0x13 with a contact descriptor; returns to action 1 when it ends, or takes a candidate target and
   moves on when its flag is set. */
void primary_two_state3_contact_descriptor13(DrawObjFull *o) {
    if (o->unk24 != 0) {
        FIELD(o, u8, 0xBA5) = 1;
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            FIELD(o, u8, 0x115) &= 0xFE;
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x13, 0.0f);
            FIELD(o, u8, 0xB1E) = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x68, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 1, 3);
            } else if (FIELD(o, u8, 0xB1E) == 1) {
                if (Thing_TakeCandidateTarget(o)) {
                    set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 2, 4);
                }
            }
            break;
        }
        if (o->act[0] != 2) {
            o->unkC = 0x168 / D_0023BF7C;
        }
    }
}

/* Plays motion 0x18 with a contact descriptor; returns to action 1 when it ends, or takes a candidate target and
   moves on when its flag is set. */
void primary_two_state5_contact_descriptor18(DrawObjFull *o) {
    if (o->unk24 != 0) {
        FIELD(o, u8, 0xBA5) = 1;
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            FIELD(o, u8, 0x115) &= 0xFE;
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x18, 0.0f);
            FIELD(o, u8, 0xB1E) = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x69, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 1, 3);
            } else if (FIELD(o, u8, 0xB1E) == 1) {
                if (Thing_TakeCandidateTarget(o)) {
                    set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 2, 6);
                }
            }
            break;
        }
        if (o->act[0] != 2) {
            o->unkC = 0xB4 / D_0023BF7C;
        }
    }
}

typedef struct {
    u8 pad[0xF78];
    u32 f78;
    u32 unkF7C;
    u32 f80;
} ControlView;

void Char_SaveStart(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);
s32 enter_character_specific_secondary_action_fourteen_to_twentyseven(DrawObjFull *o);

/* Lets the actor break off its action when the controls are released or a button is pressed; returns 1 when it
   did. */
s32 interrupt_direction_eight_state_on_control_loss_primary_request_or_target_reset(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(((ControlView *)o)->f80 & 0x440)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    f = ((ControlView *)o)->f78;
    if (f & 0x20) {
        apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o);
        return 1;
    }
    if (f & 0x10) {
        if (enter_character_specific_secondary_action_fourteen_to_twentyseven(o)) {
            return 1;
        }
    }
    FIELD(o, u8, 0xCDC) = 0xFF;
    if (!(*(u32 *)((s32)o + 0xF80) & 8)) {   /* match: integer address arithmetic, so the address of 0xF80 is not shared with the first read */
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Lets the actor break off its action when the controls are released or a button is pressed; returns 1 when it
   did. */
s32 interrupt_direction_four_state_on_control_loss_primary_request_or_target_reset(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(((ControlView *)o)->f80 & 0x440)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    f = ((ControlView *)o)->f78;
    if (f & 0x20) {
        apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o);
        return 1;
    }
    if (f & 0x10) {
        if (enter_character_specific_secondary_action_fourteen_to_twentyseven(o)) {
            return 1;
        }
    }
    FIELD(o, u8, 0xCDC) = 0xFF;
    if (!(*(u32 *)((s32)o + 0xF80) & 4)) {   /* match: integer address arithmetic, so the address of 0xF80 is not shared with the first read */
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Starts motion 0x1E and restores the actor's health slot, then returns it to action 1 when the animation ends. */
void restore_secondary_actor_health_slot(DrawObjFull *o) {
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x1E, 0.0f);
        D_00386310[o->unkB98] = 0xFF;
        if (o->unk544 <= 0) {
            o->unk544 = o->unk546;
        }
        FIELD(o, s16, 0xC2E) = 0;
        D_0071A075[o->unkB98 * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 1, 0);
            o->act[2] = 0xA;
        }
        break;
    }
}

/* Starts motion 0x1D and restores the actor's health slot, then returns it to action 1 when the animation ends. */
void restore_secondary_actor_health_slot_d(DrawObjFull *o) {
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x1D, 0.0f);
        D_00386310[o->unkB98] = 0xFF;
        if (o->unk544 <= 0) {
            o->unk544 = o->unk546;
        }
        FIELD(o, s16, 0xC2E) = 0;
        D_0071A075[o->unkB98 * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 1, 0);
            o->act[2] = 0xA;
        }
        break;
    }
}

/* Hides the actor until its room's owner is this player and its record is active, then sends the actor to action
   5. */
void variant_f_hide_until_room_class_gate(DrawObjFull *o) {
    o->unk54A |= 1;
    FIELD(o, u8, 0xBA5) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        FIELD(o, u8, 1) = 0;
        break;
    case 1:
        if (D_0048BF60.unk1D == get_first_room_owner(FIELD(o, u16, 0x1E2))) {
            if (D_0071A05E[o->unkB98 * 0x60] != 0) {
                FIELD(o, u8, 0xC2B) = 2;
                D_0071A05A[o->unkB98 * 0x60] = 2;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
                set_variant_f_action_state_and_initialize_counters_candidate(o, 5, 1);
            }
        }
        break;
    }
}

/* Steps the actor toward its goal in substate 0xF until it is within 50 units, then holds. */
void tick_FB7_four_substate_F_approach_until_full_distance_below_fifty_candidate(DrawObjFull *o) {
    switch (*(u8 *)((s32)o + VER(0xFB8, 0xFD4))) {   /* match: integer address arithmetic, so that the later reads of 0xFB8 do not share its address */
    case 0:
        FIELD(o, u8, VER(0xFB8, 0xFD4))++;
    case 1:
        FIELD(o, u8, VER(0xFB8, 0xFD4))++;
        if (o->act[1] == 0xF) {
            break;
        }
        o->act[0] = 1;
        o->act[1] = 0xF;
        o->act[3] = 0;
        o->act[2] = 0;
    case 2:
        Char_RunKindStep(o);
        if (Char_GetDistance(o, (f32 *)((u8 *)o + VER(0xFDC, 0xFFC))) < 50.0f) {
            FIELD(o, u8, VER(0xFCC, 0xFE8)) = 0;
            FIELD(o, u8, VER(0xFB8, 0xFD4))++;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        break;
    }
}

/* Steps the actor toward its goal in substate 0x10 until it is within 50 units, then holds. */
void tick_FB7_five_substate_10_approach_until_full_distance_below_fifty_candidate(DrawObjFull *o) {
    switch (*(u8 *)((s32)o + VER(0xFB8, 0xFD4))) {   /* match: integer address arithmetic, so that the later reads of 0xFB8 do not share its address */
    case 0:
        FIELD(o, u8, VER(0xFB8, 0xFD4))++;
    case 1:
        FIELD(o, u8, VER(0xFB8, 0xFD4))++;
        if (o->act[1] == 0x10) {
            break;
        }
        o->act[0] = 1;
        o->act[1] = 0x10;
        o->act[3] = 0;
        o->act[2] = 0;
    case 2:
        Char_RunKindStep(o);
        if (Char_GetDistance(o, (f32 *)((u8 *)o + VER(0xFDC, 0xFFC))) < 50.0f) {
            FIELD(o, u8, VER(0xFCC, 0xFE8)) = 0;
            FIELD(o, u8, VER(0xFB8, 0xFD4))++;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        break;
    }
}

/* Hides the actor until its room's owner is this player and its record is active, then sends the actor to action
   5, substate 3. */
void variant_f_hide(DrawObjFull *o) {
    o->unk54A |= 1;
    FIELD(o, u8, 0xBA5) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        FIELD(o, u8, 1) = 0;
        break;
    case 1:
        if (D_0048BF60.unk1D == get_first_room_owner(FIELD(o, u16, 0x1E2))) {
            if (D_0071A05E[o->unkB98 * 0x60] != 0) {
                FIELD(o, u8, 0xC2B) = 4;
                D_0071A05A[o->unkB98 * 0x60] = 4;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
                set_variant_f_action_state_and_initialize_counters_candidate(o, 5, 3);
            }
        }
        break;
    }
}

void func_006050D0(DrawObjFull *o);
void refresh_actor_control_and_snapshot_current_substate_candidate(DrawObjFull *o);

/* Turns the actor a quarter turn and starts motion 0x21, then moves it to action 4, substate 5 when its wait runs
   out. */
void quarter_turn_into_motion_twenty_one(DrawObjFull *o) {
    s16 t;

    FIELD(o, u32, 0xC94) |= 0x201;
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk92 += 0x4000;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x21, 0.0f);
        func_006050D0(o);
        refresh_actor_control_and_snapshot_current_substate_candidate(o);
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 4, 5);
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 5:
        o->act[2] = 1;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x21, 0.0f);
        break;
    }
}

/* Turns the actor a quarter turn the other way and starts motion 0x22, then moves it to action 4, substate 7 when
   its wait runs out. */
void reverse_quarter_turn(DrawObjFull *o) {
    s16 t;

    FIELD(o, u32, 0xC94) |= 0x201;
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk92 -= 0x4000;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x22, 0.0f);
        func_006050D0(o);
        refresh_actor_control_and_snapshot_current_substate_candidate(o);
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 4, 7);
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 5:
        o->act[2] = 1;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x22, 0.0f);
        break;
    }
}

/* Keeps the actor hidden until its room's owner is this player and its record is active, then sends it to action
   5, substate 3. */
void wait_hidden_for_room_authority_slot(DrawObjFull *o) {
    o->unk54A |= 0xD;
    FIELD(o, u8, 0xC82) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        FIELD(o, u8, 1) = 0;
        break;
    case 1:
        if (D_0048BF60.unk1D == get_first_room_owner(FIELD(o, u16, 0x1E2))) {
            if (D_0071A05E[o->unkB98 * 0x60] != 0) {
                FIELD(o, u8, 0xC2B) = 4;
                D_0071A05A[o->unkB98 * 0x60] = 4;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
                save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 5, 3);
            }
        }
        break;
    }
}

#ifdef VERSION_F2
void select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(DrawObjFull *o, s32 motion, f32 start);
#endif
/* Plays motion 0, counts waits at each animation loop, then picks a random state or reacts to a target. */
void variant_f_motion0_boundary_count(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
#ifdef VERSION_F2
        select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(o, 0, 0.0f);
#else
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 0, 0.0f);
#endif
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            t = o->unkE - 1;
            o->unkE = t;
            if (t < 0) {
                choose_variant_f_random_primary_one_state_zero_to_two_candidate(o);
            }
        } else if (refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(o)) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(o);
        }
        break;
    }
}

/* Plays motion 1, counts down the actor's wait, then picks a random state or reacts to a target. */
void variant_f_motion1_countdown(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
#ifdef VERSION_F2
        select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(o, 1, 0.0f);
#else
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 1, 0.0f);
#endif
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            choose_variant_f_random_primary_one_state_zero_to_two_candidate(o);
        } else if (refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(o)) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(o);
        }
#ifdef VERSION_F2
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[FIELD(o, u8, 0xBB9)].col0);
#else
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[FIELD(o, u8, 0xBA1)].col0);
#endif
        break;
    }
}

void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s16 S16_ClampAbs(s16 v, s16 lim);
s32 func_00346C50(const f32 *a, const f32 *b);
extern s32 D_0023BED8;
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *t, s32 motion, f32 start);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(DrawObjFull *t);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(DrawObjFull *o, s32 a);
s8 steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(DrawObjFull *o);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(DrawObjFull *o);

/* Starts motion 6 and chases the target while its wait runs, steering away from walls, then chooses its next
   action. */
void tick_actor_61c3e0_primary_one_secondary(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 6, 0.0f);
        activate_actor_animation_track_banks(o);
        if (FIELD(o, u8, 0xBE8) != 1 || FIELD(o, u8, 0xBE9) != 5) {
            maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 0);
        } else {
            maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
        }
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(o);
        } else if (FIELD(o, f32, 0xBD4) < 130.0f) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(o);
        } else {
            if (steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(o) == 0) {
                o->unk92 += S16_ClampAbs((s16)func_00346C50(o->unk38, (f32 *)((u8 *)o + 0xC44)) - o->unk92, o->unkBD8[1]);
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            }
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[FIELD(o, u8, 0xBA1)].col0);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(o);
        break;
    }
}

/* Starts motion 7 and chases the target while its wait runs, steering away from walls, then chooses its next
   action. */
void tick_actor_61c3e0_primary_one_motion7(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 7, 0.0f);
        activate_actor_animation_track_banks(o);
        if (FIELD(o, u8, 0xBE8) != 1 || FIELD(o, u8, 0xBE9) != 6) {
            maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 0);
        } else {
            maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
        }
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(o);
        } else if (FIELD(o, f32, 0xBD4) < 130.0f) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(o);
        } else {
            if (steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(o) == 0) {
                o->unk92 += S16_ClampAbs((s16)func_00346C50(o->unk38, (f32 *)((u8 *)o + 0xC44)) - o->unk92, o->unkBDC[0]);
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            }
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[FIELD(o, u8, 0xBA1)].col1);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(o);
        break;
    }
}
