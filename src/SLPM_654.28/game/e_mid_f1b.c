/* GAME.BIN (File 1): actor turn, approach, roam, glide, fade and relocation states. */

#include "common.h"
#include "ver.h"
#include "object.h"

/* The members of a turning actor's state that object.h does not name yet. */
typedef struct {
    u8 pad0[0x10];
    s16 target;
    u8 pad12[0x115 - 0x12];
    u8 flags;
    u8 pad116[0xB1F - 0x116];
    u8 hitDirection;
    u8 padB20[0xBD8 - 0xB20];
    s16 turn;
} TurnStateView;

/* The members of an approaching actor's state that object.h does not name yet. */
typedef struct {
    u8 pad0[0x10];
    s16 timer;
    u8 pad12[0x98 - 0x12];
    s16 closeMode;
    u8 pad9A[0xBD4 - 0x9A];
    f32 distance;
    s16 bearing;
    u8 padBDA[0xC38 - 0xBDA];
    u8 effectCounter[0xC44 - 0xC38];
    f32 goal[3];
} ApproachView;

/* The members of a roaming actor's state that object.h does not name yet. */
typedef struct {
    u8 pad0[0xB9D];
    s8 routeGroup;
    u8 padB9E[0xBA1 - 0xB9E];
    u8 speedRow;
    u8 padBA2[0xBDA - 0xBA2];
    s16 turnStep;
    u8 padBDC[0xC44 - 0xBDC];
    f32 goal[3];
    u8 padC50[0xC86 - 0xC50];
    u8 timerRow;
} RoamView;

typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} SpeedRow;

/* A scene relocation record: where the actor reappears. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;

/* The members of a fading actor's state that object.h does not name yet. */
typedef struct {
    u8 pad0[0x32];
    u8 unk32;
    u8 pad33[0xBA3 - 0x33];
    u8 unkBA3;
    u8 padBA4[0xBA5 - 0xBA4];
    s8 unkBA5;
    u8 padBA6[0xBB5 - 0xBA6];
    u8 slot;
    u8 padBB6[0xC94 - 0xBB6];
    u32 flags;
    u8 padC98[0xCCC - 0xC98];
    u8 color[4];
} FadeView;

/* The members of a hidden actor's state that object.h does not name yet. */
typedef struct {
    u8 pad0[0xB99];
    u8 variant;
    u8 padB9A[0xBA5 - 0xB9A];
    s8 unkBA5;
    u8 padBA6[0xBB5 - 0xBA6];
    u8 slot;
    u8 padBB6[0xC2B - 0xBB6];
    s8 unkC2B;
    u8 padC2C[2];
    s16 unkC2E;
    u8 padC30[0xC82 - 0xC30];
    s8 unkC82;
    u8 padC83[0xCCC - 0xC83];
    u8 color[4];
    u8 padCD0[0xD2C - 0xCD0];
    f32 unkD2C;
} HiddenView;

/* The members of a walking actor's state that object.h does not name yet. */
typedef struct {
    u8 pad0[0xB9D];
    s8 routeGroup;
    u8 padB9E[0xBA1 - 0xB9E];
    u8 speedRow;
    u8 padBA2[0xBDA - 0xBA2];
    s16 turnStep;
    u8 padBDC[0xBE8 - 0xBDC];
    u8 savedAct0;
    u8 savedAct1;
    u8 padBEA[0xC44 - 0xBEA];
    f32 goal[3];
} WalkView;

/* The members of a recoiling actor's state that object.h does not name yet. */
typedef struct {
    u8 pad0[0xBA5];
    s8 unkBA5;
    u8 padBA6[0xC82 - 0xBA6];
    s8 unkC82;
} RecoilView;

/* The members of a gliding actor's state that object.h does not name yet. */
typedef struct {
    u8 pad0[0xC82];
    u8 unkC82;
    u8 padC83[0xCA4 - 0xC83];
    f32 target[3];
    f32 step[3];
    s16 frames;
    s16 targetYaw;
    s16 yawStep;
    u8 savedAct[4];
    s16 savedTimerC;
    s16 savedTimerE;
} GlideView;

