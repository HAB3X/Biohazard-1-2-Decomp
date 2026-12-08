#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern void *D_0023ACCC[];
extern void *D_0023ACD0[];
extern Vec4f **D_006F4CF4[];
void func_006050D0(Thing *t);
void select_actor_state_five_pattern_and_random_route_hold(Thing *t);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);
void func_00658520(Thing *t);

/* Saves the actor's state and resets its start values, then picks its next state. */
void func_00658520(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->unkC2E = 0;
    t->parts[33] |= 1;
    t->unk1A8 = D_0023ACCC[0];
    t->unk1D8 = D_0023ACD0[0];
    t->unkC70 = **D_006F4CF4[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    FIELD(t, u8, VER(0xD2B, 0xD43)) = 0;
    if (t->unkC30 != 0) {
        select_actor_state_five_pattern_and_random_route_hold(t);
        return;
    }
    func_006050D0(t);
    FIELD(t, u8, VER(0xD24, 0xD3C)) = 6;
    select_actor_state_one_pattern_with_health_weighted_rejection(t);
    FIELD(t, s16, VER(0xD12, 0xD2A)) = 1;
}
