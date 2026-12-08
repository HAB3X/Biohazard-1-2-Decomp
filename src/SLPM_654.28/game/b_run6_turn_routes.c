/* GAME.BIN (File 1 only): motion override, slow turn routes, goal stepping */

#include "common.h"
#include "ver.h"
#include "thing.h"

f32 func_00341860(f32 x);
s32 func_00346C50(const f32 *a, const f32 *b);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);

typedef struct {
    u8 pad0[0x38];
    f32 x;
    f32 y;
    f32 z;
} PosView;

/* Moves the actor five units toward a goal on the ground plane, unless it is already within the threshold. */
void step_actor_five_units_toward_horizontal(Thing *t, f32 *goal, f32 threshold) {
    PosView *v = (PosView *)t;
    f32 dx;
    f32 dz;
    s16 angle;

    dx = goal[0] - v->x;
    dz = goal[2] - v->z;
    if (!(func_00341860(dx * dx + dz * dz) < threshold)) {
        angle = func_00346C50(&v->x, goal);
        v->x = v->x + 5.0f * func_003400C0(angle);
        v->z = v->z + 5.0f * func_00340100(angle);
    }
}
