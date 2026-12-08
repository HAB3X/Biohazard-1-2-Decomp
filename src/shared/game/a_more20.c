/* GAME.BIN: small animation-track, actor-state and effect routines. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"

/* File 2 names these callees by its own addresses. */
#ifdef VERSION_F2
#define select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390 select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#define request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0 request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#define switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0 switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30
#endif

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 pad8[4];
    s8 unkC;
} AnimTrack;

/* The members of an actor's chase state that object.h does not name yet. */
typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    u8 pad12[0x9A - 0x12];
    s16 unk9A;
    u8 pad9C[VER(0xBA1, 0xBB9) - 0x9C];
    u8 unkBA1;
    u8 padBA2[VER(0xBD4, 0xBEC) - VER(0xBA2, 0xBBA)];
    f32 unkBD4;
#ifdef VERSION_F2
    u8 padBD8[4];
#endif
    s16 unkBD8;
    u8 padBDA[VER(0xBE9, 0xBFD) - VER(0xBDA, 0xBF6)];
    u8 unkBE9;
    u8 padBEA[VER(0xC37, 0xC55) - VER(0xBEA, 0xBFE)];
    u8 unkC37;
} ChaseView;

typedef struct {
    u8 pad0[0x214];
    f32 unk214;
} FadeEffectView;

typedef struct {
    u8 pad0[VER(0xCCC, 0xCE4)];
    u8 color[4];
} ColorView;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} RenderWorkView;

typedef struct {
    u8 pad0[0x1F8];
    s32 unk1F8;
} EffectView;

/* The members of the 0x61C3E0 actor's states that object.h does not name yet. */
typedef struct {
    u8 pad0[0x9A];
    s16 unk9A;
    u8 pad9C[VER(0x54A, 0x546) - 0x9C];
    u16 unk54A;
    u8 pad54C[VER(0xBA1, 0xBB9) - VER(0x54C, 0x548)];
    u8 unkBA1;
    u8 padBA2[VER(0xBD8, 0xBF4) - VER(0xBA2, 0xBBA)];
    s16 unkBD8;
    s16 unkBDA;
    u8 padBDC[VER(0xC2B, 0xC3B) - VER(0xBDC, 0xBF8)];
    u8 unkC2B;
} Actor61View;

/* The members of the base actor's states that object.h does not name yet. */
typedef struct {
    u8 pad0[0x12];
    s16 unk12;
    u8 pad14[0x32 - 0x14];
    u8 unk32;
    u8 pad33[0x9A - 0x33];
    s16 unk9A;
    u8 pad9C[VER(0x54A, 0x546) - 0x9C];
    u16 unk54A;
    u8 pad54C[VER(0xBA5, 0xBBD) - VER(0x54C, 0x548)];
    u8 unkBA5;
    u8 padBA6[VER(0xBD8, 0xBF4) - VER(0xBA6, 0xBBE)];
    s16 unkBD8;
    u8 padBDA[VER(0xC2B, 0xC48) - VER(0xBDA, 0xBF6)];
    u8 unkC2B;
    u8 padC2C[2];
    s16 unkC2E;
    u8 padC30[VER(0xC36, 0xC54) - VER(0xC30, 0xC4E)];
    u8 unkC36;
    u8 unkC37;
    u8 padC38[VER(0xC94, 0xCB0) - VER(0xC38, 0xC56)];
    u32 unkC94;
    u8 padC98[VER(0xD28, 0xD40) - VER(0xC98, 0xCB4)];
    f32 unkD28;
} BaseView;

