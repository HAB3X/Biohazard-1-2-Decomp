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

void activate_actor_animation_track_banks(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
extern u8 D_0071A05A[];
extern u8 D_0023BF7C;
void activate_actor_animation_track_banks(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
s32 Thing_PickTarget(Thing *t, s32 a);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t);

void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);
extern u8 D_0023BF7C;
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
extern u8 D_0071A05A[];
extern f32 D_006F4DC4[][3];

void tick_actor_primary_five_secondary_one_timed_motion8_then_resume_actions_candidate(Thing *t);

/* Shows the actor, starts motion 7 and counts down a wait, then clears its record and chooses its next action. */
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
        tick_actor_animation_tracks_candidate(t, D_006F4DC4[t->unkBA1][0]);
        break;
    }
}
