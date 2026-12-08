/* GAME.BIN, File 2: actor state handlers that start a motion and wait on a timer or an animation, between 0x5C0000 and
   0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"

/* Two step ids picked at random. */
typedef struct Bytes2 {
    u8 v[2];
} Bytes2;

extern u8 D_24B1D0;
extern s32 D_24B128;
extern Bytes2 D_249ADC;
extern u8 D_0071A05A[];
extern u8 D_0071C4A0[];
extern f32 D_006F4DC0[][3];

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void activate_actor_animation_track_banks(ActorD *a);
void func_005D9DB0(ActorD *a, s32 motion, f32 start);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(ActorD *a, s32 mode);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorD *a, f32 *pos, s16 step);
void func_005E9C10(ActorD *a);
void func_005E90D0(ActorD *a, s32 act, s32 step);
s32 try_probe_turn_to_target(ActorD *a);
void func_005E8D90(ActorD *a);
s32 Thing_PickTarget(ActorD *a, s32 range);
void func_005D8C20(ActorD *a);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(ActorD *a, s32 mode, s8 slot);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_006290E0(ActorD *a, s32 act, s32 step);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(ActorD *a, s32 motion);
void reroll_actor_step(ActorD *a);
s32 func_00630940(ActorD *a);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(ActorD *a);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(ActorD *a);
void func_005D9860(ActorD *a, s32 act, s32 step);
u16 func_001ADEF0(s32 n);
void func_005D8CF0(ActorD *a);
void or_primary_animation_track_flags_82(ActorD *a);
s16 func_00346C50(const f32 *from, const f32 *to);
s16 S16_ClampAbs(s16 v, s16 limit);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(ActorD *a, s32 act, s32 step);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 x, s32 slot, s32 y);
void func_005E94F0(ActorD *a, s32 x, s32 y);
void aim_actor_turn_at_target(ActorD *a, s32 x);
s32 func_005E9800(ActorD *a);
void func_005E8EF0(ActorD *a);
void func_005E3AF0(ActorD *a, s32 x);
s32 func_005F1230(ActorD *a);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(ActorD *a, s32 motion);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(ActorD *a);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(ActorD *a, s32 motion, f32 start);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(ActorD *a);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(ActorD *a);

/* The fields of an actor that a hold-and-restore handler keeps from 0xCBC: the pose to put back, the per-frame step
   toward it and the state to resume. */
typedef struct SavedPose {
    u8 padBase[0xCBC];
    f32 pos[3]; /* 0xCBC */
    f32 step[3]; /* 0xCC8 */
    s16 timer; /* 0xCD4 */
    s16 yaw; /* 0xCD6 */
    s16 yawStep; /* 0xCD8 */
    u8 act[4]; /* 0xCDA */
    s16 unkC; /* 0xCDE */
    s16 unkE; /* 0xCE0 */
} SavedPose;

/* Step handler: step 0 picks the turn rate and motion 7 or 8 by the sign of the offset at 0xBF4 and turns the actor by
   it every step; step 1 hands over to func_005D8CF0 when the animation ends or the offset is small. */
void func_005D5770(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkBF4 > 0) {
            a->unk9A = (D_24B1D0 << 14) / 154;
            func_005D9DB0(a, 8, 0.0f);
        } else {
            a->unk9A = -(D_24B1D0 << 14) / 154;
            func_005D9DB0(a, 7, 0.0f);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        a->rot[1] += a->unk9A;
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0 || (a->unkBF4 < 0x800 && a->unkBF4 > -0x800)) {
            func_005D8CF0(a);
        }
        break;
    }
}

/* Step handler: step 0 sets track flags and starts motion 0xC, step 1 starts motion 4 when it ends, step 2 turns the
   actor toward the fixed point at D_0071C4A0 until the motion ends, then hands over to action 2, step 4. */
void func_005D6320(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        func_005D9DB0(a, 0xC, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_005D9DB0(a, 4, 0.0f);
            activate_actor_animation_track_banks(a);
            a->unk9A = 0x24;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_005D9860(a, 2, 4);
            break;
        }
        a->rot[1] += S16_ClampAbs(func_00346C50(a->pos, (f32 *)D_0071C4A0) - a->rot[1], a->unkBF6);
        break;
    }
}