/* The members of the hidden 0x61C3E0 actor's states that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0x54A, 0x546)];
    u16 unk54A;
    u8 pad54C[VER(0xBA3, 0xBBB) - VER(0x54C, 0x548)];
    u8 unkBA3;
    u8 padBA4[VER(0xBA5, 0xBBD) - VER(0xBA4, 0xBBC)];
    u8 unkBA5;
    u8 padBA6[VER(0xBB1, 0xBC9) - VER(0xBA6, 0xBBE)];
    u8 unkBB1;
    u8 padBB2[VER(0xC2B, 0xC48) - VER(0xBB2, 0xBCA)];
    u8 unkC2B;
} HiddenView;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    u8 pad12[0x115 - 0x12];
    u8 unk115;
    u8 pad116[VER(0xB1E, 0xB36) - 0x116];
    u8 unkB1E;
    u8 unkB1F;
} ContactView;

/* match: the saved action bytes of an actor's chase state (see ChaseView) at 0xBE8 and 0xBE9. */
typedef struct {
    u8 pad0[VER(0xBE8, 0xBFC)];
    u8 unkBE8;
    u8 unkBE9;
} SavedActionView;

extern u8 D_0030659C[];
extern f32 D_00239DFC;
extern u8 D_0023BF7C;
extern f32 D_006F4DC0[][3];
extern f32 D_00239E18;
extern Vec3 D_006DAD60;
void flvecRotY(f32 angle, f32 *v);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void set_variant_f_action_state_and_initialize_counters_candidate(DrawObjFull *o, s32 act, s32 step);
extern u32 D_0048AD90[];
extern u8 D_0071A000[][0x60];
extern u8 D_00386310[];
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(DrawObjFull *o, s32 motion);
void func_006290E0(DrawObjFull *o, s32 act, s32 step);
void func_00628FA0(DrawObjFull *o);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(DrawObjFull *o);
s32 admit_room_owned_actor_record_flag_then_select_related_target_by_score(DrawObjFull *o);
void func_006050D0(DrawObjFull *o);
s32 probe_actor_60f710_yaw_offset_segment_and_copy_normal_point_candidate(DrawObjFull *o, f32 *a, f32 *b, s32 yaw, f32 reach);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(DrawObjFull *o, s32 motion);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(DrawObjFull *o);
void pick_random_step(DrawObjFull *o);
u16 func_001ADEF0(s32 n);
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 a, s32 b, DrawObjFull *player);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(DrawObjFull *o, s32 a);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(DrawObjFull *o);
s32 Thing_TakeCandidateTarget(DrawObjFull *o);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(DrawObjFull *o);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(DrawObjFull *o, s16 motion, f32 start, f32 blend);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(DrawObjFull *o, s32 motion, f32 start);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(DrawObjFull *o, s32 act, s32 step);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(DrawObjFull *o);
void refresh_actor_control_and_snapshot_current_substate_candidate(DrawObjFull *o);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(DrawObjFull *o);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *o, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *o, s32 act, s32 step);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(DrawObjFull *o);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(DrawObjFull *o, s32 a);
void select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(DrawObjFull *o);
/* match: tick_spin_in_place calls it with the actor only (a1 keeps the 250 set for the call before); the other caller passes the range. */
s32 Thing_PickTarget();
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(DrawObjFull *o);
extern f32 D_00239DB0;

s8 advance_animation_track_frame_and_boundary_flags(void *l, f32 speed);
void func_00192BD0(void *anim, f32 frame, u16 layer);
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(DrawObjFull *o, s32 motion);
void activate_actor_animation_track_banks(DrawObjFull *o);
void choose_actor_60bd20_target_approach_or_contact_state_candidate(DrawObjFull *o);
void update_actor_60bd20_oscillating_yaw_bias_and_clamped_turn_candidate(DrawObjFull *o, s16 yaw, s32 limit);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(DrawObjFull *o, s32 motion, f32 start);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(DrawObjFull *o);
s16 S16_ClampAbs(s16 v, s16 lim);
void update_delayed_sampled_effect_with_restart_release_or_hold_completion_modes(Obj250L *e);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
void add_delta_and_clamp_resource_counted_child_scalar_channels_to_unit_interval(Obj250L *e, f32 delta);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 a);
void func_00620530(Obj250L *p);

