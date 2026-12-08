/* GAME.BIN: the first phase bodies of the phase dispatchers (fifth pass) */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 D_0023BF7C;

void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);

/* Starts the walk motion toward the actor's route goal and works out how much of its wait remains. */
void func_00665A40(Thing *t) {
    s32 rate;
    s16 timer;

    t->act[2]++;
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, FIELD(t, s8, VER(0xB9D, 0xBB5)));
    rate = D_0023BF7C;
    timer = t->unkE;
    if (0x258 / rate < timer) {
        FIELD(t, s16, 0x10) = timer - (s16)(s32)(FIELD(t, f32, 0x1E8) - t->layers[0].unk0) / rate - 1;
    } else {
        FIELD(t, s16, 0x10) = -1;
    }
    t->unkC37 = 0;
}
