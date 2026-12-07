#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"

s32 pack_actor_health_d14_and_ba0_status_with_thresholds_four_hundred_six_hundred_candidate_005CD350(Thing *t);
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_two_hundred_eight_hundred_candidate_005CD410(Thing *t);
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_four_hundred_eight_hundred_candidate_005CD4D0(Thing *t);

s32 pack_actor_health_d14_and_ba0_status_with_thresholds_four_hundred_six_hundred_candidate_005CD350(Thing *t) {
    s32 r;
    s32 pct;
    u32 w;

    pct = (s32)(100.0f * ((f32)t->hp / (f32)FIELD(t, s16, 0x542)));
    if (FIELD(t, u16, 0xD18) < 400) {
        r = 0x100;
    } else if (FIELD(t, u16, 0xD18) < 600) {
        r = 0x101;
    } else {
        r = 0x102;
    }
    if (pct < 2) {
        w = FIELD(t, u32, 0xBB8);
    } else {
        if (pct < 20) {
            r += 3;
        } else if (pct < 50) {
            r += 6;
        } else {
            r += 9;
        }
        w = FIELD(t, u32, 0xBB8);
    }
    if (w & 1) {
        r |= 0x10;
    } else if (w & 2) {
        r |= 0x20;
    }
    return r;
}

s32 pack_actor_health_d14_and_ba0_status_with_thresholds_two_hundred_eight_hundred_candidate_005CD410(Thing *t) {
    s32 r;
    s32 pct;
    u32 w;

    pct = (s32)(100.0f * ((f32)t->hp / (f32)FIELD(t, s16, 0x542)));
    if (FIELD(t, u16, 0xD18) < 200) {
        r = 0x200;
    } else if (FIELD(t, u16, 0xD18) < 800) {
        r = 0x201;
    } else {
        r = 0x202;
    }
    if (pct < 2) {
        w = FIELD(t, u32, 0xBB8);
    } else {
        if (pct < 20) {
            r += 3;
        } else if (pct < 50) {
            r += 6;
        } else {
            r += 9;
        }
        w = FIELD(t, u32, 0xBB8);
    }
    if (w & 1) {
        r |= 0x10;
    } else if (w & 2) {
        r |= 0x20;
    }
    return r;
}

s32 pack_actor_health_d14_and_ba0_status_with_thresholds_four_hundred_eight_hundred_candidate_005CD4D0(Thing *t) {
    s32 r;
    s32 pct;
    u32 w;

    pct = (s32)(100.0f * ((f32)t->hp / (f32)FIELD(t, s16, 0x542)));
    if (FIELD(t, u16, 0xD18) < 400) {
        r = 0x300;
    } else if (FIELD(t, u16, 0xD18) < 800) {
        r = 0x301;
    } else {
        r = 0x302;
    }
    if (pct < 2) {
        w = FIELD(t, u32, 0xBB8);
    } else {
        if (pct < 20) {
            r += 3;
        } else if (pct < 50) {
            r += 6;
        } else {
            r += 9;
        }
        w = FIELD(t, u32, 0xBB8);
    }
    if (w & 1) {
        r |= 0x10;
    } else if (w & 2) {
        r |= 0x20;
    }
    return r;
}
