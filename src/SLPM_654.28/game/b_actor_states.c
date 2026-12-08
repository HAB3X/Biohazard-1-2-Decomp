/* GAME.BIN (File 1 only): actor state choosers and the phase loops that scan the four players */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad[0xBA0];
    u8 mode;
    u8 padBA1[0xD45 - 0xBA1];
    s8 slope;
} InclineView;

u16 func_001ADEF0(s32 n);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(Thing *t);

/* Picks the actor's first mode at random (or by its slope), puts it in action 1 and publishes the change. */
void choose_actor_random_incline_initial(Thing *t) {
    InclineView *v = (InclineView *)t;
    s8 slope;

    if (func_001ADEF0(1) & 1) {
        v->mode = 0;
    } else {
        slope = v->slope;
        if (slope == 1) {
            v->mode = 2;
        } else if (slope == -1) {
            v->mode = 3;
        } else {
            v->mode = 1;
        }
    }
    t->act[0] = 1;
    t->act[1] = v->mode;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Sends the actor to action 1, substate 0x12 when a probe ahead of it hits something, otherwise picks a random
   mode by its slope. */
void choose_actor_probe(Thing *t) {
    InclineView *v = (InclineView *)t;
    f32 hit[3];
    f32 normal[3];
    Vec3 off;
    s8 slope;

    off.x = 0.0f;
    off.y = 110.0f;
    off.z = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, &off.x, t->rot[1], hit, normal) == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x12);
        return;
    }
    if (func_001ADEF0(1) & 1) {
        v->mode = 0;
    } else {
        slope = v->slope;
        if (slope == 1) {
            v->mode = 2;
        } else if (slope == -1) {
            v->mode = 3;
        } else {
            v->mode = 1;
        }
    }
    t->act[0] = 1;
    t->act[1] = v->mode;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Sends the actor to action 1, substate 0x12 when a probe ahead of it hits something, otherwise picks a random
   mode by its slope. */
void choose_actor_probe_or_random_incline(Thing *t) {
    InclineView *v = (InclineView *)t;
    f32 hit[3];
    f32 normal[3];
    Vec3 off;
    s8 slope;

    off.x = 0.0f;
    off.y = 110.0f;
    off.z = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, &off.x, t->rot[1], hit, normal) == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x12);
        return;
    }
    if (func_001ADEF0(1) & 1) {
        v->mode = 0;
    } else {
        slope = v->slope;
        if (slope == 1) {
            v->mode = 2;
        } else if (slope == -1) {
            v->mode = 3;
        } else {
            v->mode = 0xA;
        }
    }
    t->act[0] = 1;
    t->act[1] = v->mode;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Starts motion 0x15 or 0x14 on all tracks in action 4, by substate, or the base motion otherwise. */
void select_actor_6d_base_motion(Thing *t) {
    if (t->act[0] == 4) {
        if (t->act[1] == 2) {
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x15, 0.0f, 0.0f);
        } else {
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x14, 0.0f, 0.0f);
        }
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(t);
}