/* Fade-out step handler: step 0 sets the timers to 60 frames (scaled by D_24B1D0); step 1 fades the colour bytes at
   0xCE4 to 0 as the timer runs down and hands over to action 5, step 4 at the end. */
void func_005DD6A0(ActorD *a) {
    s16 left;
    s32 q;
    s32 slot;

    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk540 = 0;
        q = 0x3C / D_24B1D0;
        a->unkC = q;
        a->unkE = q;
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(a, 5, 4);
            a->unkC48 = 5;
            slot = a->unkBB0;
            D_0071A05A[slot * 0x60] = 5;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 5);
        } else {
            q = (a->unkE * 0xFF) / a->unkC;
            a->unkCE6 = q;
            a->unkCE5 = q;
            a->unkCE4 = q;
            a->unkCE7 = q;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(a, 0.0f);
}

/* Idle step handler: step 0 starts the idle motion, step 1 waits out a 30 frame delay (unless func_005E9800 asks to
   restart it), advances the animation and runs func_005E8EF0 when the timer at 0xE runs out. */
void func_005E5380(ActorD *a) {
    s16 left;
    s16 wait;

    a->visible = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkC = 0x1E;
        func_005E94F0(a, 0, 0);
        activate_actor_animation_track_banks(a);
        aim_actor_turn_at_target(a, 0);
        break;
    case 1:
        if (a->unkC != 0) {
            wait = a->unkC - 1;
            a->unkC = wait;
            if (wait <= 0) {
                a->unkC = 0;
            }
        } else if (func_005E9800(a) != 0) {
            aim_actor_turn_at_target(a, 0);
            return;
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        aim_actor_turn_at_target(a, 1);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            func_005E8EF0(a);
        }
        break;
    }
}

/* The same idle step handler for the other actor kind, choosing its next action when the timer runs out. */
void func_005EA9D0(ActorD *a) {
    s16 left;
    s16 wait;

    a->unkBBC.byte[1] = 0;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0);
        activate_actor_animation_track_banks(a);
        func_005E3AF0(a, 0);
        break;
    case 1:
        if (a->unkC != 0) {
            wait = a->unkC - 1;
            a->unkC = wait;
            if (wait <= 0) {
                a->unkC = 0;
            }
        } else if (func_005F1230(a) != 0) {
            func_005E3AF0(a, 0);
            return;
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_005E3AF0(a, 1);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(a);
        }
        break;
    }
}

/* Starts motion 0xA or 0xB, turns toward the target at the speed its row gives and hands over to the intermediate
   phases. */
void func_005F93E0(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0xA, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0xB, 0.0f);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(a);
        } else {
            a->rot[1] += S16_ClampAbs(a->unkBF4, a->unkBF6);
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[a->unkBB8.byte[1]][0]);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(a);
        break;
    }
}

/* A second copy of the same step handler, for the other actor kind. */
void func_005F9600(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0xA, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0xB, 0.0f);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(a);
        } else {
            a->rot[1] += S16_ClampAbs(a->unkBF4, a->unkBF6);
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[a->unkBB8.byte[1]][0]);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(a);
        break;
    }
}

/* Idle step handler: step 0 starts motion 0 and arms a wait from D_24B1D0, step 1 counts the timer at 0xE down while
   the animation reports 2 and then hands over to func_005D8C20, otherwise waits out the timer at 0xC and then for a
   target (func_005D8CF0); step 2 ends the motion and goes to action 2, step 4. */
void func_005D4F40(ActorD *a) {
    s16 left;
    s16 wait;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_005D9DB0(a, 0, 0.0f);
        activate_actor_animation_track_banks(a);
        if (a->unk4 == 4) {
            a->act[2] = 2;
        }
        if (a->unkBFC == 0) {
            a->unkC = 0x3C / D_24B1D0;
        } else {
            a->unkC = 0;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
            left = a->unkE - 1;
            a->unkE = left;
            if (left <= 0) {
                func_005D8C20(a);
            }
        } else {
            wait = a->unkC;
            if (wait > 0) {
                a->unkC = wait - 1;
            } else if (Thing_PickTarget(a, 0xFA) != 0) {
                func_005D8CF0(a);
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_005D9860(a, 2, 4);
        }
        break;
    }
}

/* Step handler: step 0 divides the step values at 0xCC8 and the yaw step by 20 frames and starts motion 3; step 1
   moves the actor by them each frame and, after 20 frames, puts back the saved position, heading, state and timers
   kept from 0xCBC. */
