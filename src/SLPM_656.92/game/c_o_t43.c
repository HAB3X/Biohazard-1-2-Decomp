#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

static inline f32 F32Val(f32 v) {
    return v;
}
void func_00604750(Thing *t, s32 a, f32 x, f32 y, s32 b);
s32 Thing_PickTarget(Thing *t, s32 a);
extern void (*D_0071C400[])(Thing *);
extern u8 D_0071A052[];
extern void (*D_249738[2])(Thing *);
void func_00548E30(Thing *t, s32 a);
void func_00548D70(Thing *t, s32 a);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern void (*D_0071C590[])(Thing *);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
extern u8 D_00760669[];
extern void (*D_0071F680[])(Thing *);
extern void (*D_0071A2E0[])(Thing *);
s32 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t);
f32 read_category_resource_float_at_bba_index(Thing *t);
extern void (*D_0071D880[])(Thing *);

void func_005D4E30(Thing *t) {
    f32 x = FIELD(t, f32, 0xBE4);
    s32 c = FIELD(t, s32, 0xCA8);
    f32 y = FIELD(t, f32, 0xBE8);

    func_00604750(t, c, F32Val(x), y, 0xE);
    if ((t->act[1] >= 3 && t->act[1] <= 7) || t->act[1] == 9 || t->act[1] == 0xB) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xCE7) = 0xFF;
        FIELD(t, u8, 0x115) |= 1;
    }
    D_0071C400[t->act[1]](t);
    if (t->act[1] != 0xA && FIELD(t, u16, 0x1E2) != D_0071A052[FIELD(t, u8, 0xBB0) * 0x60]) {
        t->visible = 0;
        t->act[0] = 5;
        t->act[1] = 6;
        t->act[3] = 0;
        t->act[2] = 0;
    }
}

void func_00569950(Thing *t) {
    f32 x = FIELD(t, f32, 0xBE4);
    s32 c = FIELD(t, s32, 0xCA8);
    f32 y = FIELD(t, f32, 0xBE8);

    func_00604750(t, c, F32Val(x), y, 0x13);
    D_249738[t->act[1]](t);
}

void func_00548A30(Thing *t) {
    f32 x = FIELD(t, f32, 0xBE4);
    s32 c = FIELD(t, s32, 0xCA8);
    f32 y = FIELD(t, f32, 0xBE8);
    s32 n;

    func_00604750(t, c, F32Val(x), y, 0xD);
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00548E30(t, (FIELD(t, u8, 0xB) & 1) + 0x64);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if ((s16)n < 0) {
                t->act[2] = 0;
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            func_00548D70(t, 2);
        }
        break;
    }
}

void func_005DAF80(Thing *t) {
    f32 x = FIELD(t, f32, 0xBE4);
    s32 c = FIELD(t, s32, 0xCA8);
    f32 y = FIELD(t, f32, 0xBE8);

    func_00604750(t, c, F32Val(x), y, 0x11);
    if (t->act[1] >= 3 && t->act[1] <= 7) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xCE6) = 0xFF;
        FIELD(t, u8, 0xCE5) = 0xFF;
        FIELD(t, u8, 0xCE4) = 0xFF;
        FIELD(t, u8, 0xCE7) = 0xFF;
        FIELD(t, u32, 0x1A8) = (*(u32 *)0x249CB0);
    }
    D_0071C590[t->act[1]](t);
    if (t->act[1] >= 0 && t->act[1] < 3) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC55);
    }
}

void func_0062A270(Thing *t) {
    f32 x = FIELD(t, f32, 0xBE4);
    s32 c = FIELD(t, s32, 0xCA8);
    f32 y = FIELD(t, f32, 0xBE8);

    func_00604750(t, c, F32Val(x), y, 0x19);
    if (D_00760669[FIELD(t, u8, 0xBB0) * 0x60] == 0 && t->act[1] >= 4 && t->act[1] <= 8) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xCE6) = 0xFF;
        FIELD(t, u8, 0xCE5) = 0xFF;
        FIELD(t, u8, 0xCE4) = 0xFF;
        FIELD(t, u8, 0xCE7) = 0xFF;
    }
    D_0071F680[t->act[1]](t);
}

void func_005BA9B0(Thing *t) {
    f32 x = FIELD(t, f32, 0xBE4);
    s32 c = FIELD(t, s32, 0xCA8);
    f32 y = FIELD(t, f32, 0xBE8);
    f32 f;

    func_00604750(t, c, F32Val(x), y, 4);
    if (t->act[1] >= 3 && t->act[1] <= 6) {
        refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(t);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xCE6) = 0xFF;
        FIELD(t, u8, 0xCE5) = 0xFF;
        FIELD(t, u8, 0xCE4) = 0xFF;
        f = read_category_resource_float_at_bba_index(t);
        FIELD(t, f32, 0xB4) = FIELD(t, f32, 0xB8) = FIELD(t, f32, 0xBC) = f;
    }
    D_0071A2E0[t->act[1]](t);
}

void func_005F8810(Thing *t) {
    f32 x;
    f32 y;
    s32 c;

    if (FIELD(t, u8, 0xBBB) == 2) {
        y = 200.0f + FIELD(t, f32, 0xD40);
        c = 0xFFFF;
    } else {
        y = FIELD(t, f32, 0xBE8);
        c = FIELD(t, s32, 0xCA8);
    }
    x = FIELD(t, f32, 0xBE4);
    func_00604750(t, c, x, y, 0x10);
    if (t->act[1] >= 4 && t->act[1] <= 0xB) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xCE6) = 0xFF;
        FIELD(t, u8, 0xCE5) = 0xFF;
        FIELD(t, u8, 0xCE4) = 0xFF;
        FIELD(t, u8, 0xCE7) = 0xFF;
        *(u8 *)(FIELD(t, u8, 0xBC4) + (s32)t + 0xF4) = 0;
    }
    D_0071D880[t->act[1]](t);
    if ((t->act[1] >= 0 && t->act[1] <= 2) || t->act[1] == 0xA) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC55);
    }
}