/* Advances one animation track by the frame speed (doubled when the flag is set) and applies the frame it reaches to the model. */
s32 tick_track_frame(void *model, AnimTrack *track, f32 speed) {
    s32 result;

    if (D_0030659C[0]) {
        speed *= 2.0f;
    }
    if (track->unkC == 0 && !(track->unk0 < track->unk4)) {
        return 1;
    }
    result = advance_animation_track_frame_and_boundary_flags(track, speed);
    /* match: both arms are the same call; the original keeps two copies of it. */
    switch (result) {
    case 2:
        func_00192BD0(model, track->unk0, 0);
        break;
    default:
        func_00192BD0(model, track->unk0, 0);
        break;
    }
    return result;
}

/* Variant F idle: turns toward its target until close, then chooses the next action; it moves at the speed its row gives. */
void tick_variant_f_turn(DrawObjFull *o) {
    ChaseView *v = (ChaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 1, 0.0f);
        activate_actor_animation_track_banks(o);
        v->unk9A = D_0023BF7C * 0x16C;
        break;
    case 1:
        if (--o->unkE < 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(o);
        } else {
            if (v->unkBD4 < 100.0f) {
                choose_variant_f_target_action_or_turn_from_relationship_candidate(o);
            } else {
                o->unk92 += S16_ClampAbs(v->unkBD8, v->unk9A);
            }
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[v->unkBA1][0]);
        break;
    }
}

/* Chases the target: picks a new state when the timer runs out or the target is near, otherwise turns toward it. */
void tick_chase_turn(DrawObjFull *o) {
    ChaseView *v = (ChaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(o, 4);
        activate_actor_animation_track_banks(o);
        if (v->unkBE9 != 6) {
            v->unk9A = 0;
            v->unk10 = 60 / D_0023BF7C;
            v->unkC37 = o->act[3];
        }
        break;
    case 1:
        if (--o->unkE < 0) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(o);
        } else {
            if (v->unkBD4 < 150.0f) {
                choose_actor_60bd20_target_approach_or_contact_state_candidate(o);
            } else {
                update_actor_60bd20_oscillating_yaw_bias_and_clamped_turn_candidate(o, v->unkBD8, 0x638E);
            }
        }
        tick_actor_animation_tracks_candidate(o, D_00239DFC);
        break;
    }
}

/* Waits for an event flag, plays a sound, then fades the effect out at an accelerating rate and releases it. */
void tick_flag_fade_effect(Obj250L *e) {
    FadeEffectView *v = (FadeEffectView *)e;

    update_delayed_sampled_effect_with_restart_release_or_hold_completion_modes(e);
    if (e->unk8[3] == 0) {
        s16 id = e->unk12;
        u32 word = D_0048AD90[id >> 5];

        if (word & (1 << (id & 0x1F))) {
            e->unk8[3] = 1;
            e->unk12 = 0x1E;
            e->unkF0 = D_00239DB0;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0xC4);
        }
    } else if (e->unk12-- != 0) {
        v->unk214 -= e->unkF0;
        e->unkF0 += D_00239DB0;
        if (v->unk214 < 0.0f) {
            release_render_work_child_matrix_records_candidate(e);
            func_00620530(e);
        } else {
            add_delta_and_clamp_resource_counted_child_scalar_channels_to_unit_interval(e, -e->unkF0);
        }
    }
}

/* Variant F idle with motion 2: turns toward its target until close, then chooses the next action. */
void tick_variant_f_turn_2(DrawObjFull *o) {
    ChaseView *v = (ChaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 2, 0.0f);
        activate_actor_animation_track_banks(o);
        v->unk9A = D_0023BF7C * 0x16C;
        break;
    case 1:
        if (--o->unkE < 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(o);
        } else {
            if (v->unkBD4 < 100.0f) {
                choose_variant_f_target_action_or_turn_from_relationship_candidate(o);
            } else {
                o->unk92 += S16_ClampAbs(v->unkBD8, v->unk9A);
            }
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[v->unkBA1][1]);
        break;
    }
}

