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
void func_00658C20(Thing *t);
void func_006590A0(Thing *t, s32 a, s32 b);

void func_005B6650(Thing *t);
void func_006F3A70(Thing *t);
void func_00657410(Thing *t);
void func_006574B0(Thing *t);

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
        if (!(FIELD(t, f32, 0x1E4) < 20.0f)) {
            FIELD(t, u8, 0xC9E) = 0;
            func_005B9AF0(t, 1, 8);
        }
        break;
    }
}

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
        if (!(FIELD(t, f32, 0x1E4) < 20.0f)) {
            FIELD(t, u8, 0xC9E) = 0;
            func_006F7030(t, 1, 8);
        }
        break;
    }
}

void func_00657410(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00659EA0(t, 0xC, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (FIELD(t, s16, 0x540) > 0) {
                func_00658C20(t);
            } else {
                func_006590A0(t, 3, 4);
            }
        }
        break;
    }
}

void func_006574B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00659EA0(t, 0xD, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (FIELD(t, s16, 0x540) > 0) {
                func_00658C20(t);
            } else {
                func_006590A0(t, 3, 4);
            }
        }
        break;
    }
}