/* The members of an approaching enemy's state that object.h does not name yet. */
typedef struct {
    u8 pad0[0xBA1];
    u8 speedRow;
    u8 padBA2[0xBD4 - 0xBA2];
    f32 distance;
    s16 bearing;
} ApproachState;

/* The members of the alternating-motion state that object.h does not name yet. */
typedef struct {
    u8 pad0[0x12];
    s16 repeats;
    u8 pad14[0xBA5 - 0x14];
    s8 unkBA5;
    u8 padBA6[0xC2B - 0xBA6];
    s8 unkC2B;
    u8 padC2C[0xC82 - 0xC2C];
    s8 unkC82;
} AltView;

/* The members of the alpha-fading actor's state that object.h does not name yet. */
typedef struct {
    u8 pad0[0x32];
    u8 unk32;
    u8 pad33[0xF5 - 0x33];
    s8 unkF5;
    u8 padF6[0x199 - 0xF6];
    s8 collisionMask;
    u8 pad19A[0xBA3 - 0x19A];
    s8 unkBA3;
    u8 padBA4[0xC2B - 0xBA4];
    s8 unkC2B;
    u8 padC2C[0xC94 - 0xC2C];
    u32 flags;
    u8 padC98[0xCA0 - 0xC98];
    s8 alphaStep;
    u8 alpha;
} AlphaView;

/* The members of an actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0xCB0];
    u8 unkCB0;
} ObjectView;

static inline s32 IdS32(s32 v) {
    return v;
}

extern u8 D_0071A000[][0x60];
extern u8 D_0023BF7C;
extern SpeedRow D_006F4DC0[];
extern u8 D_00386310[];
extern u8 D_0048AEB0[];
extern u8 D_0048BF7D[];
extern u32 D_0023BE14;
extern DrawObjFull D_00476DD0[];

void activate_actor_animation_track_banks(DrawObjFull *o);
void Char_FindFloor(DrawObjFull *o, f32 *p, s32 want);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(DrawObjFull *o);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(DrawObjFull *o);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(DrawObjFull *o);
s8 classify_floor_ahead(DrawObjFull *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
u16 func_001ADEF0(s32 n);
void func_005AF150(DrawObjFull *o);
void func_005E3A90(DrawObjFull *o);
void func_005E3AF0(DrawObjFull *o, s32 aim);
s32 func_005E43C0(DrawObjFull *o);
void func_006050D0(DrawObjFull *o);
void func_3404F0(f32 *out, f32 *a, f32 *b);
s16 func_346C50(f32 *from, f32 *to);
s32 get_first_room_owner(u16 slot);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(DrawObjFull *o, s32 a);
void refresh_actor_control_and_snapshot_current_substate_candidate(DrawObjFull *o);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(DrawObjFull *o, s32 restart, s8 group);
void request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(DrawObjFull *o, s32 motion);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *o, s32 motion, f32 start);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(DrawObjFull *o, s32 a);
s16 S16_ClampAbs(s16 v, s16 limit);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void save_actor_60f710_state_transition_and_select_event_code_candidate(DrawObjFull *o, s32 a, s32 b);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(DrawObjFull *o, s32 act, s32 step);
void select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(DrawObjFull *o);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(DrawObjFull *o);
s8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(DrawObjFull *o);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(DrawObjFull *o);
void select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(DrawObjFull *o, s32 a);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(DrawObjFull *o);
s8 steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(DrawObjFull *o);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(DrawObjFull *o, s32 motion);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(DrawObjFull *o, s32 motion, f32 start);
s32 test_filtered_segment_along_selected_actor_displacement_length_candidate(DrawObjFull *o, f32 length);
s8 test_floor_drops_toward_target(DrawObjFull *o);
s32 Thing_IsPlayerHidden(DrawObjFull *o, s8 player);
s32 Thing_PickTarget(DrawObjFull *o, s32 range);
s32 Thing_TurnBy(DrawObjFull *o, s16 diff, s16 step);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(DrawObjFull *o, u8 *counter);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *o, s32 a, s32 b);
void turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(DrawObjFull *o, f32 *to, s32 limit);
void turn_actor_toward_xyz_via_signed_heading_error_and_bounded_step_candidate(DrawObjFull *o, f32 *to, s16 step);

/* Turns the actor around by the stored half-turn: plays motion 0x1C first when the turn is large (otherwise it skips the half-turn), turns in place, then plays motion 0x13 and picks the next action. */
void tick_turn_around(DrawObjFull *o) {
    TurnStateView *v = (TurnStateView *)o;

    switch (o->act[2]) {
    case 0:
        v->target = v->turn + o->unk92;
        if (v->turn >= 0x5000 || v->turn < -0x4FFF) {
            o->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0x1C);
        } else {
            o->act[2] += 2;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0);
        }
        v->flags &= 0xFE;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            o->unk92 = o->unk92 - 0x8000;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(o, 0);
        }
        break;
    case 2:
        if (Thing_TurnBy(o, v->target - o->unk92, 0x800) != 0) {
            o->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0x13);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            v->flags |= 1;
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(o);
        }
        break;
    }
}

