#include "common.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void func_006F7500(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void func_006F6550(Thing *t);

/* Plays motion 0x15 on the actor and restarts it when told to. */
void func_006F6550(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006F7500(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 1;
        func_006F7500(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}
