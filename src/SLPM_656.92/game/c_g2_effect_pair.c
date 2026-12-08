#include "common.h"
#include "thing.h"
#include "object.h"

void func_0056AB70(s32 id, Thing *t, s32 a, s32 b, f32 x);
void spawn_node41_effect_on_bank_one_animation_crossing_candidate(s32 id, Thing *t, s32 a, f32 x);

void func_005774F0(Thing *t, f32 x);
void func_00578840(Thing *t, f32 x);
void func_00578900(Thing *t, f32 x);

/* Spawns the pair of effects that go with the actor's current motion. */
void func_005774F0(Thing *t, f32 x) {
    switch (FIELD(t, u16, 0x212)) {
    case 1:
    case 2:
        func_0056AB70(0x16, t, 2, 0, x);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x16, t, 0, x);
        break;
    case 0x33:
    case 0x34:
        func_0056AB70(0x18, t, 2, 0, x);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x18, t, 0, x);
        break;
    }
}

/* Spawns the pair of effects that go with the actor's current motion. */
void func_00578840(Thing *t, f32 x) {
    switch (FIELD(t, u16, 0x212)) {
    case 1:
    case 2:
        func_0056AB70(0x16, t, 2, 0, x);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x16, t, 0, x);
        break;
    case 0x33:
    case 0x34:
        func_0056AB70(0x18, t, 2, 0, x);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x18, t, 0, x);
        break;
    }
}

/* Spawns the pair of effects that go with the actor's current motion. */
void func_00578900(Thing *t, f32 x) {
    switch (FIELD(t, u16, 0x212)) {
    case 1:
    case 2:
        func_0056AB70(0x16, t, 2, 0, x);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x16, t, 0, x);
        break;
    case 0x33:
    case 0x34:
        func_0056AB70(0x18, t, 2, 0, x);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x18, t, 0, x);
        break;
    }
}
