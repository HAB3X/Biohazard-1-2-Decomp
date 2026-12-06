#include "common.h"
#include "thing.h"
#include "object.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_005D9DB0(Thing *t, s32 motion, f32 start);
void func_005D8CF0(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void func_005628D0(Thing *t, s32 motion);
void func_005625B0(Thing *t, s32 a, s32 b);
void func_0057A6E0(Thing *t, s32 motion);
void f2_func_0057A480(Thing *t, s32 a, s32 b);
extern u8 D_0071A075[];

void func_005D7900(Thing *t);
void func_0067CD10(Thing *t);
void func_00562250(Thing *t);
void func_0057A140(Thing *t);

void func_005D7900(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0x115) &= 0xFE;
        func_005D9DB0(t, 0x14, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            FIELD(t, u8, 0x115) |= 1;
            func_005D8CF0(t);
        }
        break;
    }
}

void func_0067CD10(Thing *t) {
    FIELD(t, s16, 0x546) = 0xD;
    FIELD(t, u8, 0xC9E) = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0x115) |= 1;
        func_00678E60(t, 0x3F, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
        break;
    }
}

void func_00562250(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005628D0(t, 0x132);
        FIELD(t, s16, 0xC4C) = 0;
        D_0071A075[FIELD(t, u8, 0xBB0) * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005625B0(t, 1, 0);
        }
        break;
    }
}

void func_0057A140(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0057A6E0(t, 0x12D);
        FIELD(t, s16, 0xC4C) = 0;
        D_0071A075[FIELD(t, u8, 0xBB0) * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            f2_func_0057A480(t, 1, 0);
        }
        break;
    }
}

void func_005E94F0(Thing *t, s32 motion, s32 mode);
void func_005E90D0(Thing *t, s32 a, s32 b);
void func_00659EA0(Thing *t, s32 motion, f32 start);
void func_00658C20(Thing *t);
void func_006590A0(Thing *t, s32 a, s32 b);
void func_005E6280(Thing *t);
void func_006575E0(Thing *t);
void f2_func_00561F90(Thing *t);
void func_00562040(Thing *t);

void func_005E6280(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0x115) &= 0xFE;
        func_005E94F0(t, 7, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            FIELD(t, u8, 0x115) |= 1;
            func_005E90D0(t, 1, 2);
        }
        break;
    }
}

void func_006575E0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00659EA0(t, 0x10, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (FIELD(t, s16, 0x540) > 0) {
                func_00658C20(t);
            } else {
                func_006590A0(t, 4, 4);
            }
        }
        break;
    }
}

void f2_func_00561F90(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005628D0(t, 0x12F);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (FIELD(t, s16, 0x540) > 0) {
                func_005625B0(t, 1, 0);
            } else {
                func_005625B0(t, 4, 2);
            }
        }
        break;
    }
}

void func_00562040(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005628D0(t, 0x130);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (FIELD(t, s16, 0x540) > 0) {
                func_005625B0(t, 1, 0);
            } else {
                func_005625B0(t, 4, 2);
            }
        }
        break;
    }
}