void func_005D6BB0(ActorD *a) {
    SavedPose *s = (SavedPose *)a;
    s16 left;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        s->timer = 0x14;
        s->step[0] = s->step[0] / (f32)s->timer;
        s->step[1] = s->step[1] / (f32)s->timer;
        s->step[2] = s->step[2] / (f32)s->timer;
        s->yawStep /= s->timer;
        func_005D9DB0(a, 3, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, s->step, a->pos);
        a->rot[1] += s->yawStep;
        left = s->timer - 1;
        s->timer = left;
        if (left <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)s->pos;
            a->rot[1] = s->yaw;
            a->act[0] = s->act[0];
            a->act[1] = s->act[1];
            a->act[2] = s->act[2];
            a->act[3] = s->act[3];
            a->unkC = s->unkC;
            a->unkE = s->unkE;
        }
        break;
    }
}

/* Fade-out step handler: step 0 sets the timers to 60 frames (scaled by D_24B1D0); step 1 fades the colour bytes at
   0xCE4 as the timer runs down and then hands over to action 5, step 0. */
void func_0062D410(ActorD *a) {
    s16 left;
    s32 q;
    s32 slot;

    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        q = 0x3C / D_24B1D0;
        a->unkC = q;
        a->unkE = q;
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            func_006290E0(a, 5, 0);
            a->unkC48 = 1;
            slot = a->unkBB0;
            D_0071A05A[slot * 0x60] = 1;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 1);
        } else {
            q = (a->unkE * 0xFF) / a->unkC;
            a->unkCE6 = q;
            a->unkCE5 = q;
            a->unkCE4 = q;
            a->unkCE7 = q;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(a, 0.0f);
}

/* Step handler: step 0 picks a turn rate by the actor's byte 0xB (motion 0x10 or 0x11) and activates the track banks;
   step 1 turns the actor and counts the timer at 0xE down, then selects a response or the next state and advances the
   tracks; steps 10 and 11 run run_phase_a_motion6_then_clear_phase_after_positive_completion. */
void func_0062A6D0(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->act[3] != 0) {
            a->unk9A = D_24B1D0 * 0xB6;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x11);
        } else {
            a->unk9A = D_24B1D0 * -0xB6;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x10);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        a->rot[1] += a->unk9A;
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            reroll_actor_step(a);
        } else if (func_00630940(a) != 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(a);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(a);
        break;
    }
}

/* Chase step handler: step 0 sets two timers and starts the walk motion; step 1 keeps the chase goal up to date, turns
   toward the world position at 0xC60, advances the tracks and, when no target is picked, falls back to func_005E8D90,
   otherwise runs func_005E8EF0 when the timer at 0xE runs out. */
void f2_func_005E5BC0(ActorD *a) {
    s16 left;
    s16 wait;

    a->visible = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkC = 0x1E;
        a->unkE = 0x3C;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 0);
        func_005E94F0(a, 1, 0);
        activate_actor_animation_track_banks(a);
        func_005E9C10(a);
        break;
    case 1:
        if (a->unkC > 0) {
            wait = a->unkC - 1;
            a->unkC = wait;
            if (wait <= 0) {
                a->unkC = 0;
            }
        } else if (func_005E9800(a) != 0) {
            func_005E9C10(a);
            return;
        }
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF8);
        tick_actor_animation_tracks_candidate(a, 1.0f);
        aim_actor_turn_at_target(a, 1);
        if (!(Thing_PickTarget(a, 0xFA) & 0xFF)) {
            func_005E8D90(a);
            return;
        }
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            func_005E8EF0(a);
        }
        break;
    }
}

/* Picks the actor's next step: step 7 when the offset at 0xBF4 is beyond 0x2000 either way, a random one of two steps
   from a table when the value at 0xBEC is under 600, otherwise step 4 (all in action 1). */
void func_005D97B0(ActorD *a) {
    Bytes2 steps;

    if (a->unkBF4 < -0x2000 || a->unkBF4 > 0x2000) {
        func_005D9860(a, 1, 7);
        return;
    }
    if (a->unkBEC < 600.0f) {
        steps = D_249ADC;
        func_005D9860(a, 1, steps.v[func_001ADEF0(1) & 1]);
    } else {
        func_005D9860(a, 1, 4);
    }
}

