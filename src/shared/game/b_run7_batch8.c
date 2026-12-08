/* GAME.BIN (both games) */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);

typedef struct {
    u8 pad[0x520];
    s16 marker;
} MarkerView;

/* For motion 0x66 and others, requests the sounds that go with each, once per motion. */
void dispatch_motion66_audio_with_520_duplicate_marker_candidate(Thing *t, f32 speed) {
    MarkerView *m = (MarkerView *)t;
    u16 motion;

    motion = FIELD(t, u16, 0x1F2);
    switch (motion) {
    case 0x66:
        if (m->marker != motion) {
            m->marker = motion;
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 2, 3, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        break;
    }
}

typedef struct {
    f32 speed;
    u8 pad[8];
} Speed12;
extern Speed12 D_006F4DC0[];
void activate_actor_animation_track_banks(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void route_actor_target_gate_to_controlled_reset_or_category_idle_candidate(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s32 step);

/* Plays motion 0x33 (0x13 in File 2) for ten updates, then routes the actor on. */
void play_motion_33_for_ten_service_updates(Thing *t) {
    u8 step;
    s16 n;

    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        t->unkE = 0xA;
        func_00678E60(t, VER(0x33, 0x13), 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        n = t->unkE - 1;
        t->unkE = n;
        if (n <= 0) {
            route_actor_target_gate_to_controlled_reset_or_category_idle_candidate(t);
        }
        break;
    }
}

/* Counts down the actor's wait, then routes it on, otherwise turns it toward its route goal. */
void tick_slow_turn_route(Thing *t) {
    s16 n;
    u8 row;

    n = t->unkE - 1;
    t->unkE = n;
    if (n <= 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
    } else {
        refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, FIELD(t, s8, VER(0xB9D, 0xBB5)));
        turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), 0x40);
        if (t->unkC94 & 0x800) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
        }
    }
    row = t->unkBA1;
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[row].speed);
}

