#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "gamedecl.h"
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
s16 func_00603480(void);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(Thing *t, s32 motion);
void activate_actor_animation_track_banks(Thing *t);
void tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(Thing *t);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(Thing *t);

void tick_actor_60f710_secondary_ten_motion18(Thing *t);
void tick_actor_60f710_secondary_nine_motion6(Thing *t);

/* Starts motion 0x18, then runs the actor's idle animation, its delayed reaction to a target and its effect timer. */
void tick_actor_60f710_secondary_ten_motion18(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(t, 0x18);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(t);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC56);
        break;
    }
}

/* Starts motion 6, then chooses the actor's next target action when the animation ends. */
void tick_actor_60f710_secondary_nine_motion6(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(t, 6);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
        }
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC56);
        break;
    }
}
