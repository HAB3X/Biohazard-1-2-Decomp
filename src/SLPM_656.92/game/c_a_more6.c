#include "common.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"

void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
extern u8 D_0071A05A[];
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
extern u8 D_0071A05A[];
extern u8 D_0023BF7C;
void activate_actor_animation_track_banks(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
s32 Thing_PickTarget(Thing *t, s32 a);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(Thing *t);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);
extern u8 D_0023BF7C;
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
extern u8 D_0071A05A[];
extern f32 D_006F4DC4[][3];
void func_005D6B80(Thing *t);
void tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(Thing *t);
void tick_actor_primary_five_secondary_one_timed_motion8_then_resume_actions_candidate(Thing *t);

void func_005D6B80(Thing *t) {
    FIELD(t, s32, 0xCB0) |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
        }
        break;
    }
}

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
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xCA2));
        }
        break;
    case 1:
        n = FIELD(t, s16, 0xC) - 1;
        FIELD(t, s16, 0xC) = n;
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

void tick_actor_primary_five_secondary_one_timed_motion8_then_resume_actions_candidate(Thing *t) {
    s16 n;

    t->unk54A |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        t->unkE = FIELD(t, u8, 0xBC4) * 60 / D_0023BF7C;
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            FIELD(t, u8, 0xC48) = 0;
            D_0071A05A[t->set * 0x60] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC4[FIELD(t, u8, 0xBB9)][0]);
        break;
    }
}
