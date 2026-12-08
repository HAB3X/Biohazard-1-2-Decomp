/* GAME.BIN (File 1 only): direct home destination tick */

#include "common.h"
#include "ver.h"
#include "thing.h"

f32 func_00341860(f32 x);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);

typedef struct {
    u8 pad0[0x38];
    f32 x;
    f32 y;
    f32 z;
    u8 pad44[0xBDA - 0x44];
    s16 turnStep;
    u8 padBDC[0xC44 - 0xBDC];
    Vec3 goal;
    u8 padC50[0xD6C - 0xC50];
    Vec3 home;
} HomeView;

/* Sets the actor's home as its goal, steps the animation and turns toward it, ending when the actor is there. */
void tick_direct_home_destination(Thing *t) {
    HomeView *v = (HomeView *)t;
    f32 dx;
    f32 dz;

    v->goal = v->home;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, &v->goal.x, v->turnStep);
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        dx = v->goal.x - v->x;
        dz = v->goal.z - v->z;
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    }
}
