/* GAME.BIN (both games) */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

f32 Coll_GetFloorHeight(f32 *p, u8 *kind, s32 want);

/* Holds the actor's animation while it falls under gravity (up to a limit) until it reaches the floor. */
void hold_animation_and_accelerate_actor(Thing *t) {
    u8 kind;
    f32 floor;
    f32 y;
    f32 vy;

    tick_actor_animation_tracks_candidate(t, 0.0f);
    floor = Coll_GetFloorHeight(&t->pos[0], &kind, 0xFF);
    vy = t->unkD0;
    y = t->pos[1] + vy;
    t->pos[1] = y;
    if (y <= floor) {
        t->act[2]++;
        t->pos[1] = floor;
        t->parts[33] |= 1;
    }
    vy = t->unkD0 - 4.5f;
    t->unkD0 = vy;
    if (vy <= -300.0f) {
        t->unkD0 = -300.0f;
    }
}