/* Variant F turn: plays motion 3 or 4 by the turn direction, then turns until the angle is small and returns to the idle state. */
void tick_variant_f_turn_3(DrawObjFull *o) {
    ChaseView *v = (ChaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (v->unkBD8 < 0) {
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 3, 0.0f);
        } else {
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 4, 0.0f);
        }
        activate_actor_animation_track_banks(o);
        v->unk9A = D_0023BF7C * 0x16C;
        break;
    case 1:
        if (--o->unkE < 0 || (v->unkBD8 < 0x800 && v->unkBD8 > -0x800)) {
            set_variant_f_action_state_and_initialize_counters_candidate(o, 1, o->act[3]);
        } else {
            o->unk92 += S16_ClampAbs(v->unkBD8, v->unk9A);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Chase start: plays motion 0, and after a certain earlier action rotates the position by the heading's fraction of the full circle. */
void start_chase_rotated(DrawObjFull *o) {
    SavedActionView *v = (SavedActionView *)o;
    Vec3 offset;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(o, 0);
        activate_actor_animation_track_banks(o);
        if (v->unkBE8 == 4 && v->unkBE9 == 1) {
            offset = D_006DAD60;
            flvecRotY(D_00239E18 * (f32)(s32)(u16)o->unk92 / 65536.0f, (f32 *)&offset);
            func_3404F0(o->unk38, o->unk38, (f32 *)&offset);
            *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
        }
        break;
    case 1:
        if (--o->unkE < 0) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(o);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Waits 300 frames in a hidden pose, then clears the record flag, sends the action change and returns to state 1. */
void tick_wait_then_reset(DrawObjFull *o) {
    Actor61View *v = (Actor61View *)o;

    v->unk54A |= 5;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 1;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 6, 0.0f);
        activate_actor_animation_track_banks(o);
        o->unkE = 300 / D_0023BF7C;
        break;
    case 1:
        if (--o->unkE < 0) {
            v->unkC2B = 0;
            D_0071A000[o->unkB98][0x5A] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Starts motion 0xA or 0xB, turns toward the target at the speed its row gives, and hands over to the intermediate phases. */
void tick_motion_select_turn(DrawObjFull *o) {
    Actor61View *v = (Actor61View *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0xA, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0xB, 0.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (--o->unkE < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(o);
        } else {
            o->unk92 += S16_ClampAbs(v->unkBD8, v->unkBDA);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[v->unkBA1][0]);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(o);
        break;
    }
}

/* Turns toward the target at a rate set by the frame factor, and hands over to the next state when the angle is too large. */
void tick_turn_to_target(DrawObjFull *o) {
    Actor61View *v = (Actor61View *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0xD, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0xC, 0.0f);
        }
        v->unk9A = D_0023BF7C * 585;
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (--o->unkE < 0 || v->unkBD8 > 0x7000 || v->unkBD8 < -0x7000) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0xB);
        } else {
            o->unk92 += S16_ClampAbs((s16)(u16)(v->unkBD8 + 0x8000), v->unk9A);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(o);
        break;
    }
}

/* Spins in place in the direction given by the sub-step until its timer ends, then picks an idle variant or aligns to a target. */
void tick_spin_in_place(DrawObjFull *o) {
    Actor61View *v = (Actor61View *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->act[3] != 0) {
            v->unk9A = D_0023BF7C * 585;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0xC, 0.0f);
        } else {
            v->unk9A = D_0023BF7C * -585;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0xD, 0.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->unk92 += v->unk9A;
        if (--o->unkE < 0) {
            select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(o, 0xFA);
        } else {
            if (Thing_PickTarget(o)) {
                select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(o);
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(o);
        break;
    }
}

/* Clears the owner's timer and the record flag, plays motion 0x28, and picks the next state once it ends. */
void tick_motion_28(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x28);
        D_00386310[o->unkB98] = 0xFF;
        if (o->unk544 <= 0) {
            o->unk544 = o->unk546;
        }
        v->unkC2E = 0;
        D_0071A000[o->unkB98][0x75] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (o->unk544 <= 0) {
                func_006290E0(o, 4, 0);
            } else {
                func_00628FA0(o);
            }
        }
        break;
    }
}

