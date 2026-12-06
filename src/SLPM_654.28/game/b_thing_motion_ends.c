/* GAME.BIN (File 1 only): actor motion waits and ends: the timer or animation tracks run out, then the state advances or the authority is routed. */

#include "common.h"
#include "thing.h"

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;
extern void (*D_006E4A10[])(Thing *);
extern ThingSpeed D_006F4DC0[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t);
s32 return_first_matching_type_c_proxy_payload_only_when_admission_callback_returns_one(u8 type, f32 *pos);

void dispatch_secondary_state_then_mark_actor_mode_flag_a(Thing *t) {
    D_006E4A10[t->act[1]](t);
    FIELD(t, u8, 0xBA5) = 1;
}

void dispatch_secondary_state_then_mark_actor_mode_flag_b(Thing *t) {
    D_006E4A10[t->act[1]](t);
    FIELD(t, u8, 0xBA5) = 1;
}

void test_actor_region_membership_then_dispatch_secondary_state(Thing *t) {
    if (return_first_matching_type_c_proxy_payload_only_when_admission_callback_returns_one(FIELD(t, u8, 0xBAF), t->pos) != 0) {
        FIELD(t, s16, 0xD60) = 1;
    } else {
        FIELD(t, s16, 0xD60) = 0;
    }
    D_006E4A10[t->act[1]](t);
}

void wait_route_walk_recheck_timer_while_ticking_profile_rate(Thing *t) {
    if (--FIELD(t, s16, 0xC) < 0) {
        if (FIELD(t, s32, 0xC94) & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[FIELD(t, u8, 0xBA1)].speed);
}

void wait_motion_b_recheck_timer_then_authority_or_phase_one(Thing *t) {
    if (--FIELD(t, s16, 0xC) < 0) {
        if (FIELD(t, s32, 0xC94) & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[FIELD(t, u8, 0xBA1)].speed);
}

void wait_motion_d_recheck_timer_then_authority_or_phase_one(Thing *t) {
    if (--FIELD(t, s16, 0xC) < 0) {
        if (FIELD(t, s32, 0xC94) & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[FIELD(t, u8, 0xBA1)].speed);
}