/* Turns the actor around by the stored half-turn: plays motion 0x1C first when the turn is large (otherwise it skips the half-turn), turns in place, then plays motion 0x15 and, once it ends, turns the actor 0x5000 further and picks the next action. */
void tick_turn_around_yaw_offset(DrawObjFull *o) {
    TurnStateView *v = (TurnStateView *)o;

    switch (o->act[2]) {
    case 0:
        v->target = v->turn + o->unk92;
        if (v->turn >= 0x5000 || v->turn < -0x4FFF) {
            o->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0x1C);
        } else {
            o->act[2] += 2;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0);
        }
        v->flags &= 0xFE;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            o->unk92 = o->unk92 - 0x8000;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(o, 0);
        }
        break;
    case 2:
        if (Thing_TurnBy(o, v->target - o->unk92, 0x800) != 0) {
            o->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0x15);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            v->flags |= 1;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(o, 0);
            o->unk92 = o->unk92 + 0x5000;
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(o);
        }
        break;
    }
}

/* Turns the actor around by the stored half-turn: plays motion 0x1C first when the turn is large (otherwise it skips the half-turn), turns in place, then plays motion 0x1F and, once it ends, switches to the response state. */
void tick_turn_around_response(DrawObjFull *o) {
    TurnStateView *v = (TurnStateView *)o;

    switch (o->act[2]) {
    case 0:
        v->target = v->turn + o->unk92;
        if (v->turn >= 0x5000 || v->turn < -0x4FFF) {
            o->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0x1C);
        } else {
            o->act[2] += 2;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0);
        }
        v->flags &= 0xFE;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            o->unk92 = o->unk92 - 0x8000;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(o, 0);
        }
        break;
    case 2:
        if (Thing_TurnBy(o, v->target - o->unk92, 0x800) != 0) {
            o->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0x1F);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            v->flags |= 1;
            save_actor_60f710_state_transition_and_select_event_code_candidate(o, 1, 2);
        }
        break;
    }
}

/* After a hit: plays motion 0xC (or 0xD when a direction flag was stored) and, once it ends, switches to the recovery state chosen by whether health is gone, the direction flag and the record's byte at 0x74. */
void tick_hit_recovery(DrawObjFull *o) {
    TurnStateView *v = (TurnStateView *)o;
    u8 direction;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        direction = v->hitDirection;
        v->target = direction;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, (s16)direction != 0 ? 0xDU : 0xCU);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (o->unk544 <= 0) {
                if (v->target != 0) {
                    if (D_0071A000[o->unkB98][0x74] == 1) {
                        save_actor_60f710_state_transition_and_select_event_code_candidate(o, 4, 4);
                    } else {
                        save_actor_60f710_state_transition_and_select_event_code_candidate(o, 4, 2);
                    }
                } else if (D_0071A000[o->unkB98][0x74] == 1) {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(o, 4, 4);
                } else {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(o, 4, 0);
                }
            } else if (v->target != 0) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(o, 4, 3);
            } else {
                save_actor_60f710_state_transition_and_select_event_code_candidate(o, 4, 1);
            }
        }
        break;
    }
}

