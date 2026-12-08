#include "common.h"
#include "thing.h"
#include "object.h"

void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
f32 flvecCalcLength(Vec3 *v);

typedef struct {
    u8 pad0[0x92];
    s16 yaw;
    u8 pad94[0xCBC - 0x94];
    Vec3 target;
    Vec3 delta;
    u8 padCD4[0xCD6 - 0xCD4];
    s16 targetYaw;
    s16 turn;
    u8 padCDC[0xCE2 - 0xCDA];
    u8 band;
} NearView;
#define KIND(t) (*(u8 *)((u8 *)(t) + 0xCDA))
#define SUB(t) (*(u8 *)((u8 *)(t) + 0xCDB))

s32 func_005DA9C0(Thing *t);
s32 func_0065B580(Thing *t);
s32 func_007100D0(Thing *t);

s32 func_005DA9C0(Thing *t) {
    NearView *v = (NearView *)t;
    s32 r = 0;
    f32 d;

    if (KIND(t) == 1) {
        switch (SUB(t)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
        case 11:
        case 12:
        case 13:
        case 14:
        case 17:
            func_00340560(&v->delta, &v->target, (Vec3 *)&t->pos[0]);
            d = flvecCalcLength(&v->delta);
            v->turn = v->targetYaw - v->yaw;
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                v->band = 0;
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* For an actor of kind 1 in certain substates, works out its distance and turn to its target; returns 1 when the
   target is between 10 and 500 units away. */
s32 func_0065B580(Thing *t) {
    NearView *v = (NearView *)t;
    s32 r = 0;
    f32 d;

    if (KIND(t) == 1) {
        switch (SUB(t)) {
        case 0:
        case 1:
        case 3:
        case 5:
        case 6:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
            func_00340560(&v->delta, &v->target, (Vec3 *)&t->pos[0]);
            d = flvecCalcLength(&v->delta);
            v->turn = v->targetYaw - v->yaw;
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                v->band = 0;
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* For an actor of kind 1 in certain substates, works out its distance and turn to its target; returns 1 when the
   target is between 10 and 500 units away. */
s32 func_007100D0(Thing *t) {
    NearView *v = (NearView *)t;
    s32 r = 0;
    f32 d;

    if (KIND(t) == 1) {
        switch (SUB(t)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            func_00340560(&v->delta, &v->target, (Vec3 *)&t->pos[0]);
            d = flvecCalcLength(&v->delta);
            v->turn = v->targetYaw - v->yaw;
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                v->band = 0;
                r = 1;
            }
            break;
        }
    }
    return r;
}
