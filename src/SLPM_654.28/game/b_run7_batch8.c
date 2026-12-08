/* GAME.BIN (File 1 only) */

#include "common.h"
#include "ver.h"
#include "thing.h"

void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

extern void (*D_006E4AB0[])(Thing *t);
extern void (*D_006FD0E0[])(Thing *t);
extern void (*D_006E54F0[])(Thing *t);
void func_006782F0(Thing *t);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 Thing_TakeCandidateTarget(Thing *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void tick_actor_scenario_1c_repeated_numeric(Thing *t);

/* Runs the auxiliary sequence of the actor, only in scenario 0x1C. */
void tick_actor_6ed9c0_auxiliary_sequence(Thing *t) {
    switch (*(u16 *)0x3065AA) {
    case 0x1C:
        tick_actor_scenario_1c_repeated_numeric(t);
        break;
    }
}

/* Puts the actor in action 3, substate 2, when the flag is 0. */
void conditionally_enter_actor_primary_three(Thing *t, s32 flag) {
    switch ((u8)flag) {
    case 0:
        t->act[0] = 3;
        t->act[1] = 2;
        t->act[2] = 0;
        t->act[3] = 0;
        func_006782F0(t);
        break;
    }
}

/* Runs the handler for the actor's current substate when it has a target (or is in substate 0xB). */
void dispatch_paired_action_secondary_state(Thing *t) {
    void *target;
    s32 state;

    state = t->act[1];
    target = t->target;
    if (state == 0xB || target != NULL) {
        D_006E4AB0[(u8)state](t);
    }
}

/* Picks the actor's target when it is in a chase substate and runs the handler for its current substate. */
void dispatch_actor_6cf0c0_primary_one_route(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 3);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        Thing_PickTarget(t, 0xFA);
    }
    D_006FD0E0[t->act[1]](t);
}

/* When the animation ends hands the actor on to its next action; otherwise reacts when a target is found. */
void tick_motion_47_then_authority_route(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (t->unkB1E == 1 && Thing_TakeCandidateTarget(t) != 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 2);
        request_spatial_actor_sound_bank12(t, 0xE, 0);
    }
}

/* Steps the animation and, when it ends, sets the partner's mode to 2 and enters the next state. */
void finish_roster_paired_transition(Thing *t) {
    Thing *p;

    p = t->target;
    FIELD(t, s8, 0xC82) = 0;
    t->unk32 = 0xFF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        FIELD(p, s8, 0xB1E) = 2;
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 5, 0x11);
        FIELD(t, s8, 0xC2B) = 0x11;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
    }
}

extern f32 D_00239E78;
extern void (*D_006E5580[])(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void step_actor_five_units_toward_horizontal(Thing *t, f32 *goal, f32 threshold);

/* Takes over the actor's control and plays motion 0x1B, then routes it on when the animation ends. */
void force_control_override_play_motion_1b(Thing *t) {
    u8 step;

    FIELD(t, s8, 0xC82) = 1;
    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        t->parts[33] |= 1;
        func_00678E60(t, 0x1B, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
        break;
    }
}

/* Ticks motion 0x57 and, when it ends, starts motion 0x58; routes the actor on when it has no target. */
void tick_motion_57_then_select_motion_58(Thing *t) {
    Thing *p;

    p = t->target;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->parts[33] &= 1;
        func_00678E60(t, 0x58, 0);
        activate_actor_animation_track_banks(t);
    }
    if (p == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (!(FIELD(p, s32, 0xBA0) & 0x20000000)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    step_actor_five_units_toward_horizontal(t, (f32 *)((u8 *)t + 0xC44), 10.0f);
}
