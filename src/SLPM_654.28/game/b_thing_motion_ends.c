/* GAME.BIN (File 1 only): actor motion waits and ends: the timer or animation tracks run out, then the state advances or the authority is routed. */

#include "common.h"
#include "thing.h"

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;
extern void (*D_006E4A10[])(Thing *);
extern ThingSpeed D_006F4DC0[];
extern s32 D_48AD90[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t);
s32 return_first_matching_type_c_proxy_payload_only_when_admission_callback_returns_one(s32 type, f32 *pos);

/* Runs the handler for the actor's current substate and sets its mode byte to 1. */
void dispatch_secondary_state(Thing *t) {
    D_006E4A10[t->act[1]](t);
    t->unkBA5 = 1;
}

/* Runs the handler for the actor's current substate and sets its mode byte to 1. */
void dispatch_secondary_state_then_mark_actor(Thing *t) {
    D_006E4A10[t->act[1]](t);
    t->unkBA5 = 1;
}

/* Checks whether the actor is inside a matching region and sets its flag, then runs the handler for its substate. */
void test_actor_region_membership(Thing *t) {
    if (return_first_matching_type_c_proxy_payload_only_when_admission_callback_returns_one(FIELD(t, u8, 0xBAF), t->pos) != 0) {
        FIELD(t, s16, 0xD60) = 1;
    } else {
        FIELD(t, s16, 0xD60) = 0;
    }
    D_006E4A10[t->act[1]](t);
}

/* Counts a recheck timer down while the animation plays; when it ends, hands the actor on or goes back to phase 1. */
void wait_route_walk_recheck_timer(Thing *t) {
    if (--FIELD(t, s16, 0xC) < 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}

/* Counts a recheck timer down while the animation plays; when it ends, hands the actor on or goes back to phase 1. */
void wait_motion_b_recheck_timer(Thing *t) {
    if (--FIELD(t, s16, 0xC) < 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}

/* Counts a recheck timer down while the animation plays; when it ends, hands the actor on or goes back to phase 1. */
void wait_motion_d_recheck_timer(Thing *t) {
    if (--FIELD(t, s16, 0xC) < 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}

/* Finds the first region the actor is inside, latches its index and whether its event is set, then runs the handler for its substate. */
void latch_first_matching_region_event_then_dispatch_secondary_state(Thing *t);
#ifdef NON_MATCHING   /* 1 word: the final 'and' of the event bit test has its operands in the other order (and v0,v1,v0 instead of and v0,v0,v1) */
void latch_first_matching_region_event_then_dispatch_secondary_state(Thing *t) {
    s8 i;
    s32 *ev;

    for (i = 0; i < t->unkBAC[4]; i++) {
        ev = (s32 *)return_first_matching_type_c_proxy_payload_only_when_admission_callback_returns_one(i, t->pos);
        if (ev != NULL) {
            break;
        }
    }
    if (i >= t->unkBAC[4]) {
        t->unkD5B = 0;
    } else {
        t->unkD58 = i;
        if (t->unkD5B != 0 || (((s32 *)D_48AD90)[*ev >> 5] & (1 << (*ev & 0x1F)))) {
            t->unkD5B = 1;
        } else {
            t->unkD5B = 0;
        }
    }
    D_006E4A10[t->act[1]](t);
}
#endif
