/* GAME.BIN (File 2): small geometry and wait helpers. */

#include "common.h"
#include "object.h"

f32 flvecCalcDistance(const f32 *a, const f32 *b);
f32 flAbs(f32 x);
void flvecNormalize(f32 *v);

/* Puts in out the point r1 from a toward b and returns 1, unless b is further than r1 + r2 away (then 0). */
s32 func_0054A750(f32 *a, f32 *b, f32 *out, f32 r1, f32 r2) {
    Vec3 dir;

    if (r1 + r2 < flAbs(flvecCalcDistance(a, b))) {
        return 0;
    }
    dir.x = b[0] - a[0];
    dir.y = b[1] - a[1];
    dir.z = b[2] - a[2];
    flvecNormalize((f32 *)&dir);
    out[0] = a[0] + dir.x * r1;
    out[1] = a[1] + dir.y * r1;
    out[2] = a[2] + dir.z * r1;
    return 1;
}
