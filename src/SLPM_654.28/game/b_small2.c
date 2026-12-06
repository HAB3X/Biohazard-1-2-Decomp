/* GAME.BIN (File 1 only): small functions of the actors, rooms and scripts (second pass) */

#include "common.h"
#include "options.h"
#include "gamedecl.h"
#include "thing.h"

extern u8 *D_0023BFF4;
extern Options D_00306590;

f32 Char_GetDistance(u8 *o, f32 *pos);
void dispatch_scenario29_room50_phases_or_room4c_fcc_motion_eight_candidate(Thing *t);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

extern u32 D_0048AD90[];
extern void (*D_00707B10[])(void);

s32 test_script_position_below_100_or_global_bit8_clear_candidate(void *o);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

s32 test_actor_within_20_of_script_position_1124_candidate(u8 *o) {
    return Char_GetDistance(o, (f32 *)(o + 0x1124)) < 20.0f;
}

void tick_room_script_only_when_scenario_3243da_equals29(Thing *t) {
    switch (D_00306590.unk1A) {
    case 0x29:
        dispatch_scenario29_room50_phases_or_room4c_fcc_motion_eight_candidate(t);
        break;
    }
}

s32 func_006C4AC0(u8 *o) {
    s32 hit;

    return Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), (f32 *)(D_0023BFF4 + 0x38), 0x20FFFF, 0, &hit) != 0;
}

s32 test_script_position_or_global_flag20000_candidate(void *o) {
    if (test_script_position_below_100_or_global_bit8_clear_candidate(o)) {
        return 1;
    }
    return (D_0048AD90[0] & 0x20000) != 0;
}

void func_006C0D50(u8 *o) {
    D_00707B10[o[9]]();
    PlayerFlag_Put(0x50, 1, 0);
}
