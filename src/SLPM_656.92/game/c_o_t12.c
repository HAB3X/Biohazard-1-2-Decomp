#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void func_005D9860(Thing *t, s32 a, s32 b);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(Thing *t);
void func_005E94F0(Thing *t, s32 a, s32 b);
void func_00615DB0(f32 s, Thing *t, void *p, void *q);
extern u8 D_0071CD50[];
void Char_SaveStart(Thing *t);
void Char_StartMotion(Thing *t, s32 id, f32 start, f32 blend);
void activate_actor_animation_track_banks(Thing *t);
void serialize_actor_state_message_candidate(Thing *t, s32 a);
void MotEvent_Sound(s32 id, Thing *t, s32 a, s32 b, f32 speed);

void func_005D93C0(Thing *t) {
    if (FIELD(t, f32, 0xBEC) < 450.0f) {
        if (t->act[0] == 1 && t->act[1] == 2) {
            func_005D9860(t, 1, 3);
        } else {
            func_005D9860(t, 1, 2);
        }
    } else {
        func_005D9860(t, 1, 9);
    }
}

void func_005DE040(Thing *t) {
    if (FIELD(t, f32, 0xBEC) < 200.0f) {
        choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
    } else {
        FIELD(t, u8, 0xBFC) = t->act[0];
        FIELD(t, u8, 0xBFD) = t->act[1];
        t->act[0] = 1;
        t->act[1] = 2;
        t->act[2] = 0;
        t->act[3] = 0;
        clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(t);
        FIELD(t, u8, 0xC54) = 1;
    }
}

void func_005E7F20(Thing *t) {
    FIELD(t, u16, 0x546) = 5;
    FIELD(t, u8, 0xC9E) = 1;
    FIELD(t, u32, 0xCB0) |= 0x201;
    t->act[2]++;
    FIELD(t, u8, 0x115) &= 0xFE;
    func_005E94F0(t, 5, 0);
    func_00615DB0(5.0f, t, (u8 *)t + 0xABC, D_0071CD50);
}

void func_006174B0(Thing *t) {
    FIELD(t, u8, 0x54B) = 0;
    FIELD(t, s16, 0x544) &= ~1;
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 1;
    t->act[3] = 0;
    Char_SaveStart(t);
    Char_StartMotion(t, 0x2050, 0.0f, 10.0f);
    activate_actor_animation_track_banks(t);
    serialize_actor_state_message_candidate(t, 1);
}

void func_00576B20(Thing *t, f32 speed) {
    switch (FIELD(t, u16, 0x212)) {
    case 3:
    case 0x35:
        MotEvent_Sound(0x32, t, 0, 0x19, speed);
        MotEvent_Sound(0x5A, t, 0, 0x19, speed);
        break;
    }
}
