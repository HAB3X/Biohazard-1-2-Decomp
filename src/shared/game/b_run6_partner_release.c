/* GAME.BIN: signal dependent health reduction */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[0xA];
    s8 step;
    u8 padB[3];
    s16 timer;
    u8 pad10[0x544 - 0x10];
    s16 health;
} HealthView;

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);

void apply_signal_dependent_small_health_reduction_or_cycle_timeout_partner_release(Thing *t) {
    HealthView *v = (HealthView *)t;
    Thing *partner;
    u8 link;
    s16 n;

    link = FIELD(t, u8, 0xB1E);
    partner = FIELD(t, Thing *, 0x24);
    if (link == 7) {
        v->step = 5;
        v->health -= 0xA;
        if (v->health <= 0) {
            v->health = 1;
        }
        func_00678E60(t, 0x4B, 0);
        return;
    }
    if (link == 4) {
        v->step = 5;
        v->health -= 0xA;
        if (v->health <= 0) {
            v->health = 1;
        }
        func_00678E60(t, 0x4A, 0);
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        n = v->timer - 1;
        v->timer = n;
        if (n < 0) {
            v->step = 5;
            FIELD(partner, s8, 0xB1E) = 0x63;
            func_00678E60(t, 0x4B, 0);
        }
    }
}
