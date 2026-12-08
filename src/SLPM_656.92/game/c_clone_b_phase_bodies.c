#include "common.h"
#include "ver.h"
#include "thing.h"

void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void func_006783F0(Thing *t);
void func_00679180(Thing *t);

/* Moves to the next phase and starts motion 0x33 (0x13 in File 1). */
void func_006783F0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, VER(0x33, 0x13), 0);
    activate_actor_animation_track_banks(t);
}

/* Moves to the next phase and starts motion 0x33 (0x13 in File 1). */
void func_00679180(Thing *t) {
    t->act[2]++;
    func_00678E60(t, VER(0x33, 0x13), 0);
    activate_actor_animation_track_banks(t);
}