/* Closes in on the target: turns towards it while it is near and, once it is within 200 units and almost behind the actor, makes a half-turn first; leaves for the next state when the target is lost or the approach timer runs out. */
void tick_close_approach(DrawObjFull *o) {
    ApproachView *v = (ApproachView *)o;
    s32 frames;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 0);
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 3);
        activate_actor_animation_track_banks(o);
        func_005E3A90(o);
        break;
    case 1:
        if (o->unkC != 0) {
            frames = o->unkC - 1;
            o->unkC = frames;
            if ((s16)frames <= 0) {
                o->unkC = 0;
            }
        } else if (func_005E43C0(o) != 0) {
            func_005E3A90(o);
            break;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
        turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(o, v->goal, 0x200);
        func_005E3AF0(o, 1);
        if (!(Thing_PickTarget(o, 0xFA) & 0xFF)) {
            save_actor_60f710_state_transition_and_select_event_code_candidate(o, 1, 0);
            break;
        }
        frames = o->unkE - 1;
        o->unkE = frames;
        if ((s16)frames <= 0) {
            save_actor_60f710_state_transition_and_select_event_code_candidate(o, 1, 3);
            break;
        }
        if (v->distance <= 200.0f && (v->bearing >= 0x6000 || v->bearing < -0x5FFF)) {
            o->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0x1C);
            func_005E3A90(o);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 1;
            o->unk92 = o->unk92 - 0x8000;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(o, 3);
            activate_actor_animation_track_banks(o);
            func_005E3A90(o);
        }
        break;
    }
}

/* Closes in on the target: picks the walking motion (1) or the close-range one (2) by distance and switches when the distance crosses 200 units; turns towards the target, and leaves for the next state when it is lost or the approach timer runs out. */
void tick_approach_by_distance(DrawObjFull *o) {
    ApproachView *v = (ApproachView *)o;
    s32 frames;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 0);
        v->timer = 30 / D_0023BF7C;
        if (v->distance <= 200.0f) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 2);
            v->closeMode = 1;
        } else {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 1);
            v->closeMode = 0;
        }
        activate_actor_animation_track_banks(o);
        func_005E3A90(o);
        break;
    case 1:
        if (o->unkC != 0) {
            frames = o->unkC - 1;
            o->unkC = frames;
            if ((s16)frames <= 0) {
                o->unkC = 0;
            }
        } else if (func_005E43C0(o) != 0) {
            func_005E3A90(o);
            break;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
        turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(o, v->goal, 0x200);
        func_005E3AF0(o, 1);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(o, v->effectCounter);
        if (v->timer == 0) {
            if (v->closeMode != 0) {
                if (!(v->distance <= 200.0f)) {
                    switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 1);
                    activate_actor_animation_track_banks(o);
                    v->closeMode = 0;
                }
            } else if (v->distance <= 200.0f) {
                switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 2);
                activate_actor_animation_track_banks(o);
                v->closeMode = 1;
            }
        } else {
            frames = v->timer - 1;
            v->timer = frames;
            if ((s16)frames <= 0) {
                v->timer = 0;
            }
        }
        if (!(Thing_PickTarget(o, 0xFA) & 0xFF)) {
            save_actor_60f710_state_transition_and_select_event_code_candidate(o, 1, 0);
            break;
        }
        frames = o->unkE - 1;
        o->unkE = frames;
        if ((s16)frames <= 0) {
            save_actor_60f710_state_transition_and_select_event_code_candidate(o, 1, 4);
        }
        break;
    }
}

