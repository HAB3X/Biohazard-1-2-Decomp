#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "gamedecl.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, s32 act, s32 step);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(Thing *t, s32 motion);
void activate_actor_animation_track_banks(Thing *t);
extern Vec3 D_006F4DC4[];
void save_actor_60f710_state_transition_and_select_event_code_candidate(Thing *t, s32 act, s32 step);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(Thing *t);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(Thing *t, s32 motion, f32 start);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
void func_0057CC60(Thing *t, s32 motion, f32 start, f32 blend);
void func_005B5380(Thing *t);
void func_005ED1A0(Thing *t);
void initialize_actor_61c3e0_motion(Thing *t);
void tick_actor_60f710_primary_three(Thing *t);
void tick_actor_61c3e0_primary_three_motion23(Thing *t);

/* Starts motion 0, counts down the actor's wait, then chooses its next target action or turn. */
void func_005B5380(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1: {
        s16 n = t->unkE - 1;

        t->unkE = n;
        if (n < 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
    }
}

/* Starts motion 7 and runs the actor's idle animation, picking an idle variant when it becomes active. */
void func_005ED1A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unkBA3 == 2) {
            select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC4[t->unkBA1].x);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* Starts motion 0x2C or 0x30 in action 4, by substate, or motion 0 otherwise. */
void initialize_actor_61c3e0_motion(Thing *t) {
    f32 z = 0.0f;

    if (t->act[0] == 4) {
        if (t->act[1] == 3) {
            func_0057CC60(t, 0x2C, z, z);
        } else {
            func_0057CC60(t, 0x30, z, z);
        }
    } else {
        func_0057CC60(t, 0, z, z);
    }
    activate_actor_animation_track_banks(t);
}

/* Starts motion 0xA or 0xB, then sends the actor to a dying or recovery state by its health when the animation
   ends. */
void tick_actor_60f710_primary_three(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(t, FIELD(t, s16, 0x10) == 1 ? 0xA : 0xB);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp <= 0) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 0);
            } else {
                set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(t);
            }
        }
        break;
    }
}

/* Plays recoil motion 0x23 and, when it ends, moves the actor on to its ground state. */
void tick_actor_61c3e0_primary_three_motion23(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0x23, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, 4, 0);
        }
        break;
    }
}
