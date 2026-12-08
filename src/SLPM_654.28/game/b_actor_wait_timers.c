/* GAME.BIN (File 1 only): actor wait timers: two frame timers, the animation result and the target action admission. */

#include "common.h"
#include "thing.h"

/* The two frame timers of an actor (0xC and 0xE). */
typedef struct {
    u8 pad[0xC];
    s16 holdTimer;
    s16 waitTimer;
} TimerView;

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
void select_actor_height_and_related_flag_action_transition_candidate(Thing *t);

/* Counts the actor's hold and wait timers down; when the wait ends hands the actor on to its next action,
   otherwise steps its animation. */
void tick_idle_hold_timers(Thing *t) {
    TimerView *v = (TimerView *)t;

    if (--v->holdTimer <= 0) {
        v->holdTimer = 0;
    }
    if (--v->waitTimer < 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    } else {
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2 && v->holdTimer <= 0) {
            if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0) {
                select_actor_height_and_related_flag_action_transition_candidate(t);
            }
        }
    }
}

/* Counts the actor's hold and wait timers down; when the wait ends hands the actor on to its next action,
   otherwise steps its animation. */
void tick_dual_wait_timers(Thing *t) {
    TimerView *v = (TimerView *)t;

    if (--v->holdTimer <= 0) {
        v->holdTimer = 0;
    }
    if (--v->waitTimer <= 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    } else {
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2 && v->holdTimer <= 0) {
            if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0) {
                select_actor_height_and_related_flag_action_transition_candidate(t);
            }
        }
    }
}
