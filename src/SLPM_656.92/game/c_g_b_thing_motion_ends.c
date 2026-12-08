#include "common.h"
#include "thing.h"
typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;
extern void (*jtbl_006E4A10[])(Thing *);
extern ThingSpeed D_006F4DC0[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t);

void func_00675B50(Thing *t);
void func_00675780(Thing *t);

/* Counts down the actor's wait and routes it on; ticks its animation at its profile's speed. */
void func_00675B50(Thing *t) {
    if (--FIELD(t, s16, 0xC) < 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}

/* Runs the handler for the actor's current substate and sets its mode byte to 1. */
void func_00675780(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
    t->unkBA5 = 1;
}
