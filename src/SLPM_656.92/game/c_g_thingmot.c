#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void flQuatCnv(f32 *q, f32 *m);

void func_005FD3D0(Thing *t);
void func_0062ECA0(Thing *t);

#pragma push
/* match: common-subexpression removal off, so field addresses are not kept in saved registers (as in the shared copy). */
#pragma opt_common_subs off
void func_005FD3D0(Thing *t) {
    f32 *m = t->mtx;
    f32 v[4];
    f32 q[16];

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (t->unkBA3) {
        flQuatCnv(&FIELD(t, f32, 0xD30), q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(v, &FIELD(t, f32, 0xD8), m);
    t->pos[0] += v[0] + FIELD(t, f32, 0xE4);
    t->pos[1] += v[1] + FIELD(t, f32, 0xE8);
    t->pos[2] += v[2] + FIELD(t, f32, 0xEC);
    FIELD(t, f32, 0xE0) = 0.0f;
    FIELD(t, f32, 0xDC) = 0.0f;
    FIELD(t, f32, 0xD8) = 0.0f;
    FIELD(t, f32, 0xEC) = 0.0f;
    FIELD(t, f32, 0xE8) = 0.0f;
    FIELD(t, f32, 0xE4) = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Builds the actor's matrix from its rotation, applies its pending offsets to its position and clears them. */
void func_0062ECA0(Thing *t) {
    f32 *m = t->mtx;
    f32 v[4];
    f32 q[16];

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (t->unkBA3) {
        flQuatCnv(&FIELD(t, f32, 0xD30), q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(v, &FIELD(t, f32, 0xD8), m);
    t->pos[0] += v[0] + FIELD(t, f32, 0xE4);
    t->pos[1] += v[1] + FIELD(t, f32, 0xE8);
    t->pos[2] += v[2] + FIELD(t, f32, 0xEC);
    FIELD(t, f32, 0xE0) = 0.0f;
    FIELD(t, f32, 0xDC) = 0.0f;
    FIELD(t, f32, 0xD8) = 0.0f;
    FIELD(t, f32, 0xEC) = 0.0f;
    FIELD(t, f32, 0xE8) = 0.0f;
    FIELD(t, f32, 0xE4) = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}
#pragma pop
