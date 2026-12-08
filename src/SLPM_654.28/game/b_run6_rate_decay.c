/* GAME.BIN (File 1 only): motion rate decay */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);

extern f32 D_00239E78;

typedef struct {
    u8 pad0[0xE];
    s16 timer;
    u8 pad10[0xC40 - 0x10];
    f32 rate;
    u8 padC44[0xD45 - 0xC44];
    s8 exitDir;
} RateView;

/* Slows the actor's animation rate toward 1 each call and routes it on when its wait runs out. */
void decay_motion_rate_to_one_and_wait(Thing *t) {
    RateView *v = (RateView *)t;
    f32 rate;
    s16 n;

    rate = v->rate - D_00239E78;
    v->rate = rate;
    if (rate <= 1.0f) {
        v->rate = 1.0f;
    }
    if (tick_actor_animation_tracks_candidate(t, v->rate) == 2) {
        n = v->timer - 1;
        v->timer = n;
        if (n <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else if (v->exitDir != 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
    }
}
