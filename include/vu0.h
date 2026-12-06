#ifndef VU0_H
#define VU0_H

#include "common.h"

/* The VU0 math library (hand-written macro-mode assembly in the original; the PC port has C
   versions in its src/asm.c). Matrices are 4x4 f32, four rows; a vector goes through a matrix
   as x * row 0 + y * row 1 + z * row 2 (+ row 3). */

void Mtx_Mul(f32 *out, const f32 *a, const f32 *b);
void flvecNormalize(f32 *v);
f32 func_0018EDB0(f32 x);
f32 func_0018EED0(f32 x);
void flPS2SinCosFast(f32 *out, f32 x);
void flmatInit(f32 *m);
void flmatCopy(f32 *dst, const f32 *src);
void flmatRotXYZ33(f32 rx, f32 ry, f32 rz, f32 *m);
void build_orthonormal_basis_from_zy_inputs_candidate(f32 *m, const f32 *dir, const f32 *up);
void flmatTranspose33(f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void flmatInit33(f32 *m);
void flmatSetXYZ33(f32 rx, f32 ry, f32 rz, f32 *m);
f32 flSqrt(f32 x);
void flmatMakeScale(f32 x, f32 y, f32 z, f32 *m);
void flmatRotX33(f32 a, f32 *m);
void flmatInvert(f32 *out, const f32 *m);
void build_orthonormal_basis_from_xy_inputs_candidate(f32 *m, const f32 *a, const f32 *b);
void build_orthonormal_basis_from_xz_inputs_candidate(f32 *m, const f32 *a, const f32 *b);
f32 flFCVFcurveInterpolateLinear(f32 t, f32 y0, f32 x0, f32 y1, f32 x1);
f32 flFCVFcurveInterpolateHermite(f32 t, f32 y0, f32 x0, f32 m0, f32 y1, f32 x1, f32 m1);
void flmatMakeScale33(f32 x, f32 y, f32 z, f32 *m);
void flmatMakeTrans(f32 x, f32 y, f32 z, f32 *m);
void scale_all_matrix_components_in_place(f32 s, f32 *m);
void flmatScale33(f32 s, f32 *m);
void flmatRotY33(f32 a, f32 *m);
void flmatRotZ33(f32 a, f32 *m);
void build_matrix_basis_xzy_rotation_candidate(f32 rx, f32 ry, f32 rz, f32 *m);
void build_matrix_basis_yxz_rotation_candidate(f32 rx, f32 ry, f32 rz, f32 *m);
void flmatSetZYX33(f32 rx, f32 ry, f32 rz, f32 *m);
void Mtx_RotateXZY(f32 rx, f32 ry, f32 rz, f32 *m);
void compose_matrix_basis_zyx_rotation_candidate(f32 rx, f32 ry, f32 rz, f32 *m);
void flmatRotZXY33(f32 rx, f32 ry, f32 rz, f32 *m);
void flmatMul2(f32 *a, const f32 *b);
void flmatMul33(f32 *out, const f32 *a, const f32 *b);
void flmatMul33_2(f32 *a, const f32 *b);
void build_orthonormal_basis_from_yz_inputs_candidate(f32 *m, const f32 *a, const f32 *b);
void flmatBlend(f32 *out, const f32 *a, const f32 *b, f32 s, f32 u);
void flvecApplyMat33_2(f32 *v, const f32 *m);
void flvecApplyMatTrans(f32 *out, const f32 *v, const f32 *m);
f32 flvecCalcLength(const f32 *v);
f32 flvecCalcDistance(const f32 *a, const f32 *b);
f32 flvecInnerProduct(const f32 *a, const f32 *b);
void flvecOuterProduct(f32 *out, const f32 *a, const f32 *b);
/* SUBMAIN.BIN: out = v * s */
void func_003405D0(f32 *out, const f32 *v, f32 s);

#endif
