/* BOTH GAMES | include > curve_matrix.h */
#ifndef CURVE_MATRIX_H
#define CURVE_MATRIX_H

/* A matrix made from curves of keys: how an item moves in the hand. */

#include "common.h"

/* A curve: its keys. */
typedef struct CurveRef {
    void *keys;
    s32 count;
} CurveRef;

/* What moves by curves, as far as the matrix they make. */
typedef struct CurveMatrixOwner {
    u8 unk0[0x180];
    f32 matrix[16];     /* 0x180 */
} CurveMatrixOwner;

u8 Curve_SetOwnerMatrixF2(CurveMatrixOwner *owner, CurveRef *curves, f32 time);

#endif
