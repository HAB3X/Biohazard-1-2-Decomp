/* GAME.BIN (File 1 only): the first phase bodies of the phase dispatchers (second pass) */

#include "common.h"
#include "ver.h"
#include "thing.h"

void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

void func_00669840(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x33, 0);
    activate_actor_animation_track_banks(t);
}

void func_0066A6F0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x33, 0);
    activate_actor_animation_track_banks(t);
}

void func_00674E50(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
    FIELD(t, u8, 0xC37) = 0;
}

void func_0066C070(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x3D, 0);
    FIELD(t, u8, 0xB1E) = 0;
    FIELD(t, u8, 0x115) &= 0xFE;
    FIELD(t, s32, 0xC94) &= ~0x20;
}

void func_00666850(Thing *t) {
    t->act[2]++;
    if (FIELD(t, u8, 0xC37) != 0) {
        func_00678E60(t, 0xC, 0);
    } else {
        func_00678E60(t, 0xB, 0);
    }
    activate_actor_animation_track_banks(t);
}

void func_006669C0(Thing *t) {
    t->act[2]++;
    if (FIELD(t, u8, 0xC37) != 0) {
        func_00678E60(t, 0xE, 0);
    } else {
        func_00678E60(t, 0xD, 0);
    }
    activate_actor_animation_track_banks(t);
}