/* Lowers the actor by 150 units, restores its health, plays motion 0x2E, and picks the base state when it ends. */
void tick_motion_2e(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    v->unkBA5 = 1;
    v->unk32 = 0xFF;
    v->unk54A |= 0xC;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        v->unkC37 = 0;
        o->visible = 1;
        o->unk38[1] = v->unkD28 - 150.0f;
        o->unk544 = o->unk546;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x2E);
        v->unk12 = 600 / D_0023BF7C;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(o);
        }
        break;
    case 0xA:
        o->act[2] = 0;
        break;
    }
}

/* Plays motion 0x26 with the health set to zero, then picks the terminal state by what the record says. */
void tick_motion_26(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    v->unk32 = 0xFF;
    v->unkC94 |= 0x201;
    v->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk544 = 0;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x26);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (D_0071A000[o->unkB98][0x74] == 1) {
                func_006290E0(o, 4, 4);
            } else {
                func_006290E0(o, 4, 3);
            }
        }
        break;
    }
}

/* Waits hidden for a related target, then reappears, plays motion 0x2A and clears the record flag; then picks state 1 step 0x10. */
void tick_motion_2a(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    v->unkBA5 = 1;
    v->unk54A |= 8;
    switch (o->act[2]) {
    case 0:
        o->visible = 0;
        if (admit_room_owned_actor_record_flag_then_select_related_target_by_score(o)) {
            o->act[2]++;
            func_006050D0(o);
            v->unkC36 = 7;
        }
        break;
    case 1:
        o->act[2]++;
        o->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x2A);
        v->unkC2B = 0;
        D_0071A000[o->unkB98][0x5A] = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_006290E0(o, 1, 0x10);
        }
        break;
    }
}

/* Like tick_motion_2a, with the actor lowered by 150 units and motion 0x2D; afterwards it reacts to its target or picks the base state. */
void tick_motion_2d(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    v->unkBA5 = 1;
    v->unk54A |= 8;
    switch (o->act[2]) {
    case 0:
        o->visible = 0;
        if (admit_room_owned_actor_record_flag_then_select_related_target_by_score(o)) {
            o->act[2]++;
            func_006050D0(o);
            v->unkC36 = 7;
        }
        break;
    case 1:
        o->act[2]++;
        o->visible = 1;
        o->unk38[1] = v->unkD28 - 150.0f;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x2D);
        v->unkC2B = 0;
        D_0071A000[o->unkB98][0x5A] = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (Thing_PickTarget(o, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
            } else {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(o);
            }
        }
        break;
    }
}

