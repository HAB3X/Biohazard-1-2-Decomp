/* SUBMAIN.BIN, File 2: its own copies of File 1 functions in src/shared/submain/ (ingame.c, geom.c), pointed at
   File 2's callees and data. */
#include "common.h"
#include "model.h"
#include "drawcb.h"

f32 turn65536_units_to_radians_single_wrap(u16 a);
f32 func_00191B60(f32 x);   /* sin */
f32 cosine_vu0_tail_adapter_candidate(f32 x);   /* cos */
void func_00342740(void *arg);
/* the matrix first, as ingame.c declares these (vu0.h has it last; the same registers) */
void compose_matrix_basis_zyx_rotation_candidate(f32 *m, f32 rx, f32 ry, f32 rz);
void flmatSetXYZ33(f32 *m, f32 rx, f32 ry, f32 rz);
extern f32 D_00249150;      /* a turn of 0x100 in radians */
extern f32 D_00249134;      /* a turn of 0x10000 in radians */

/* sin of a 0x100-a-turn angle (as sin_byte_angle). */
f32 func_00343080(u8 a) {
    return func_00191B60(D_00249150 * (f32)(u32)a);
}

/* sin of a 16-bit angle. */
f32 func_003430C0(u16 a) {
    return func_00191B60(D_00249134 * (u32)a);
}

/* cos of a 16-bit angle (as func_00340100). */
f32 func_00343100(u16 a) {
    return cosine_vu0_tail_adapter_candidate(D_00249134 * (u32)a);
}

/* Rotates m by three 16-bit angles (File 2's copy of func_00340290). */
void func_00343290(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = turn65536_units_to_radians_single_wrap((u16)rx);
    f32 y = turn65536_units_to_radians_single_wrap((u16)ry);

    compose_matrix_basis_zyx_rotation_candidate(m, x, y, turn65536_units_to_radians_single_wrap((u16)rz));
}

/* A rotation matrix from three 16-bit angles (File 2's copy of func_00340310). */
void func_00343310(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = turn65536_units_to_radians_single_wrap((u16)rx);
    f32 y = turn65536_units_to_radians_single_wrap((u16)ry);

    flmatSetXYZ33(m, x, y, turn65536_units_to_radians_single_wrap((u16)rz));
}

/* Render callback: runs func_00342740 on the callback's argument. */
void func_003466B0(DrawCb *cb) {
    func_00342740(cb->arg);
}
