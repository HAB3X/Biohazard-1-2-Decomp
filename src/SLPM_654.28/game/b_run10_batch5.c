/* GAME.BIN (File 1 only): the drift step of the state-one actors (run 10, fifth batch) */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[0x38];
    f32 pos[3];
    u8 pad44[0xC0 - 0x44];
    f32 vel[3];
    u8 padCC[0xF0 - 0xCC];
    f32 gain;
    u8 padF4[0x4E4 - 0xF4];
    f32 dir[3];
    u8 pad4F0[0x54A - 0x4F0];
    u16 flags;
} DriftView;
void flmatInit(f32 *m);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void flmatMakeScale(f32 x, f32 y, f32 z, f32 *m);
void flmatMul33_2(f32 *a, const f32 *b);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);

/* match: identity helper plus a named local make y and z load the position before the velocity (the original adds in that order) */
static inline f32 F32Val(f32 v) {
    return v;
}
/* Moves the actor by its drift: rebuilds the matrix from its rotation (heading only in action 3/5), scales it by the actor's x and z scale unless flag 8 of 0x54A is set, rotates the drift direction (0x4E4) into the velocity (0xC0), scales that by the gain at 0xF0 and adds it to the position. */
void func_00658630(Thing *t) {
    DriftView *v = (DriftView *)t;
    f32 m[16];
    f32 s[16];
    f32 py;
    f32 pz;

    flmatInit(m);
    if (t->act[0] == 3 && t->act[1] == 5) {
        func_00340310(0, t->rot[1], 0, m);
    } else {
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    }
    if (!(v->flags & 8)) {
        flmatMakeScale(t->scale[0], 1.0f, t->scale[2], s);
        flmatMul33_2(m, s);
    }
    v->flags &= 0xFFF7;
    flvecApplyMat33(v->vel, v->dir, m);
    v->vel[0] *= v->gain;
    v->vel[1] *= v->gain;
    v->vel[2] *= v->gain;
    v->pos[0] += v->vel[0];
    py = F32Val(v->pos[1]);
    v->pos[1] = py + v->vel[1];
    pz = F32Val(v->pos[2]);
    v->pos[2] = pz + v->vel[2];
}
