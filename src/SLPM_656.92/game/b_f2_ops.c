/* GAME.BIN (File 2 only): script ops and motion steps of File 2's own code that have no File 1 twin under the same name: the script depth counters, door zone halfwords and a few actor steps. */

#include "common.h"
#include "thing.h"
#include "zonerec.h"

extern u8 D_00491291[];
extern s32 D_0048BE70[];
extern s32 D_0048BEB8[];
extern s32 D_0048BEE8[];

void func_00678E60(Thing *t, s32 motion, s8 mode);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
u16 func_001ADEF0(s32 n);
ZoneRec *Zone_FindDoor(u8 id);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);

void func_00658B00(Thing *t) {
    t->act[0] = 1;
    if ((func_001ADEF0(1) & 3) == 0) {
        t->act[1] = 0;
    } else {
        t->act[1] = 1;
    }
}

s32 func_006716B0(u32 *args) {
    ZoneRec *z;
    u16 v = args[1];
    u8 b = args[2];

    z = Zone_FindDoor(args[0]);
    if (z == NULL) {
        return 0;
    }
    if (z->kind == 0) {
        z->unk66 = v;
        z->unk72 = b;
    }
    return 0;
}

void func_0067BEE0(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        FIELD(t, u8, 0x115) |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

void func_0067AEB0(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (!(FIELD(t, f32, 0x1E4) < 12.0f)) {
        t->act[2]++;
        func_00678E60(t, 0x1C, 0);
    }
}

void func_00658B50(Thing *t) {
    t->act[0] = 1;
    if ((func_001ADEF0(1) & 3) == 0) {
        t->act[1] = 0;
    } else {
        t->act[1] = 1;
    }
}

void func_0067BE10(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (!(FIELD(t, f32, 0x1E4) < 12.0f)) {
        t->act[2]++;
        func_00678E60(t, 0x1A, 0);
    }
}

void func_0067C3A0(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        FIELD(t, u8, 0x115) |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

s32 func_006D8C10(u32 *args) {
    ZoneRec *z;
    u16 v = args[1];
    u8 b = args[2];

    z = Zone_FindDoor(args[0]);
    if (z == NULL) {
        return 0;
    }
    if (z->kind == 0) {
        z->unk66 = v;
        z->unk72 = b;
    }
    return 0;
}

s32 func_0066C270(void) {
    u8 n = D_00491291[0];

    D_0048BE70[n] = D_0048BEB8[n];
    return 1;
}

s32 func_0066C520(void) {
    u8 n = D_00491291[0];

    D_0048BE70[n] = D_0048BEB8[n];
    return 1;
}

s32 func_006709C0(void) {
    D_0048BEE8[D_00491291[0]] -= 1;
    return 0;
}

s32 func_00673670(void) {
    D_0048BEE8[D_00491291[0]] += 1;
    return 0;
}