/* Arms the actor's timers for its next idle step: clears 0xC and 0xE, then in action 1 sets 0xE to a random wait (180
   to 299 frames for steps 1 and 0x11, 60 to 119 for step 3, 120 to 239 for step 4) divided by D_24B1D0. */
void func_005D98B0(ActorD *a) {
    a->unkE = 0;
    a->unkC = 0;
    if (a->act[0] == 1) {
        switch (a->act[1]) {
        case 0:
            a->unkE = 0;
            break;
        case 1:
        case 0x11:
            a->unkE = (func_001ADEF0(1) % 120 + 0xB4) / D_24B1D0;
            break;
        case 3:
            a->unkE = (func_001ADEF0(1) % 60 + 0x3C) / D_24B1D0;
            break;
        case 4:
            a->unkE = (func_001ADEF0(1) % 120 + 0x78) / D_24B1D0;
            break;
        }
    }
}

/* Arms the actor's timers for its next step: clears 0xC and 0xE, then in action 1 sets 0xE to a random wait (60, 90,
   120 or 150 frames for step 1, 30 or 60 for step 2), and for step 6 copies the value at 0x9A to 0xC; in action 2,
   step 0 it sets 0xC to 0 or 1 at random. */
void func_005E9140(ActorD *a) {
    a->unkE = 0;
    a->unkC = 0;
    switch (a->act[0]) {
    case 1:
        switch (a->act[1]) {
        case 1:
            a->unkE = (func_001ADEF0(1) & 3) * 0x1E + 0x3C;
            break;
        case 2:
            a->unkE = (func_001ADEF0(1) & 1) * 0x1E + 0x1E;
            break;
        case 6:
            a->unkC = a->unk9A;
            break;
        }
        break;
    case 2:
        switch (a->act[1]) {
        case 0:
            a->unkC = func_001ADEF0(1) & 1;
            break;
        }
        break;
    case 3:
    case 4:
    case 5:
        break;
    }
}

/* Chase step handler: step 0 starts motion 3 and, when D_24B128 is above 0, refreshes the heading goal (mode 1 when
   the previous action and step were both 1, otherwise 0); step 1 counts the timer at 0xE down and then hands over to
   func_005D8C20, or to func_005D8CF0 once a target is picked, otherwise keeps refreshing the goal and turns toward the
   point at 0xC60, advancing the tracks at the speed in the row for byte 0xBB9. */
void func_005D50A0(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_005D9DB0(a, 3, 0.0f);
        activate_actor_animation_track_banks(a);
        if (D_24B128 > 0) {
            if (a->unkBFC != 1 || a->unkBFD != 1) {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 0, a->unkBB5);
            } else {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
            }
        }
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            func_005D8C20(a);
        } else if (Thing_PickTarget(a, 0xFA) != 0) {
            func_005D8CF0(a);
        } else if (D_24B128 > 0) {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
            a->rot[1] += S16_ClampAbs(func_00346C50(a->pos, a->unkC60) - a->rot[1], a->unkBF6);
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[a->unkBB8.byte[1]][0]);
        break;
    }
}

/* Chase step handler: like f2_func_005E5BC0 but it also counts a second timer at 0xE down, and at the end hands over
   to action 1, step 3 once try_probe_turn_to_target is false and the value at 0xBEC is 100 or less. */
void func_005E5620(ActorD *a) {
    s16 wait;
    s16 left;

    a->visible = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkC = 0x1E;
        a->unkE = 0x3C;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 0);
        func_005E94F0(a, 2, 0);
        activate_actor_animation_track_banks(a);
        func_005E9C10(a);
        break;
    case 1:
        left = a->unkE;
        if (left > 0) {
            a->unkE = left - 1;
        }
        wait = a->unkC;
        if (wait != 0) {
            wait = wait - 1;
            a->unkC = wait;
            if (wait <= 0) {
                a->unkC = 0;
            }
        } else if (func_005E9800(a) != 0) {
            func_005E9C10(a);
            return;
        }
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF8);
        tick_actor_animation_tracks_candidate(a, 1.0f);
        aim_actor_turn_at_target(a, 1);
        if (!(Thing_PickTarget(a, 0xFA) & 0xFF)) {
            func_005E8D90(a);
            return;
        }
        if (try_probe_turn_to_target(a) == 0 && a->unkBEC <= 100.0f) {
            func_005E90D0(a, 1, 3);
        }
        break;
    }
}