/* Waits hidden for a related target, then holds motion 8 for 300 frames at the frame factor and picks the next reaction. */
void tick_motion_08(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->visible = 0;
        if (admit_room_owned_actor_record_flag_then_select_related_target_by_score(o)) {
            o->act[2]++;
            func_006050D0(o);
            v->unkC36 = 7;
        }
        break;
    case 1:
        o->act[2]++;
        o->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
        activate_actor_animation_track_banks(o);
        o->unkE = 300 / D_0023BF7C;
        v->unkC2B = 0;
        D_0071A000[o->unkB98][0x5A] = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        break;
    case 2:
        if (--o->unkE < 0) {
            if (Thing_PickTarget(o, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
            } else {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(o);
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays motion 0x27 and waits, suspended until the owner's timer ends or its health bar runs out, then picks state 4. */
void tick_motion_27(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    v->unk32 = 0xFF;
    v->unkC94 |= 0x201;
    v->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x27);
        activate_actor_animation_track_banks(o);
        func_006050D0(o);
        if (o->unkE < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(o);
            o->act[2] = 2;
            o->unk544 = 0;
        }
        break;
    case 1:
        if (--o->unkE < 0) {
            func_006290E0(o, 4, 1);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        if (D_00386310[o->unkB98] == 0xFF) {
            func_006290E0(o, 4, 1);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 5:
        o->act[2] = 2;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x27);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Plays motion 0x2B, waits for a related target, then plays motion 0x1A from frame 156 and reselects the next state. */
void tick_motion_2b(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    v->unkBA5 = 1;
    v->unk54A |= 8;
    switch (o->act[2]) {
    case 0:
        o->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x2B);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (admit_room_owned_actor_record_flag_then_select_related_target_by_score(o)) {
            o->act[2]++;
            func_006050D0(o);
            v->unkC36 = 7;
        } else {
            tick_actor_animation_tracks_candidate(o, 1.0f);
        }
        break;
    case 2:
        o->act[2]++;
        v->unkC2B = 0;
        D_0071A000[o->unkB98][0x5A] = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        o->unkC40[0] = 156.0f;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x1A);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (Thing_PickTarget(o, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
            } else {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(o);
            }
        }
        break;
    }
}

/* Turns toward the target with motion 0x10 or 0x11 until the angle is small, then restores the step saved in the sub-step. */
void tick_motion_turn_10(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (v->unkBD8 < 0) {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x10);
        } else {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x11);
        }
        activate_actor_animation_track_banks(o);
        v->unk9A = D_0023BF7C * 0xB6;
        break;
    case 1:
        if (--o->unkE < 0 || (v->unkBD8 < 0x800 && v->unkBD8 > -0x800)) {
            func_006290E0(o, 1, o->act[3]);
        } else {
            o->unk92 += S16_ClampAbs(v->unkBD8, v->unk9A);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(o);
        break;
    }
}

/* Plays the motion in the sub-step, then runs it until the tracks loop the set number of times or a target shows up. */
void tick_motion_variant_loop(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (v->unkC37 == 0) {
            o->visible = 1;
        }
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, o->act[3]);
        activate_actor_animation_track_banks(o);
        if (o->act[3] != 0) {
            o->unkE = 1;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            if (--o->unkE <= 0) {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(o);
            }
        } else {
            if (Thing_PickTarget(o, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
            }
        }
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(o);
        break;
    }
}

/* Turns in the direction given by the sub-step at a fixed rate until the timer ends or a target shows up. */
void tick_timed_turn(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->act[3] != 0) {
            v->unk9A = D_0023BF7C * 0xB6;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x11);
        } else {
            v->unk9A = D_0023BF7C * -0xB6;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x10);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (--o->unkE < 0) {
            select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(o);
        } else {
            if (Thing_PickTarget(o, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
            } else {
                o->unk92 += v->unk9A;
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(o);
        break;
    }
}

/* Plays the motion in the sub-step and holds it; reselects a reaction when the timer ends or the target's bearing is too far off. */
void tick_motion_hold_reselect(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, o->act[3]);
        activate_actor_animation_track_banks(o);
        if (o->act[3] != 0) {
            o->act[2] = 2;
        }
        break;
    case 1:
        if (--o->unkE < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            if (v->unkBD8 > 0x4000 || v->unkBD8 < -0x4000) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        }
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(o);
        break;
    }
}

/* Plays recovery motion 0x2F for 600 frames at the frame factor, then motion 6, and returns to the base route state. */
void tick_motion_2f(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    v->unk32 = 0xFF;
    v->unk54A |= 0xC;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        v->unkC37 = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x2F);
        v->unk12 = 600 / D_0023BF7C;
        func_006050D0(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_006290E0(o, 1, 2);
        }
        break;
    case 2:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 6);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0;
        }
        break;
    case 0xA:
        o->act[2] = 0;
        break;
    }
}

