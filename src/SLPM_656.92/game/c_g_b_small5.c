#include "common.h"
#include "ver.h"
#include "thing.h"
#include "zonerec.h"
void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
f32 flvecCalcLength(Vec3 *v);
s32 test_saved_primary_cc2_equals_one(Thing *t);
typedef struct {
    u8 pad0[0x92];
    s16 yaw;
    u8 pad1[0xCBC - 0x94];
    Vec3 target;
    Vec3 delta;
    u8 pad2[0xCD6 - 0xCD4];
    s16 targetYaw;
    s16 turn;
    u8 pad3[0xCE2 - 0xCDA];
    u8 band;
} NearView;

s32 func_006A3750(Thing *t);

/* Works out the distance and turn to the actor's saved target and which of two ranges it is in; returns 0 when it
   is 500 or more away. */
s32 func_006A3750(Thing *t) {
    NearView *v = (NearView *)t;
    f32 d;

    if (test_saved_primary_cc2_equals_one(t) != 0) {
        func_00340560(&v->delta, &v->target, (Vec3 *)&t->pos[0]);
        d = flvecCalcLength(&v->delta);
        v->turn = v->targetYaw - v->yaw;
        if (d >= 500.0f) {
            return 0;
        }
        if (d <= 200.0f) {
            v->band = 0;
        } else {
            v->band = 1;
        }
        return 1;
    }
    return 0;
}
