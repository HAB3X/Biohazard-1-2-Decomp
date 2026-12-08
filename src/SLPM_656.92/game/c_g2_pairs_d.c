#include "common.h"
#include "thing.h"
#include "object.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void func_005B9FC0(Thing *t, s32 motion, f32 start);
void func_006F7500(Thing *t, s32 motion, f32 start);
void func_005B9AF0(Thing *t, s32 a, s32 b);
void func_006F7030(Thing *t, s32 a, s32 b);
void func_00659EA0(Thing *t, s32 motion, f32 start);
void hand_actor_over_to_target(Thing *t);
void func_006590A0(Thing *t, s32 a, s32 b);

void func_005B6650(Thing *t);
void func_006F3A70(Thing *t);
void func_00657410(Thing *t);
void func_006574B0(Thing *t);

/* Starts motion 7, then moves the actor to action 1, substate 8 once it passes frame 20. */
void func_005B6650(Thing *t) {
    *(u8 *)((s32)t + 0xC9E) = 1; /* match: integer-address first store, so the later byte stores do not share a pointer register */
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B9FC0(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 20.0f)) {
            t->unkC82 = 0;
            func_005B9AF0(t, 1, 8);
        }
        break;
    }
}

/* Starts motion 7, then moves the actor to action 1, substate 8 once it passes frame 20. */
void func_006F3A70(Thing *t) {
    *(u8 *)((s32)t + 0xC9E) = 1; /* match: integer-address first store, so the later byte stores do not share a pointer register */
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006F7500(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 20.0f)) {
            t->unkC82 = 0;
            func_006F7030(t, 1, 8);
        }
        break;
    }
}

/* Starts motion 0xC, then runs the actor's next step or moves it to action 3, substate 4 by its health when the
   animation ends. */
void func_00657410(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00659EA0(t, 0xC, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                hand_actor_over_to_target(t);
            } else {
                func_006590A0(t, 3, 4);
            }
        }
        break;
    }
}

/* Starts motion 0xD, then runs the actor's next step or moves it to action 3, substate 4 by its health when the
   animation ends. */
void func_006574B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00659EA0(t, 0xD, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                hand_actor_over_to_target(t);
            } else {
                func_006590A0(t, 3, 4);
            }
        }
        break;
    }
}