/* Turns the actor a ninth of a turn for two particular poses, plays motion 0x25, and picks state 4 by whether any health is left. */
void tick_motion_25(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->unk520 == 0x23 || o->unk520 == 0x24) {
            o->unk92 += 0xE39;
        }
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x25);
        activate_actor_animation_track_banks(o);
        if (o->unkE < 0) {
            o->act[2] = 2;
        }
        break;
    case 1:
        if (--o->unkE < 0) {
            if (o->unk544 <= 0) {
                func_006290E0(o, 4, 2);
            } else {
                func_006290E0(o, 4, 1);
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_006290E0(o, 4, 2);
        }
        break;
    }
}

/* Plays motion 0x28 with the health restored, then gets up into state 1 by how far the target's bearing is off. */
void tick_get_up(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 0x28, 0.0f);
        D_00386310[o->unkB98] = 0xFF;
        if (o->unk544 <= 0) {
            o->unk544 = o->unk546;
        }
        v->unkC2E = 0;
        D_0071A000[o->unkB98][0x75] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (v->unkBD8 > 0x1555 || v->unkBD8 < -0x1555) {
                v->unk12 = 0;
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(o, 1, 0xC);
                o->act[3] = 0xA;
            } else {
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(o, 1, 0xA);
            }
        }
        break;
    }
}

/* Plays motion 0x27 after state 4, 0x29 or 0x2B after state 5 by its step, or the motion saved in the sub-step. */
void select_terminal_motion(DrawObjFull *o) {
    if (o->act[0] == 4) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x27, 0.0f, 0.0f);
    } else if (o->act[0] == 5) {
        switch (o->act[1]) {
        case 0:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x29, 0.0f, 0.0f);
            break;
        case 2:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x2B, 0.0f, 0.0f);
            break;
        default:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0, 0.0f, 0.0f);
            break;
        }
    } else {
        /* match: the original sign-extends the byte before the call. */
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, (s16)(s32)o->act[3], 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(o);
}

/* Fades the actor's colour out over a second, then goes dormant: the record flag is set and state 5 is entered. */
void tick_fade_out_dormant(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;
    ColorView *tint = (ColorView *)o;
    s16 frames;
    u8 level;

    v->unk32 = 0xFF;
    v->unkC94 |= 0x201;
    v->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        frames = 60 / D_0023BF7C;
        o->unkC = frames;
        o->unkE = frames;
        o->unk544 = 0;
        break;
    case 1:
        if (--o->unkE <= 0) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(o, 5, 5);
            v->unkC2B = 6;
            D_0071A000[o->unkB98][0x5A] = 6;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        } else {
            level = o->unkE * 255 / o->unkC;
            tint->color[3] = tint->color[0] = tint->color[1] = tint->color[2] = level;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(o, 0.0f);
}

/* Fades the colour out over a second, then enters state 5 and sets the record flag to 2. */
void tick_fade_out_hidden(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;
    ColorView *tint = (ColorView *)o;
    s16 frames;
    u8 level;

    v->unk32 = 0xFF;
    v->unkC94 |= 0x201;
    v->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk544 = 0;
        frames = 60 / D_0023BF7C;
        o->unkC = frames;
        o->unkE = frames;
        break;
    case 1:
        if (--o->unkE <= 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 5, 1);
            v->unkC2B = 2;
            D_0071A000[o->unkB98][0x5A] = 2;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        } else {
            level = o->unkE * 255 / o->unkC;
            tint->color[3] = tint->color[0] = tint->color[1] = tint->color[2] = level;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(o, 0.0f);
}

