/* GAME.BIN (File 1 only): the first phase bodies of the phase dispatchers (second pass) */

#include "common.h"
#include "ver.h"
#include "thing.h"

void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

/* Moves to the next phase and starts motion 0x33. */
void func_00669840(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x33, 0);
    activate_actor_animation_track_banks(t);
}

/* Moves to the next phase and starts motion 0x33. */
void func_0066A6F0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x33, 0);
    activate_actor_animation_track_banks(t);
}

/* Moves to the next phase, starts motion 0 and clears a state byte. */
void func_00674E50(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Moves to the next phase, starts motion 0x3D and clears the flags that kept the actor idle. */
void func_0066C070(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x3D, 0);
    t->unkB1E = 0;
    t->parts[33] &= 0xFE;
    t->unkC94 &= ~0x20;
}

/* Moves to the next phase and starts motion 0xC or 0xB, by a state byte. */
void func_00666850(Thing *t) {
    t->act[2]++;
    if (t->unkC37 != 0) {
        func_00678E60(t, 0xC, 0);
    } else {
        func_00678E60(t, 0xB, 0);
    }
    activate_actor_animation_track_banks(t);
}

/* Moves to the next phase and starts motion 0xE or 0xD, by a state byte. */
void func_006669C0(Thing *t) {
    t->act[2]++;
    if (t->unkC37 != 0) {
        func_00678E60(t, 0xE, 0);
    } else {
        func_00678E60(t, 0xD, 0);
    }
    activate_actor_animation_track_banks(t);
}
