#include "common.h"
#include "ver.h"
#include "thing.h"

extern s16 D_0074DD6A[];
void flmatInit33(f32 *m, s32 a);
void func_006D47F0(Thing *t);
void func_006DDD20(Thing *t);

void func_006D47F0(Thing *t) {
    f32 f;

    if (D_0074DD6A[0] == FIELD(t, u16, 0x1F2)) {
        f = FIELD(t, f32, 0x1E4);
        if (!(f < 240.0f) && f <= (f32)0x302) {
            t->rot[1] += 0x4000;
            flmatInit33((f32 *)(FIELD(FIELD(t, u8 *, 0x34), u8 *, 0x824) + 0x40), D_0074DD6A[0]);
            return;
        }
    }
}

void func_006DDD20(Thing *t) {
    f32 f;

    if (D_0074DD6A[0] == FIELD(t, u16, 0x1F2)) {
        f = FIELD(t, f32, 0x1E4);
        if (!(f < 240.0f) && f <= (f32)0x302) {
            t->rot[1] += 0x4000;
            flmatInit33((f32 *)(FIELD(FIELD(t, u8 *, 0x34), u8 *, 0x824) + 0x40), D_0074DD6A[0]);
            return;
        }
    }
}