/* Stays hidden until the record's signal byte is set, plays motion 6 for a time taken from a byte, then shows its final state. */
void tick_hidden_signal(DrawObjFull *o) {
    HiddenView *v = (HiddenView *)o;

    v->unk54A |= 5;
    v->unkBA5 = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        v->unkBA3 = 0;
        break;
    case 1:
        if (D_0071A000[o->unkB98][0x5E] != 0) {
            o->act[2]++;
            o->visible = 1;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 6, 0.0f);
            activate_actor_animation_track_banks(o);
            o->unkE = v->unkBB1 * 60 / D_0023BF7C;
        }
        break;
    case 2:
        if (--o->unkE < 0) {
            o->act[2]++;
            v->unkC2B = 6;
            D_0071A000[o->unkB98][0x5A] = 6;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 3:
        o->visible = 0;
        break;
    }
}

/* With a target: plays motion 0x16, attaches contact 0x12, takes the target once the tracks finish, then plays motion 0x17. */
void tick_contact_sequence(DrawObjFull *o) {
    ContactView *v = (ContactView *)o;

    if (o->unk24 != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 0x16, 0.0f);
            v->unk115 &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x12, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                o->act[2]++;
                v->unk115 |= 1;
            } else if (v->unkB1E == 1) {
                if (Thing_TakeCandidateTarget(o)) {
                    save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(o, 2, 2);
                }
            }
            break;
        case 2:
            o->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 0x17, 0.0f);
            break;
        case 3:
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(o);
            }
            break;
        }
    }
}

/* Goes through a door: sets its heading and position from the door's data, runs the interaction update, and waits 30 frames. */
void tick_door_pose(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    v->unk54A = 0xF;
    v->unk32 = 0xFF;
    v->unkC94 |= 0x201;
    v->unkBA5 = 0;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 1;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (u8)(D_0071A000[o->unkB98][0x54] - 0x10), o);
        o->unk92 = o->unkAC8;
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unkABC;
        o->unkE = 0x1E;
        request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(o, 1);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->unkE <= 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(o);
        }
        break;
    }
}

/* Roams: turns back and forth around a random bias, looks for a target, and picks a random step when the timer ends. */
void tick_roam(DrawObjFull *o) {
    ChaseView *v = (ChaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(o, 3);
        activate_actor_animation_track_banks(o);
        if (v->unkBE9 != 3) {
            v->unk9A = 0;
            v->unk10 = 60 / D_0023BF7C;
            v->unkC37 = func_001ADEF0(1) & 1;
        }
        o->act[3] = (func_001ADEF0(1) & 0x1F) - 0xF;
        break;
    case 1:
        if (--o->unkE < 0) {
            pick_random_step(o);
        } else {
            update_actor_60bd20_oscillating_yaw_bias_and_clamped_turn_candidate(o, o->act[3], 0x2AAB);
            if (Thing_PickTarget(o, 0xFA)) {
                choose_actor_60bd20_target_approach_or_contact_state_candidate(o);
            }
        }
        tick_actor_animation_tracks_candidate(o, D_00239DFC);
        break;
    }
}

/* Recoils from the surface in front or behind it, chosen by a flag, then picks the next target action or idles. */
void tick_recoil(DrawObjFull *o) {
    ContactView *v = (ContactView *)o;
    f32 hit[3];
    f32 normal[3];
    s32 motion;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (v->unkB1F != 0) {
            motion = 0xB;
            if (probe_actor_60f710_yaw_offset_segment_and_copy_normal_point_candidate(o, hit, normal, 0, 150.0f)) {
                v->unk10 = 1;
            } else {
                v->unk10 = 0;
            }
        } else {
            motion = 0xA;
            if (probe_actor_60f710_yaw_offset_segment_and_copy_normal_point_candidate(o, hit, normal, -0x8000, 150.0f)) {
                v->unk10 = 2;
            } else {
                v->unk10 = 0;
            }
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, motion);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (Thing_PickTarget(o, 0xFA)) {
                choose_actor_60f710_next_target_action_or_secondary_three_candidate(o);
            } else {
                choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(o);
            }
        }
        break;
    }
}
