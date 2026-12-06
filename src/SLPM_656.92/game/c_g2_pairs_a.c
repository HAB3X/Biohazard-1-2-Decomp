#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void func_005B9FC0(Thing *t, s32 motion, f32 start);
void func_006F7500(Thing *t, s32 motion, f32 start);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Thing_PickTarget(Thing *t, s32 a);
extern u8 D_24B1D0;
extern void (*D_007186E0[])(Thing *t);
extern void (*D_0073E050[])(Thing *t);
void func_005E7DB0(Thing *t);
void func_00683030(Thing *t);
void func_005B79C0(Thing *t);
void func_006F4DE0(Thing *t);
void func_0058B9D0(Thing *t);
void dispatch_actor_6cf0c0_primary_one_alignment_route_candidate_006AD1F0(Thing *t);

void func_005E7DB0(Thing *t) {
    FIELD(t, s16, 0x546) = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xCB0) |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        t->act[2] = 3;
    }
}

void func_00683030(Thing *t) {
    FIELD(t, s16, 0x546) = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xCB0) |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        t->act[2] = 3;
    }
}

void func_005B79C0(Thing *t) {
    t->act[2]++;
    t->rot[2] = 0;
    t->rot[0] = 0;
    t->unkE = 30 / D_24B1D0;
    FIELD(t, f32, 0xD0) = 4.0f;
    func_005B9FC0(t, 9, 0.0f);
    activate_actor_animation_track_banks(t);
}

void func_006F4DE0(Thing *t) {
    t->act[2]++;
    t->rot[2] = 0;
    t->rot[0] = 0;
    t->unkE = 30 / D_24B1D0;
    FIELD(t, f32, 0xD0) = 4.0f;
    func_006F7500(t, 9, 0.0f);
    activate_actor_animation_track_banks(t);
}

void func_0058B9D0(Thing *t) {
    func_00604750(t, FIELD(t, f32, 0xBE4), FIELD(t, s32, 0xCA8), FIELD(t, f32, 0xBE8), 0xC);
    if (t->act[1] >= 2 && t->act[1] < 5) {
        Thing_PickTarget(t, 0xFA);
    }
    D_007186E0[t->act[1]](t);
}

void dispatch_actor_6cf0c0_primary_one_alignment_route_candidate_006AD1F0(Thing *t) {
    func_00604750(t, FIELD(t, f32, 0xBE4), FIELD(t, s32, 0xCA8), FIELD(t, f32, 0xBE8), 3);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        Thing_PickTarget(t, 0xFA);
    }
    D_0073E050[t->act[1]](t);
}
