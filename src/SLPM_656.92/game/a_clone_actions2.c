/* GAME.BIN, File 2 only: functions that File 1 has once, in src/shared/game/a_actions2.c, and File 2 has again at other addresses
   under its own names (same code, other data addresses and offsets). */

#include "common.h"
#include "object.h"
#include "game.h"
void func_005A35F0(DrawObjFull *o);
void request_room_owner_by_session_mode(s32 id);
void request_class0_actor_sound(DrawObjFull *o, s32 a);
void func_005A3510(DrawObjFull *o);
extern u8 D_00717958[];
extern u8 D_00717968[];
extern u8 D_00717998[];
extern u8 D_007179A8[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
void route_matching_actor_event_record_to_request_completion_candidate_00571C80(DrawObjFull *o);
void func_00590380(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(DrawObjFull *o, s32 motion);
void spawn_linked_effects_72_73_74(DrawObjFull *o);
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(DrawObjFull *t, s32 act, s32 step);
s32 is_locally_controlled_actor(void *o);
extern u8 D_00717390[];
extern u8 D_00717398[];
extern u8 D_0071DD18[];
extern u8 D_00386310[];
extern u8 D_00386310[];
extern u8 D_0071A075[];
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(DrawObjFull *t, s32 motion, f32 start);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(DrawObjFull *t);
void func_005B9FC0(DrawObjFull *o, s32 motion, f32 start);
void choose_variant_e_state7_or_rotate_followup_candidate(DrawObjFull *o);
void func_005B9910(DrawObjFull *o);
void rotate_variant_e_followup_state_using_category_cycle_candidate(DrawObjFull *o);
void func_005B97A0(DrawObjFull *o);
s32 Thing_PickTarget(DrawObjFull *o, s32 a);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void Char_ClearStart(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
s32 Thing_TakeCandidateTarget(DrawObjFull *o);
void Char_RunKindStep(DrawObjFull *o);
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(DrawObjFull *o);
s32 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(DrawObjFull *o);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(DrawObjFull *o);
void func_0062A8A0(DrawObjFull *o);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(DrawObjFull *t);
void Char_SaveStart(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);
s32 enter_character_specific_secondary_action_fourteen_to_twentyseven(DrawObjFull *o);
void func_006050D0(DrawObjFull *o);
void refresh_actor_control_and_snapshot_current_substate_candidate(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(DrawObjFull *t, s32 motion, f32 start);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(DrawObjFull *t);
s8 steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(DrawObjFull *o);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(DrawObjFull *o);

void f2_func_0055C520(DrawObjFull *o);
void func_0054D8A0(DrawObjFull *o);
void func_0054D990(DrawObjFull *o);
void func_0055C870(DrawObjFull *o);
void func_0055D440(DrawObjFull *o);
void func_0055D830(DrawObjFull *o);
void func_005B6080(DrawObjFull *o);
void func_005B61E0(DrawObjFull *o);
void func_005E3240(DrawObjFull *o);
void func_005E34F0(DrawObjFull *o);
void func_005FB4F0(DrawObjFull *o);
void func_005FB940(DrawObjFull *o);
void func_00607050(DrawObjFull *o);
void func_0064BDD0(DrawObjFull *o);
void func_0064BF20(DrawObjFull *o);

void f2_func_0055C520(DrawObjFull *o) {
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
        FIELD(o, u8, 0xd14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_00717958, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00590380(o);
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

/* Plays one motion of action 0x25 and ticks its animation. */
void func_0054D8A0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x25;
        FIELD(o, u8, 0xd14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_00717390, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays another motion of action 0x25 and ticks its animation. */
void func_0054D990(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x25;
        FIELD(o, u8, 0xd14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_00717398, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void func_0055C870(DrawObjFull *o) {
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
        FIELD(o, u8, 0xd14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_00717968, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00590380(o);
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

/* Plays one motion of action 0x30 and ticks its animation. */
void func_0055D440(DrawObjFull *o) {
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
        FIELD(o, u8, 0xd14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_00717998, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays another motion of action 0x30 and ticks its animation. */
void func_0055D830(DrawObjFull *o) {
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
        FIELD(o, u8, 0xd14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_007179A8, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays motion 3, then at each loop either picks the next state, or counts down a wait while it looks for a
   target. */
void func_005B6080(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_005B9FC0(o, 3, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (FIELD(o, s16, 0x12) != 0) {
            func_005B9910(o);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            func_005B97A0(o);
        } else if (Thing_PickTarget(o, 0xFA)) {
            o->act[2]++;
            o->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(o, u8, 0xca2));
        }
        break;
    case 2:
        if (FIELD(o, s16, 0x12) != 0) {
            func_005B9910(o);
        } else {
            t = o->unkC - 1;
            o->unkC = t;
            if (t < 0) {
                if (Thing_PickTarget(o, 0xFA)) {
                    func_005B9910(o);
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
void func_005B61E0(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_005B9FC0(o, 4, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (FIELD(o, s16, 0x12) != 0) {
            func_005B9910(o);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            func_005B97A0(o);
        } else if (Thing_PickTarget(o, 0xFA)) {
            o->act[2]++;
            o->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(o, u8, 0xca2));
        }
        break;
    case 2:
        if (FIELD(o, s16, 0x12) != 0) {
            func_005B9910(o);
        } else {
            t = o->unkC - 1;
            o->unkC = t;
            if (t < 0) {
                if (Thing_PickTarget(o, 0xFA)) {
                    func_005B9910(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Starts motion 0x10 with linked effects, then moves the actor to action 4, substate 3 when the animation ends. */
void func_005E3240(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    FIELD(o, u32, 0xcb0) |= 0x201;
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
void func_005E34F0(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    FIELD(o, u32, 0xcb0) |= 0x201;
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

/* Starts motion 0x2A and clears the actor's counters, then picks its next action when the animation ends. */
void func_005FB4F0(DrawObjFull *o) {
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(o, 0x2A, 0.0f);
        D_00386310[o->unkB98] = 0xFF;
        if (o->unk544 <= 0) {
            o->unk544 = o->unk546;
        }
        FIELD(o, s16, 0xc4c) = 0;
        D_0071A075[o->unkB98 * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(o);
        }
        break;
    }
}

/* Starts motion 0x2E and clears the actor's counters, then picks its next action when the animation ends. */
void func_005FB940(DrawObjFull *o) {
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(o, 0x2e, 0.0f);
        D_00386310[o->unkB98] = 0xFF;
        if (o->unk544 <= 0) {
            o->unk544 = o->unk546;
        }
        FIELD(o, s16, 0xc4c) = 0;
        D_0071A075[o->unkB98 * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(o);
        }
        break;
    }
}

/* Plays the looping motion of action 0x31 and ticks its animation. */
void func_00607050(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x31;
        FIELD(o, u8, 0xd14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_0071DD18, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void func_0064BDD0(DrawObjFull *o) {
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
        FIELD(o, u8, 0xd14) = 1;
        Char_ClearStart(o);
        FIELD(o, f32, 0xbc0) = 1.0f;
        if (o->unk520 != 0x1011) {
            Char_StartMotion(o, 0x1011, 0.0f, 40.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void func_0064BF20(DrawObjFull *o) {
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
        FIELD(o, u8, 0xd14) = 1;
        Char_ClearStart(o);
        FIELD(o, f32, 0xbc0) = 1.0f;
        if (o->unk520 != 0x1015) {
            Char_StartMotion(o, 0x1015, 0.0f, 40.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Sets up an actor whose health is gone: flags it, stops its motion, requests its room owner and plays its death
   sound. */
void func_005A3510(DrawObjFull *o) {
    FIELD(o, u16, 0x546) |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        FIELD(o, u8, 0x54B) = 0xA0;
        FIELD(o, s32, 0xBB8) |= 0x140;
        FIELD(o, u8, 0xd14) = 1;
        FIELD(o, s16, 0x540) = 0;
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
void func_005A35F0(DrawObjFull *o) {
    FIELD(o, u16, 0x546) |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        FIELD(o, u8, 0x54B) = 0xA0;
        FIELD(o, s32, 0xBB8) |= 0x140;
        FIELD(o, u8, 0xd14) = 1;
        FIELD(o, s16, 0x540) = 0;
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
