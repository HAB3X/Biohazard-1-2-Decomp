/* GAME.BIN, File 2: step handlers of the 60f710 actor kind that turn toward a target, between 0x5C0000 and 0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"

extern u8 D_0071A054[];
extern u8 D_00386310[];
extern u8 D_0071A074[];
extern f32 D_006F4DC0[][3];

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void activate_actor_animation_track_banks(ActorD *a);
s16 func_005EB980(ActorD *a, void *target);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(ActorD *a, s16 err, s32 step);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(ActorD *a, s32 motion);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(ActorD *a, s32 motion);
void save_actor_60f710_state_transition_and_select_event_code_candidate(ActorD *a, s32 act, s32 step);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(ActorD *a);
void func_005F1D50(ActorD *a);
void func_005F1A50(ActorD *a, s32 x, s32 y);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(ActorD *a, s32 mode, s8 slot);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorD *a, f32 *pos, s16 step);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(ActorD *a);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(ActorD *a);
void func_005E94F0(ActorD *a, s32 x, s32 y);
s32 Thing_PickTarget(ActorD *a, s32 range);
s16 func_00603480(void);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void func_005E8E70(ActorD *a);
void func_005E8D90(ActorD *a);
void func_005E90D0(ActorD *a, s32 act, s32 step);
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 x, ActorD *a);

/* Step handler that turns toward the target and plays motion 0x13: step 0 picks the heading (toward the target when
   byte 0xC42 is 2) and starts the motion, step 1 turns the actor once the animation reaches the 8 to 22 window, and
   step 2 hands over to the next state when the animation ends. */
void func_005EBB50(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s32 diff = func_005EB980(a, a->target);

            a->unk10 = diff + a->rot[1];
        } else {
            a->unk10 = a->unkBF4 + a->rot[1];
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x13);
        a->unk115 &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 8.0f)) {
            if (dist <= 22.0f &&
                turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xC00) != 0) {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 1, 2);
        }
        return;
    }
}

/* The same turning handler with motion 0x14 and the 154 to 172 window. */
void func_005EBCA0(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s32 diff = func_005EB980(a, a->target);

            a->unk10 = diff + a->rot[1];
        } else {
            a->unk10 = a->unkBF4 + a->rot[1];
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x14);
        a->unk115 &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 154.0f)) {
            if (dist <= 172.0f &&
                turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xC00) != 0) {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 1, 2);
        }
        return;
    }
}

/* The same turning handler with motion 0x1F and the 20 to 36 window. */
void func_005EC2E0(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s32 diff = func_005EB980(a, a->target);

            a->unk10 = diff + a->rot[1];
        } else {
            a->unk10 = a->unkBF4 + a->rot[1];
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x1F);
        a->unk115 &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 20.0f)) {
            if (dist <= 36.0f &&
                turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xC00) != 0) {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 1, 2);
        }
        return;
    }
}

/* The same turning handler with motion 0x15 and the 28 to 68 window; at the end it turns the actor half way round
   and picks its next action. */
void func_005EBDF0(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s32 diff = func_005EB980(a, a->target);

            a->unk10 = diff + a->rot[1];
        } else {
            a->unk10 = a->unkBF4 + a->rot[1];
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x15);
        a->unk115 &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 28.0f)) {
            if (dist <= 68.0f &&
                turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xC00) != 0) {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(a, 0);
            a->rot[1] += 0x5000;
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(a);
        }
        return;
    }
}

/* Step handler: step 0 marks the actor (byte 0xBBB = 2), clears its slot's byte and starts motions 0xF and 0x10; step 1
   returns to action 1 when the animation ends, and runs func_005F1D50 past 56 on the distance value while byte 0x174
   is 1. */
void func_005ED810(ActorD *a) {
    a->unkCB0 |= 1;
    a->unk546 = 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 2;
        D_00386310[a->unkBB0] = 0xFF;
        a->unkC4C = 0;
        if (a->unkC == 0) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0xF);
        } else {
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(a, 0xF);
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x10);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkBB8.byte[3] = 0;
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 1, 0);
            break;
        }
        if (a->unk174 == 1 && !(a->unk1E4 <= 56.0f)) {
            func_005F1D50(a);
        }
        break;
    }
}

