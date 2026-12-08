#include "common.h"
#include "thing.h"
#include "object.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void or_primary_animation_track_flags_82(Thing *t);
void func_005D9DB0(Thing *t, s32 motion, f32 start);
void func_005D9860(Thing *t, s32 a, s32 b);
void func_005D8CF0(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
s32 func_00679430(Thing *t);

void func_005D5220(Thing *t);
void func_005D7A70(Thing *t);
void func_005D5890(Thing *t);
void func_006757F0(Thing *t);

/* Starts motion 1, then sends the actor to action 1, substate 9 when the animation ends. */
void func_005D5220(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D9DB0(t, 1, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005D9860(t, 1, 9);
        }
        break;
    }
}

/* Starts motion 0x15 and clears the actor's counter, then runs its next step when the animation ends. */
void func_005D7A70(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkC2E = 0;
        func_005D9DB0(t, 0x15, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005D8CF0(t);
        }
        break;
    }
}

/* Starts motion 0xC, then sends the actor to action 1, substate 6 when the animation ends. */
void func_005D5890(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        or_primary_animation_track_flags_82(t);
        func_005D9DB0(t, 0xC, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005D9860(t, 1, 6);
        }
        break;
    }
}

/* Starts the actor's chosen motion (re-picking it unless the actor came from the matching state) and clears its
   counters. */
void func_006757F0(Thing *t) {
    t->act[2]++;
    if (FIELD(t, u8, 0xBFC) != 1 || (FIELD(t, u8, 0xBFD) != 0 && FIELD(t, u8, 0xBFD) != 6)) {
        FIELD(t, u8, 0xC56) = func_00679430(t);
    }
    func_00678E60(t, FIELD(t, u8, 0xC56), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
    FIELD(t, s16, 0x10) = 0;
}

void func_0070E6D0(Thing *t, s32 a, s32 b);
void func_0070DA60(Thing *t);
void func_0070E890(Thing *t, f32 speed);
void func_005D52A0(Thing *t);
void func_0070BCC0(Thing *t);

/* Starts motion 0 and counts down the actor's wait, then runs its next step. */
void func_005D52A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D9DB0(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005D8CF0(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Starts motion 0 and counts down the actor's wait, then runs its next step. */
void func_0070BCC0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0070E6D0(t, 0, 0);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_0070DA60(t);
        }
        func_0070E890(t, 1.0f);
        break;
    }
}