/* Roams along the selected route: starts motion 1, walks until its timer ends (then picks idle or roam again), and once a target is in range waits out a reaction delay before reacting to it. */
void tick_roam_along_route(DrawObjFull *o) {
    RoamView *v = (RoamView *)o;
    s32 frames;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 1);
        activate_actor_animation_track_banks(o);
        refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(o, 0, v->routeGroup);
        break;
    case 1:
        frames = o->unkE - 1;
        o->unkE = frames;
        if ((s16)frames <= 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(o);
        } else {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(o, 1, v->routeGroup);
            turn_actor_toward_xyz_via_signed_heading_error_and_bounded_step_candidate(o, v->goal, v->turnStep);
            if (Thing_PickTarget(o, 0xFA) != 0) {
                o->act[2]++;
                o->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(v->timerRow);
            }
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[v->speedRow].speed);
        break;
    case 2:
        frames = o->unkC - 1;
        o->unkC = frames;
        if ((s16)frames <= 0) {
            if (Thing_PickTarget(o, 0xFA) != 0) {
                set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(o);
            } else {
                o->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[v->speedRow].speed);
        break;
    }
}

/* Fades the actor out and hides it, then (once the room's record is free) moves it to the scene's relocation point and brings it back in the given state. */
void tick_fade_out_and_relocate(DrawObjFull *o) {
    FadeView *v = (FadeView *)o;
    RelocRecord *record;
    u8 level;
    s32 frames;

    o->unk54A = 4;
    v->flags |= 0x209;
    v->unk32 = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkE = 0x14;
        func_006050D0(o);
        if (v->unkBA3 == 1) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0xE);
        } else {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0xF);
        }
        break;
    case 1:
        frames = o->unkE - 1;
        o->unkE = frames;
        if ((s16)frames <= 0) {
            o->act[2]++;
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 2:
        if (v->color[0] < 8) {
            v->color[0] = 0;
            o->act[2]++;
            o->visible = 0;
            v->color[0] = 0xFF;
        } else {
            v->color[0] -= 8;
        }
        level = v->color[0];
        v->color[3] = v->color[1] = v->color[2] = level;
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 3:
        o->unk54A |= 1;
        o->visible = 0;
        if (D_00386310[o->unkB98] == 0xFF) {
            record = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(o->unk1E2, D_0048AEB0[o->unk1E2], v->slot);
            if (record != NULL) {
                D_0071A000[o->unkB98][0x75] = 0;
                D_0071A000[o->unkB98][0x73] = record->unk1;
                o->unk38[0] = record->pos[0];
                o->unk38[1] = record->pos[1];
                o->unk38[2] = record->pos[2];
                o->unk92 = record->yaw;
                o->unk544 = o->unk546;
                v->unkBA5 = 1;
                save_actor_60f710_state_transition_and_select_event_code_candidate(o, 0xA, record->unk0);
            }
        }
        break;
    }
}

/* Keeps the actor hidden and fully faded, restores its health, and once its record is free moves it to the scene's relocation point (or 400 units above its floor when the scene has none). */
void tick_hidden_relocate(DrawObjFull *o) {
    HiddenView *v = (HiddenView *)o;
    RelocRecord *record;
    s8 step;

    o->unk54A |= 5;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        v->color[3] = v->color[0] = v->color[1] = v->color[2] = 0xFF;
        o->unk544 = o->unk546;
        v->unkC2E = 0;
        D_0071A000[o->unkB98][0x75] = 0;
        refresh_actor_control_and_snapshot_current_substate_candidate(o);
        break;
    case 1:
        if (D_00386310[o->unkB98] == 0xFF) {
            record = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(o->unk1E2, v->variant, v->slot);
            if (record != NULL) {
                o->unk38[0] = record->pos[0];
                o->unk38[1] = record->pos[1];
                o->unk38[2] = record->pos[2];
                o->unk92 = record->yaw;
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 5, 3);
            } else {
                o->unk38[1] = 400.0f + v->unkD2C;
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 5, 2);
            }
            step = o->act[1] + 1;
            v->unkC2B = step;
            D_0071A000[o->unkB98][0x5A] = step;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        }
        break;
    }
}

