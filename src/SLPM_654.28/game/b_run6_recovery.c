/* GAME.BIN (File 1 only): initial motion, recovery 29 and directional reaction */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[0x54A];
    s16 flags;
    u8 pad54C[0x64C];
    u8 slot;
    u8 padB99[0xA];
    u8 mode;
    u8 padBA4[0x1];
    u8 hold;
} StartView;

extern u8 D_0071A075[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
s32 test_actor_nonpositive_health_and_roster_status_one_candidate(Thing *t);
void sample_two_actor_joint_surface_heights_and_approach_incline_angles_candidate(Thing *t, s32 a);

void start_recovery_motion_29_at_frame_sixteen_then_select_health_roster_outcome(Thing *t) {
    StartView *v = (StartView *)t;

    FIELD(t, s32, 0xC94) |= 0x201;
    D_0071A075[v->slot * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00679280(t, 0x29, 0, 16.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (test_actor_nonpositive_health_and_roster_status_one_candidate(t) != 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xB);
                break;
            }
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 2);
            break;
        }
        if (FIELD(t, s8, 0xD45) != 0 && !(FIELD(t, f32, 0x1E4) <= 100.0f)) {
            sample_two_actor_joint_surface_heights_and_approach_incline_angles_candidate(t, 1);
        }
        break;
    }
}

void play_directional_reaction_then_recovery_29_and_health_roster_transition(Thing *t) {
    StartView *v = (StartView *)t;

    FIELD(t, s32, 0xC94) |= 0x201;
    D_0071A075[v->slot * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, u8, 0xB1F) == 0) {
            func_00678E60(t, 0x21, 0);
            break;
        }
        func_00678E60(t, 0x22, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 0x29, 0);
            break;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (test_actor_nonpositive_health_and_roster_status_one_candidate(t) != 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xB);
                break;
            }
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 2);
            break;
        }
        if (FIELD(t, s8, 0xD45) != 0 && !(FIELD(t, f32, 0x1E4) <= 100.0f)) {
            sample_two_actor_joint_surface_heights_and_approach_incline_angles_candidate(t, 1);
        }
        break;
    }
}
