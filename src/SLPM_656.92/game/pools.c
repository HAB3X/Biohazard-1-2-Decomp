/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/game/pools.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
f32 flvecInnerProduct(const f32 *a, const f32 *b);
#define AREA_FACE(k, a, b, c)                                                               \
    t[0][0] = box[a][0];                                                                    \
    t[0][1] = box[a][1];                                                                    \
    t[0][2] = box[a][2];                                                                    \
    t[1][0] = box[b][0];                                                                    \
    t[1][1] = box[b][1];                                                                    \
    t[1][2] = box[b][2];                                                                    \
    t[2][0] = box[c][0];                                                                    \
    t[2][1] = box[c][1];                                                                    \
    t[2][2] = box[c][2];                                                                    \
    if (func_00340630(t[0], t[1], t[2], n[k]) == 0) {                                       \
        return 0;                                                                           \
    }                                                                                       \
    q[k] = *(AreaVec *)t[0];                                                                \
    pt = *(AreaVec *)p;                                                                     \
    pt.v[1] += 10.0f

s32 func_00595E50(f32 *p, f32 *q, f32 *n);

/* Whether p is in front of the plane through q with normal n. */
s32 func_00595E50(f32 *p, f32 *q, f32 *n) {
    f32 w[4];

    PointToPoint(w, p, q);
    return flvecInnerProduct(w, n) > 0.0f;
}
