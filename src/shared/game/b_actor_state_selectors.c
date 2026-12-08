/* GAME.BIN: actor 6c, 6ce and 6edec0 state selectors: target link transitions, variant choice and transition code forwarding. */

#include "common.h"
#include "ver.h"
#include "thing.h"

s32 Thing_PickTarget(Thing *t, s32 range);
void func_006BBB60(Thing *t, s32 a, s32 b);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 a, f32 b);

void tick_actor_6edec0_delayed_near_link_transition_candidate(Thing *t) {
    if (t->unkE <= 0) {
        t->unkE = 0;
        if (Thing_PickTarget(t, 0xFA) != 0 && t->target != NULL && FIELD(t, f32, VER(0xBD4, 0xBEC)) <= 500.0f) {
            func_006BBB60(t, 2, 0);
        }
    } else {
        t->unkE--;
    }
}

void choose_actor_6c_primary_one_secondary_e_and_reset_timers_candidate(Thing *t) {
    t->unkBA0 = 0xE;
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
    FIELD(t, u8, VER(0xC36, 0xC54)) = 1;
}

#ifdef VERSION_F2
void func_0057CB50(Thing *t, s16 motion, f32 a, f32 b);
#endif
void ensure_actor_6c_motion_without_blend_then_advance_one_step_candidate(Thing *t, s32 motion, f32 start) {
    if (t->unk520 != motion) {
#ifdef VERSION_F2
        func_0057CB50(t, motion, start, 0.0f);
#else
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, 0.0f);
#endif
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}