/* Keeps the actor hidden and fully faded, restores its health, and once its record is free moves it to the scene's relocation point (or leaves it where it is when the scene has none) and re-enters the action it had. */
void tick_hidden_restore_spawn(DrawObjFull *o) {
    HiddenView *v = (HiddenView *)o;
    RelocRecord *record;
    s8 step;

    o->unk54A |= 5;
    v->unkBA5 = 1;
    v->unkC82 = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        v->color[3] = v->color[0] = v->color[1] = v->color[2] = 0xFF;
        o->unk544 = o->unk546;
        v->unkC2E = 0;
        D_0071A000[o->unkB98][0x75] = 0;
        refresh_actor_control_and_snapshot_current_substate_candidate(o);
        break;
    case 1:
        if (D_00386310[o->unkB98] == 0xFF) {
            record = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(o->unk1E2, v->variant, v->slot);
            if (record != NULL) {
                o->unk38[0] = record->pos[0];
                o->unk38[1] = record->pos[1];
                o->unk38[2] = record->pos[2];
                o->unk92 = record->yaw;
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(o, 5, 3);
            } else {
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(o, 1, 0);
            }
            if (o->act[0] == 5) {
                step = o->act[1] + 1;
                v->unkC2B = step;
                D_0071A000[o->unkB98][0x5A] = step;
            } else {
                v->unkC2B = 0;
                D_0071A000[o->unkB98][0x5A] = 0;
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        }
        break;
    }
}

/* Walks along the cached route in motion 6: steers clear of surface edges, turns towards the route goal, and reacts when a target comes into range or the walk timer ends. */
void tick_cached_path_walk(DrawObjFull *o) {
    WalkView *v = (WalkView *)o;
    s32 frames;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 6, 0.0f);
        activate_actor_animation_track_banks(o);
        if (v->savedAct0 != 1 || v->savedAct1 != 1) {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(o, 0, v->routeGroup);
        } else {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(o, 1, v->routeGroup);
        }
        break;
    case 1:
        frames = o->unkE - 1;
        o->unkE = frames;
        if ((s16)frames < 0) {
            select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(o);
        } else {
            if (Thing_PickTarget(o, 0xFA) != 0) {
                select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(o);
            }
            if (steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(o) == 0) {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(o, 1, v->routeGroup);
                o->unk92 += S16_ClampAbs(func_346C50(o->unk38, v->goal) - o->unk92, v->turnStep);
            }
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[v->speedRow].speed);
        break;
    case 10:
    case 11:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(o);
        break;
    }
}

/* Recoils off a ledge: turns to face the drop and plays motion 0x24 when the target lies over a drop, falls to the floor, then plays motion 0x25 once on firm ground and finishes. */
void tick_ledge_recoil(DrawObjFull *o) {
    RecoilView *v = (RecoilView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (test_floor_drops_toward_target(o) == 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(o);
            break;
        }
        if (o->unk520 == 0x23) {
            o->unk92 += 0x4000;
        }
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 0x24, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        v->unkBA5 = 1;
        Char_FindFloor(o, o->unk38, 0xFF);
        o->unk38[1] = o->unk170;
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1 && (classify_floor_ahead(o) == 0 || test_filtered_segment_along_selected_actor_displacement_length_candidate(o, 60.0f) != 0)) {
            o->act[2]++;
            v->unkC82 = 1;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 0x25, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(o);
        }
        break;
    }
}

/* Glides the actor to its stored target position and yaw over 20 frames in motion 5, then restores the saved action state. */
void tick_glide_to_target(DrawObjFull *o) {
    GlideView *v = (GlideView *)o;
    s32 frames;

    o->unk54A = 5;
    v->unkC82 = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        v->frames = 0x14;
        v->step[0] = v->step[0] / (f32)v->frames;
        v->step[1] = v->step[1] / (f32)v->frames;
        v->step[2] = v->step[2] / (f32)v->frames;
        /* match: the frame count is read through an identity inline so it is loaded before the yaw step. */
        v->yawStep = v->yawStep / IdS32(v->frames);
        request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 5);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_3404F0(o->unk38, v->step, o->unk38);
        o->unk92 += v->yawStep;
        frames = v->frames - 1;
        v->frames = frames;
        if ((s16)frames <= 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)v->target;
            o->unk92 = v->targetYaw;
            o->act[0] = v->savedAct[0];
            o->act[1] = v->savedAct[1];
            o->act[2] = v->savedAct[2];
            o->act[3] = v->savedAct[3];
            o->unkC = v->savedTimerC;
            o->unkE = v->savedTimerE;
        }
        break;
    }
}

