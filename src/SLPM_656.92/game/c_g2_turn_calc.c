#include "common.h"
#include "thing.h"
#include "object.h"

s32 func_00346C50(const f32 *a, const f32 *b);
extern u8 D_24B1D0;


void func_006FF600(Thing *t, Vec3 *target, s16 frames);
void func_00705530(Thing *t, Vec3 *target, s16 frames);
void f2_func_006D1360(Thing *t, Vec3 *target, s16 frames);

/* Works out the turn step and the number of frames the actor needs to face a target point. */
void func_006FF600(Thing *t, Vec3 *target, s16 frames) {
    Vec3 v;
    u32 diff;
    u32 cur;
    s32 speed;

    v = *target;
    diff = (u16)func_00346C50(t->pos, (f32 *)&v);
    cur = FIELD(t, u16, 0x92);
    if (diff < cur) {
        diff += 0x10000;
    }
    diff -= cur;
    if (diff > 0x8000) {
        speed = frames * D_24B1D0;
        FIELD(t, s16, 0x9A) = -speed;
        FIELD(t, s16, 0xC) = (diff - 0x8000) / speed;
    } else {
        speed = frames * D_24B1D0;
        FIELD(t, s16, 0x9A) = speed;
        FIELD(t, s16, 0xC) = diff / speed;
    }
}

/* Works out the turn step and the number of frames the actor needs to face a target point. */
void func_00705530(Thing *t, Vec3 *target, s16 frames) {
    Vec3 v;
    u32 diff;
    u32 cur;
    s32 speed;

    v = *target;
    diff = (u16)func_00346C50(t->pos, (f32 *)&v);
    cur = FIELD(t, u16, 0x92);
    if (diff < cur) {
        diff += 0x10000;
    }
    diff -= cur;
    if (diff > 0x8000) {
        speed = frames * D_24B1D0;
        FIELD(t, s16, 0x9A) = -speed;
        FIELD(t, s16, 0xC) = (diff - 0x8000) / speed;
    } else {
        speed = frames * D_24B1D0;
        FIELD(t, s16, 0x9A) = speed;
        FIELD(t, s16, 0xC) = diff / speed;
    }
}

/* Works out the turn step and the number of frames the actor needs to face a target point. */
void f2_func_006D1360(Thing *t, Vec3 *target, s16 frames) {
    Vec3 v;
    u32 diff;
    u32 cur;
    s32 speed;

    v = *target;
    diff = (u16)func_00346C50(t->pos, (f32 *)&v);
    cur = FIELD(t, u16, 0x92);
    if (diff < cur) {
        diff += 0x10000;
    }
    diff -= cur;
    if (diff > 0x8000) {
        speed = frames * D_24B1D0;
        FIELD(t, s16, 0x9A) = -speed;
        FIELD(t, s16, 0xC) = (diff - 0x8000) / speed;
    } else {
        speed = frames * D_24B1D0;
        FIELD(t, s16, 0x9A) = speed;
        FIELD(t, s16, 0xC) = diff / speed;
    }
}
