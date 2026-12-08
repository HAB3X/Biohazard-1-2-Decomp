#include "common.h"
#include "thing.h"
#include "object.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void func_00708430(Thing *t);
void func_0058D9D0(Thing *t, s32 motion, f32 start);
void func_0058D5F0(Thing *t, s32 a, s32 b);
void func_006F7500(Thing *t, s32 motion, f32 start);
void func_006F7030(Thing *t, s32 a, s32 b);

void func_00704610(Thing *t);
void func_0058D080(Thing *t);
void func_006F5A60(Thing *t);

/* Counts down the actor's wait and, when it ends, moves it to its next step. */
void func_00704610(Thing *t) {
    FIELD(t, s16, 0x546) = 0xB;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0xFF:
    case 0:
        if (--t->unkE <= 0) {
            t->act[2] = 1;
            t->act[3] = 0;
            FIELD(t, u8, 0xC48) = 0;
            func_00708430(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Starts motion 0xF with the actor flagged, then moves it to action 4 when the animation ends. */
void func_0058D080(Thing *t) {
    t->unk32 = 0xFF;
    t->unk54A |= 4;
    t->unkC94 |= 0x301;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0058D9D0(t, 0xF, 0.0f);
        t->unkBA3 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_0058D5F0(t, 4, 0);
        }
        break;
    }
}

/* Starts motion 0x10, then starts motion 7 and moves the actor to action 1, substate 8 when the animation ends. */
void func_006F5A60(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006F7500(t, 0x10, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_006F7500(t, 7, 20.0f);
            activate_actor_animation_track_banks(t);
            func_006F7030(t, 1, 8);
        }
        break;
    }
}