/* Approaches the target in motion 6: turns towards it, and picks the next action when the timer runs out, the target is hidden or close and ahead, or it is more than 800 units away. */
void tick_approach_target(DrawObjFull *o) {
    ApproachState *v = (ApproachState *)o;
    DrawObjFull *target = (DrawObjFull *)o->unk24;
    s32 frames;

    if (target != NULL) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 6, 0.0f);
            activate_actor_animation_track_banks(o);
            break;
        case 1:
            frames = o->unkE - 1;
            o->unkE = frames;
            if ((s16)frames < 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(o);
            } else if (!(Thing_IsPlayerHidden(o, target->kind) & 0xFF) && v->bearing < 0x2000 && v->bearing > -0x2000 && v->distance < 300.0f) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(o);
            } else if (!(v->distance <= 800.0f)) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(o);
            } else {
                o->unk92 += S16_ClampAbs(v->bearing, 0x5B);
            }
            tick_actor_animation_tracks_candidate(o, D_006F4DC0[v->speedRow].speed);
            break;
        }
        select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(o, 1);
    }
}

/* Plays motion 0x14 and 0x15 alternately with random repeat counts, waiting for each to finish; when the local machine owns the room and the record is active it plays motion 0x12 and leaves the action. */
void tick_alternating_motion(DrawObjFull *o) {
    AltView *v = (AltView *)o;
    f32 blend;
    s32 frames;

    o->unk54A |= 5;
    v->unkBA5 = 1;
    v->unkC82 = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2] = 2;
        o->visible = 1;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 0x14, 0.0f);
        activate_actor_animation_track_banks(o);
        v->repeats = func_001ADEF0(1) & 3;
        o->act[3] = 0;
        break;
    case 1:
        o->act[2]++;
        o->act[3] ^= 1;
        if (o->act[3] != 0) {
            blend = 0.0f;
            o->unkE = 1;
        } else {
            blend = 30.0f;
            o->unkE = func_001ADEF0(1) & 3;
        }
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, o->act[3] + 0x14, blend);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            frames = o->unkE - 1;
            o->unkE = frames;
            if ((s16)frames <= 0) {
                o->act[2]--;
            }
        }
        if (D_0048BF7D[0] == get_first_room_owner(o->unk1E2) && o->act[3] == 0 && D_0071A000[o->unkB98][0x5E] != 0) {
            o->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 0x12, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            v->unkC2B = 0;
            D_0071A000[o->unkB98][0x5A] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(o, 1, 0);
        }
        break;
    }
}

/* Fades the actor in and out through its alpha: waits for its record, holds for a timer, ramps the alpha up (3 per frame) and down (0x3C per frame) with motions 0x19 and 0x18, restores the collision mask, then picks idle or roam. */
void tick_alpha_activation(DrawObjFull *o) {
    AlphaView *v = (AlphaView *)o;
    s32 frames;

    v->unk32 = 0xFF;
    v->flags |= 0x209;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 1;
        v->unkBA3 = 0;
        v->collisionMask = 0x64;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (D_0071A000[o->unkB98][0x5E] != 0) {
            o->act[2]++;
            o->unkE = (s16)D_0071A000[o->unkB98][0x71] * 60 / D_0023BF7C;
            v->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 0.0f);
        frames = o->unkE - 1;
        o->unkE = frames;
        if ((s16)frames <= 0) {
            o->act[2]++;
            o->unkE = 0x1E;
            v->alphaStep = 1;
            v->alpha = 0xFF;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0x19);
            func_005AF150(o);
        }
        break;
    case 3:
        if (v->alpha >= 3) {
            v->alpha -= 3;
        } else {
            v->alpha = 0;
        }
        frames = o->unkE - 1;
        o->unkE = frames;
        if ((s16)frames <= 0) {
            o->act[2]++;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 5;
            v->unkF5 = 0;
            v->alphaStep = -1;
            v->alpha = 0xFF;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0x18);
        }
        break;
    case 4:
        if (v->alpha >= 0x3C) {
            v->alpha -= 0x3C;
        } else {
            v->alpha = 0;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            v->unkF5 = 0;
            v->alphaStep = -1;
            v->alpha = 0xFF;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0x18);
            v->collisionMask = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(o);
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(o);
        }
        break;
    }
}

