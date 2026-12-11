/* GAME.BIN (File 1 only): small functions of the actors, rooms and scripts (second pass) */

#include "common.h"
#include "options.h"
#include "gamedecl.h"
#include "thing.h"

extern u8 *D_0023BFF4;
extern Options D_00306590;

f32 Char_GetDistance(u8 *o, f32 *pos);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

extern u32 D_0048AD90[];
extern void (*D_00707B10[])(void);

s32 test_near_script_position(void *o);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

s32 test_actor_within_20_of_script_position_1124_candidate(u8 *o) {
    return Char_GetDistance(o, (f32 *)(o + 0x1124)) < 20.0f;
}

void initialize_idle_and_immediately_advance_scenario29_phase_candidate(Thing *t);
void approach_scenario29_fixed_position(Thing *t);
void rotate_then_relocate_actor(Thing *t);

typedef struct {
    u8 pad0[0xBA0];
    u32 flags;
    u8 padBA4[0xFB7 - 0xBA4];
    u8 held;
    s8 heldB;
    u8 padFB9[0xFCC - 0xFB9];
    s8 fcc;
    u8 padFCD[0xFD1 - 0xFCD];
    u8 step;
    u8 padFD2[0xFD4 - 0xFD2];
    s16 motion;
    u8 padFD6[0x1150 - 0xFD6];
    s32 phase;
    u8 pad1154;
    s8 unk1155;
} ScenarioView;

/* Room 0x50 runs its three phase steps by the phase word at 0x1150; room 0x4C holds the actor in motion 8 with the 0xFCC flag set. */
void dispatch_scenario29_room50_phases_or_room4c_fcc_motion_eight_candidate(Thing *t) {
    ScenarioView *v = (ScenarioView *)t;

    if (t->scenario == 0x50) {
        switch (v->phase) {
        case 0:
            initialize_idle_and_immediately_advance_scenario29_phase_candidate(t);
            break;
        case 1:
            approach_scenario29_fixed_position(t);
            break;
        case 2:
            rotate_then_relocate_actor(t);
            break;
        }
    } else if (t->scenario == 0x4C) {
        switch (v->phase) {
        case 0:
            v->motion = 0x64D;
            v->unk1155 = 1;
            v->fcc = 1;
            v->held = 0xFF;
            if (!(v->flags & 0x80000)) {
                if (v->held != 8) {
                    t->act[0] = 0;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    v->heldB = 0;
                }
                v->held = 8;
                t->visible = 1;
            }
            v->step++;
            break;
        case 1:
            if (v->fcc == 0) {
                v->motion = 0x64D;
                v->unk1155 = 1;
                v->fcc = 1;
                v->held = 0xFF;
                if (!(v->flags & 0x80000)) {
                    if (v->held != 8) {
                        t->act[0] = 0;
                        t->act[1] = 0;
                        t->act[2] = 0;
                        t->act[3] = 0;
                        v->heldB = 0;
                    }
                    v->held = 8;
                    t->visible = 1;
                }
            }
            break;
        case 2:
            break;
        }
    }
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
    if (test_near_script_position(o)) {
        return 1;
    }
    return (D_0048AD90[0] & 0x20000) != 0;
}

void func_006C0D50(u8 *o) {
    D_00707B10[o[9]]();
    PlayerFlag_Put(0x50, 1, 0);
}
