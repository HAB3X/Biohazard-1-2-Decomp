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

void func_00675B50(Thing *t) {
    if (--FIELD(t, s16, 0xC) < 0) {
        if (FIELD(t, s32, 0xCB0) & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[FIELD(t, u8, 0xBB9)].speed);
}

void func_00675780(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
    FIELD(t, u8, 0xBBD) = 1;
}