s8 classify_actor_room_grid_object_direction_interaction_candidate(u8 id, DrawObjFull *o);

/* Starts action 1 with the given step. */
static inline void StartObjectAction(DrawObjFull *o, u8 step) {
    o->act[0] = 1;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* Settles who owns a room object several players push: an actor without an object restarts action 1 in motion 0x2050; one next to another pusher of the same object follows that actor's step, or (at step 3) takes the object itself. Returns 1 when it started an action. */
s32 route_shared_room_object_flag_owner_and_phase3_direction_candidate(DrawObjFull *o);
#ifdef NON_MATCHING   /* 4 words: the switch on the classify result tests the cases in another order (0 before 3, original goes 4,3,2,1,0 and has an extra jump after the 0 test) */
s32 route_shared_room_object_flag_owner_and_phase3_direction_candidate(DrawObjFull *o) {
    u8 i;
    u8 id =((ObjectView *)o)->unkCB0;

    if (id == 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return 1;
    }
    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind != i) {
            if ((D_00476DD0[i].unkBA0 & 0x04000000) && id == ((ObjectView *)&D_00476DD0[i])->unkCB0) {
                switch (classify_actor_room_grid_object_direction_interaction_candidate(id, o)) {
                case 1:
                    StartObjectAction(o, 0xB1);
                    return 1;
                case 2:
                    StartObjectAction(o, 0xB1);
                    return 1;
                case 3:
                    StartObjectAction(o, 0xB1);
                    return 1;
                case 0:
                case 4:
                default:
                    if (D_00476DD0[i].act[1] == 0xB2) {
                        StartObjectAction(o, D_00476DD0[i].act[1]);
                        return 1;
                    }
                    if (D_00476DD0[i].unk54F != 8) {
                        StartObjectAction(o, 0xB1);
                        return 1;
                    }
                    return 0;
                }
            }
        }
    }
    if (o->act[2] == 3) {
        switch (classify_actor_room_grid_object_direction_interaction_candidate(id, o)) {
        case 0:
            o->unkBA0 |= 0x04000000;
            StartObjectAction(o, 0xB2);
            return 1;
        case 1:
            StartObjectAction(o, 0xB0);
            return 1;
        case 2:
            StartObjectAction(o, 0xB1);
            return 1;
        case 3:
            StartObjectAction(o, 0xB1);
            return 1;
        case 4:
            StartObjectAction(o, 0xB1);
            return 1;
        default:
            return 0;
        }
    }
    return 0;
}
#endif

/* Gives up a shared room object when another player holding the same one has a lower player number: an actor without an object restarts action 1 in motion 0x2050; one that lost the arbitration ends step 3 by starting action 1/0xB4. Returns 1 when it started an action. */
s32 arbitrate_shared_object(DrawObjFull *o) {
    u8 i;
    DrawObjFull *other;
    ObjectView *v = (ObjectView *)o;

    if (v->unkCB0 == 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return 1;
    }
    if (o->unkBA0 & 0x04000000) {
        for (i = 0; i < D_0023BE14; i++) {
            if (o->kind != i) {
                other = &D_00476DD0[i];
                if ((other->unkBA0 & 0x04000000) && v->unkCB0 == ((ObjectView *)other)->unkCB0 && other->kind < o->kind) {
                    o->unkBA0 &= ~0x04000000;
                }
            }
        }
    }
    if (o->act[2] == 3) {
        o->act[0] = 1;
        o->act[1] = 0xB4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}