/* The same step handler with byte 0xBBB = 1 and motions 0xE and 0x11. */
void func_005EDAD0(ActorD *a) {
    a->unkCB0 |= 1;
    a->unk546 = 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 1;
        D_00386310[a->unkBB0] = 0xFF;
        a->unkC4C = 0;
        if (a->unkC == 0) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0xE);
        } else {
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(a, 0xE);
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x11);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkBB8.byte[3] = 0;
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 1, 0);
            break;
        }
        if (a->unk174 == 1 && !(a->unk1E4 <= 56.0f)) {
            func_005F1D50(a);
        }
        break;
    }
}

/* Step handler: step 0 copies the actor's heading and position from the fields at 0xAC8 and 0xABC, starts a motion and
   waits 40 frames; step 1 counts down and then hands over to action 1, step 0. */
void func_005E8990(ActorD *a) {
    s16 left;

    a->unk546 = 0xF;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x200;
    a->unkBBC.byte[1] = 0;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(
            2, (D_0071A054[a->unkBB0 * 0x60] - 0x10) & 0xFF, a);
        a->rot[1] = a->unkAC8;
        *(Vec3 *)a->pos = *(Vec3 *)a->unkABC;
        a->unkE = 0x28;
        func_005E94F0(a, 1, 0);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            func_005E90D0(a, 1, 0);
        }
        break;
    }
}


/* Wandering step handler: step 0 starts the idle motion with a random timer; step 1 counts that timer down while the
   animation reports 2 and then runs func_005E8D90, otherwise it waits for a target (Thing_PickTarget) and sets a
   second timer; step 2 counts that down, then either follows a target (func_005E8E70) or goes back to step 1. */
void func_005E5080(ActorD *a) {
    s16 left;

    a->visible = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkE = func_00603480();
        func_005E94F0(a, 0, 0);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
            left = a->unkE - 1;
            a->unkE = left;
            if (left <= 0) {
                func_005E8D90(a);
            }
        } else if (Thing_PickTarget(a, 0xFA) != 0) {
            a->act[2]++;
            a->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(a->unkCA2);
        }
        break;
    case 2:
        left = a->unkC - 1;
        a->unkC = left;
        if (left <= 0) {
            if (Thing_PickTarget(a, 0xFA) != 0) {
                func_005E8E70(a);
            } else {
                a->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Step handler: step 0 starts motion 0x1D; step 1 waits for the animation, then starts motion 0x22 (or runs
   func_005F1A50 while byte 0x174 is 1 and the distance value is over 100); step 2 waits for the animation and hands
   over to action 4, step 4 or 2 by the flag of the character's entry. */
void func_005ECD50(ActorD *a) {
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x1D);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x22);
            break;
        }
        if (a->unk174 == 1 && !(a->unk1E4 <= 100.0f)) {
            func_005F1A50(a, 1, 0);
        }
        break;
    case 2:
        a->unk546 = 4;
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (D_0071A074[a->unkBB0 * 0x60] == 1) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(a, 4, 4);
                break;
            }
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 4, 2);
        }
        break;
    }
}

/* Roaming step handler: step 0 starts motion 1 and refreshes the heading goal; step 1 counts the timer at 0xE down and
   then picks the next idle or roam action, otherwise keeps the goal fresh, turns toward the point at 0xC60 and, once a
   target is picked, arms the wait at 0xC; step 2 counts that wait down and then starts the chase or goes back to step
   1. */
void func_005EA840(ActorD *a) {
    s16 left;
    s16 wait;

    a->unkBBC.byte[1] = 0;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 1);
        activate_actor_animation_track_banks(a);
        refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 0, a->unkBB5);
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(a);
        } else {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
            turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
            if (Thing_PickTarget(a, 0xFA) != 0) {
                a->act[2]++;
                a->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(a->unkCA2);
            }
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[a->unkBB8.byte[1]][0]);
        break;
    case 2:
        wait = a->unkC - 1;
        a->unkC = wait;
        if (wait <= 0) {
            if (Thing_PickTarget(a, 0xFA) != 0) {
                set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(a);
            } else {
                a->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[a->unkBB8.byte[1]][0]);
        break;
    }
}
