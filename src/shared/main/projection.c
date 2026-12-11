/* The projection: a perspective matrix into one of the scratchpad's matrix slots, then the
   matrices the renderer derives from it. */
#ifdef VERSION_F2   /* File 2's names for these */
#define D_00277220 flACRVIEWPORT
#endif
#ifdef VERSION_F2   /* File 2's names for these */
#define D_0023BA4C flViewportDX
#define func_00196C20 flPS2SendRenderState_SCISSOR
#endif
#include "common.h"
#include "ps2mem.h"
#include "system.h"

void flPS2SinCosFast(f32 *out, f32 x);   /* VU0: sin and cos of x */

void flSinCos(f32 *s, f32 *c, f32 x);   /* mathf.c */

void flmatInit(Mat44 *m);           /* VU0: identity */
void flmatCopy(Mat44 *dst, Mat44 *src);

extern Mat44 flPS2CLIPPROJ;
extern f32 flViewportLY;
extern f32 flViewportLX;
extern f32 flViewportDH;
extern f32 flViewportDW;
void Mtx_Mul(void *out, void *a, void *b);
extern Mat44 D_002771A0;
extern Mat44 D_002771E0;
extern Mat44 D_00277220;
void flPS2MakeClipViewport(s32 x, s32 y, s32 w, s32 h, f32 zn, f32 zf);
extern Mat44 flPS2VIEWPORT;
extern f32 flViewportCY;
extern f32 flViewportCX;
extern f32 D_0023BA48;
extern f32 D_0023BA4C;
extern s32 flHeight;          /* frame buffer height */
extern s32 flWidth;          /* frame buffer width */
s32 func_00196C20(s32 x, s32 y, s32 w, s32 h, s32 ctx);
void flmatTranspose33(Mat44 *m);                       /* VU0: transpose the 3x3 part */
void flvecApplyMat33(f32 *out, Vec3 *v, Mat44 *m);    /* VU0: v times the 3x3 part */
void flmatMakeScale33(f32 x, f32 y, f32 z, f32 *m);   /* VU0: a scale into rows 0-2 */
void flmatMul33_2(f32 *a, const f32 *b);          /* VU0 */
void flmatMul2(f32 *a, const f32 *b);          /* VU0: a = a * b */
void flvecApplyMatTrans(f32 *out, const f32 *v, const f32 *m);

/* A perspective matrix (fov in radians, aspect = width / height). */
// src: MH1 0x00171660
void flmatMakeProjection(Mat44 *m, f32 a, f32 b, f32 fov, f32 aspect) {
    f32 c;
    f32 s;

    fov *= 0.5f;
    flSinCos(&s, &c, fov);
    flmatInit(m);
    m->m[0][0] = c / s / aspect;
    m->m[1][1] = c / s;
    m->m[2][2] = -(a + b) / (a - b);
    m->m[2][3] = -1.0f;
    m->m[3][2] = -(2.0f * a * b) / (a - b);
    m->m[3][3] = 0;
}

/* The projection scaled to the screen. */
// src: MH1 0x00171730
void flPS2MakeClipProjection(Mat44 *m) {
    flmatCopy(&flPS2CLIPPROJ, m);
    flPS2CLIPPROJ.m[0][0] = 2.0f * flPS2CLIPPROJ.m[0][0] / (flViewportLX / (0.5f * flViewportDW));
    flPS2CLIPPROJ.m[1][1] = 2.0f * flPS2CLIPPROJ.m[1][1] / (flViewportLY / (0.5f * flViewportDH));
}

/* Builds the projection matrix for a slot, with its clip version, from the near and far planes, field of view and
   aspect ratio. */
void flmatrMakeProjection(f32 a, f32 b, f32 fov, f32 aspect, s32 slot) {
    Mat44 *m = &((Mat44 *)PS2_SPR(0x70003700))[slot];

    flmatMakeProjection(m, a, b, fov, aspect);
    flPS2MakeClipProjection(m);
    Mtx_Mul(&D_002771A0, PS2_SPR(0x70003F00), PS2_SPR(0x70003F80));
    Mtx_Mul(&D_002771E0, PS2_SPR(0x70003F00), &D_00277220);
}

#ifdef NON_MATCHING   /* stores scheduled in a different order */
/* The screen matrix for a w x h viewport centred at the GS offset. */
// src: MH1-SYM 0x00171BE0
void flPS2MakeClipViewport(s32 x, s32 y, s32 w, s32 h, f32 zn, f32 zf) {
    flmatInit(&flPS2VIEWPORT);
    flPS2VIEWPORT.m[0][0] = w / 2;
    flPS2VIEWPORT.m[3][3] = 1.0f;
    flPS2VIEWPORT.m[2][2] = zf - zn;
    flPS2VIEWPORT.m[3][0] = flViewportCX;
    flPS2VIEWPORT.m[3][1] = flViewportCY;
    flPS2VIEWPORT.m[1][1] = -(f32)(h / 2);
    flPS2VIEWPORT.m[2][2] = flPS2VIEWPORT.m[2][2] * (0.5f * -flPs2State.zMax);
    flPS2VIEWPORT.m[3][2] = 0.5f * flPs2State.zMax;
}
#endif

/* The viewport: screen matrices for (x, y, w, h) and depths zn..zf. */
void flmatMakeViewport(Mat44 *m, s32 x, s32 y, s32 w, s32 h, f32 zn, f32 zf) {
    s32 hw = w / 2;
    f32 fw;
    f32 fh;
    f32 dz;
    f32 fx;
    f32 fy;

    fw = hw;
    fh = h / 2;
    flmatInit(&D_00277220);
    D_00277220.m[0][0] = fw;
    D_00277220.m[1][1] = -fh;
    D_00277220.m[3][2] = zn;
    dz = zf - zn;
    D_00277220.m[3][3] = 1.0f;
    D_00277220.m[2][2] = dz;
    D_00277220.m[3][0] = (f32)x + fw;
    D_00277220.m[3][1] = (f32)y + fh;
    if (flPs2State.field == 0) {
        y /= 2;
        h /= 2;
    }
    fw = hw;
    fh = h / 2;
    flmatInit(m);
    fx = x;
    fy = y;
    m->m[0][0] = fw;
    m->m[1][1] = -fh;
    m->m[2][2] = dz;
    m->m[3][0] = fx + fw;
    m->m[3][1] = fy + fh;
    m->m[3][3] = 1.0f;
    m->m[2][2] *= 0.5f * -flPs2State.zMax;
    m->m[3][0] += 2048 - (flWidth >> 1);
    m->m[3][1] += 2048 - (flHeight >> 1);
    m->m[3][2] = 0.5f * flPs2State.zMax;
    flViewportCX = m->m[3][0];
    flViewportCY = m->m[3][1];
    D_0023BA4C = fx;
    D_0023BA48 = fy;
    flViewportDW = w;
    flViewportDH = h;
    flViewportLX = 2048.0f - flViewportCX;
    if (flViewportLX < 0.0f) {
        flViewportLX *= -1.0f;
    }
    flViewportLX = 2048.0f - flViewportLX;
    flViewportLY = 2048.0f - flViewportCY;
    if (flViewportLY < 0.0f) {
        flViewportLY *= -1.0f;
    }
    flViewportLY = 2048.0f - flViewportLY;
    flPS2MakeClipViewport(0, 0, flViewportLX, flViewportLY, zn, zf);
}

/* A viewport in matrix slot `slot` (and the GS scissor for it). */
void flmatrMakeViewport(s32 slot, s32 x, s32 y, s32 w, s32 h, f32 zn, f32 zf) {
    flmatMakeViewport(&((Mat44 *)PS2_SPR(0x70003700))[slot], x, y, w, h, zn, zf);
    flPS2MakeClipProjection(PS2_SPR(0x70003F00));
    Mtx_Mul(&D_002771A0, PS2_SPR(0x70003F00), PS2_SPR(0x70003F80));
    Mtx_Mul(&D_002771E0, PS2_SPR(0x70003F00), &D_00277220);
    if (flPs2State.field == 0) {
        y /= 2;
        h /= 2;
    }
    func_00196C20(x, y, w, h, 2);
}

/* Inverts a rotation + translation matrix in place. */
void invert_rigid_transform(Mat44 *m) {
    Vec3 t;

    t.x = -m->m[3][0];
    t.y = -m->m[3][1];
    t.z = -m->m[3][2];
    flmatTranspose33(m);
    flvecApplyMat33(m->m[3], &t, m);
}

/* Moves a matrix by (x, y, z). */
void add_matrix_translation_xyz(Mat44 *m, f32 x, f32 y, f32 z) {
    m->m[3][0] += x;
    m->m[3][1] += y;
    m->m[3][2] += z;
}

/* Moves a matrix by v. */
// src: MH1 0x00171EA0
void flmatAddTrans2(Mat44 *m, f32 *v) {
    m->m[3][0] += v[0];
    m->m[3][1] += v[1];
    m->m[3][2] += v[2];
}

/* Sets the translation row. */
// src: MH1 0x00171E90
void flmatSetTrans(f32 x, f32 y, f32 z, f32 *m) {
    m[12] = x;
    m[13] = y;
    m[14] = z;
}

/* A matrix's translation row. */
// src: MH1 0x00171EE0
void flmatGetTrans(f32 *out, const Mat44 *m) {
    out[0] = m->m[3][0];
    out[1] = m->m[3][1];
    out[2] = m->m[3][2];
}

/* Copies a matrix's 3x3 part. */
// src: MH1-SYM 0x00172CE0
void flmatCopy33(Mat44 *dst, Mat44 *src) {
    dst->m[0][0] = src->m[0][0];
    dst->m[0][1] = src->m[0][1];
    dst->m[0][2] = src->m[0][2];
    dst->m[1][0] = src->m[1][0];
    dst->m[1][1] = src->m[1][1];
    dst->m[1][2] = src->m[1][2];
    dst->m[2][0] = src->m[2][0];
    dst->m[2][1] = src->m[2][1];
    dst->m[2][2] = src->m[2][2];
}

/* clang-format off */
/* Every component of the 4x4 matrix m times s (VU0). */
asm void scale_all_matrix_components_in_place(f32 s, f32 *m) {
    .set noreorder
    mfc1 a2, f12
    lqc2 vf4, 0x0(a0)
    lqc2 vf5, 0x10(a0)
    lqc2 vf6, 0x20(a0)
    qmtc2.ni a2, vf20
    lqc2 vf7, 0x30(a0)
    vnop
    vnop
    vmulx.xyzw vf4, vf4, vf20x
    vmulx.xyzw vf5, vf5, vf20x
    vmulx.xyzw vf6, vf6, vf20x
    vmulx.xyzw vf7, vf7, vf20x
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    sqc2 vf6, 0x20(a0)
    jr ra
    sqc2 vf7, 0x30(a0)
}
/* clang-format on */

/* clang-format off */
/* The 3x3 part of m times s (VU0). */
asm void flmatScale33(f32 *m, f32 s) {
    .set noreorder
    mfc1 a2, f12
    lqc2 vf4, 0x0(a0)
    lqc2 vf5, 0x10(a0)
    lqc2 vf6, 0x20(a0)
    qmtc2.ni a2, vf20
    vmulx.xyz vf4, vf4, vf20x
    vmulx.xyz vf5, vf5, vf20x
    vmulx.xyz vf6, vf6, vf20x
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    jr ra
    sqc2 vf6, 0x20(a0)
}
/* clang-format on */

/* Scales m by (x, y, z). */
// src: MH1 0x00171E50
void flmatScaleFactor33(Mat44 *m, f32 x, f32 y, f32 z) {
    Mat44 s;

    flmatMakeScale33(x, y, z, (f32 *)&s);
    flmatMul33_2((f32 *)m, (f32 *)&s);
}

/* v on screen: through the world-to-view (scratchpad 0x3700), view-to-screen (0x3F40) and
   D_002771E0 matrices. */
void flvecrRotTransPers(f32 *out, const f32 *v) {
    Mat44 m;

    Mtx_Mul(&m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40));
    flmatMul2((f32 *)&m, (f32 *)&D_002771E0);
    flvecApplyMatTrans(out, v, (f32 *)&m);
}

/* Copies scratchpad matrix n (at 0x70003700) to dst. */
void copy_scratchpad_matrix_slot(Mat44 *dst, s32 n) {
    *dst = ((Mat44 *)PS2_SPR(0x70003700))[n];
}

#ifdef NON_MATCHING   /* the original uses VU0 macro-mode instructions (lqc2, vrsqrt, vopmula) that plain C cannot produce */
extern f32 sqrtf(f32 x);

/* Row 0 is a normalised, row 2 is the normalised cross product of a and b, row 1 completes the basis; column 3 is 0,0,0,1. */
void build_orthonormal_basis_from_xy_inputs_candidate(f32 *m, const f32 *a, const f32 *b) {
    f32 ax = a[0], ay = a[1], az = a[2];
    f32 bx = b[0], by = b[1], bz = b[2];
    f32 inv;
    f32 cx, cy, cz;

    inv = 1.0f / sqrtf(ax * ax + ay * ay + az * az);
    ax *= inv; ay *= inv; az *= inv;
    inv = 1.0f / sqrtf(bx * bx + by * by + bz * bz);
    bx *= inv; by *= inv; bz *= inv;
    cx = ay * bz - az * by;
    cy = az * bx - ax * bz;
    cz = ax * by - ay * bx;
    inv = 1.0f / sqrtf(cx * cx + cy * cy + cz * cz);
    cx *= inv; cy *= inv; cz *= inv;
    m[0] = ax; m[1] = ay; m[2] = az; m[3] = 0.0f;
    m[4] = cy * az - cz * ay;
    m[5] = cz * ax - cx * az;
    m[6] = cx * ay - cy * ax;
    m[7] = 0.0f;
    m[8] = cx; m[9] = cy; m[10] = cz; m[11] = 0.0f;
    m[15] = 1.0f;
}
#endif

/* Builds a rotation matrix whose z row is the normalised vector b and whose x row is the
   normalised cross product of a and b; the y row completes the basis. */
#ifdef NON_MATCHING   /* the original runs on VU0 (quad loads, vrsqrt, vopmula/vopmsub); plain C compiles to scalar float code */
void build_orthonormal_basis_from_zy_inputs_candidate(f32 *m, const f32 *b, const f32 *a) {
    f32 x[3];
    f32 y[3];
    f32 z[3];
    f32 za[3];
    f32 len;
    s32 i;

    len = 1.0f / sqrtf(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
    for (i = 0; i < 3; i++) {
        za[i] = a[i] * len;
    }
    len = 1.0f / sqrtf(b[0] * b[0] + b[1] * b[1] + b[2] * b[2]);
    for (i = 0; i < 3; i++) {
        z[i] = b[i] * len;
    }
    x[0] = za[1] * z[2] - za[2] * z[1];
    x[1] = za[2] * z[0] - za[0] * z[2];
    x[2] = za[0] * z[1] - za[1] * z[0];
    len = 1.0f / sqrtf(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]);
    for (i = 0; i < 3; i++) {
        x[i] *= len;
    }
    y[0] = z[1] * x[2] - z[2] * x[1];
    y[1] = z[2] * x[0] - z[0] * x[2];
    y[2] = z[0] * x[1] - z[1] * x[0];
    for (i = 0; i < 3; i++) {
        m[i] = x[i];
        m[4 + i] = y[i];
        m[8 + i] = z[i];
    }
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
}
#endif

float sqrtf(float);
void build_orthonormal_basis_from_yz_inputs_candidate(f32 *m, const f32 *a, const f32 *b) {
    f32 x[3];
    f32 y[3];
    f32 z[3];
    f32 yb[3];
    f32 len;
    s32 i;

    len = 1.0f / sqrtf(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
    for (i = 0; i < 3; i++) {
        y[i] = a[i] * len;
    }
    len = 1.0f / sqrtf(b[0] * b[0] + b[1] * b[1] + b[2] * b[2]);
    for (i = 0; i < 3; i++) {
        yb[i] = b[i] * len;
    }
    x[0] = y[1] * yb[2] - y[2] * yb[1];
    x[1] = y[2] * yb[0] - y[0] * yb[2];
    x[2] = y[0] * yb[1] - y[1] * yb[0];
    len = 1.0f / sqrtf(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]);
    for (i = 0; i < 3; i++) {
        x[i] *= len;
    }
    z[0] = x[1] * y[2] - x[2] * y[1];
    z[1] = x[2] * y[0] - x[0] * y[2];
    z[2] = x[0] * y[1] - x[1] * y[0];
    for (i = 0; i < 3; i++) {
        m[i] = x[i];
        m[4 + i] = y[i];
        m[8 + i] = z[i];
    }
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
}

/* out[0] = sin(x), out[1] = cos(x), out[2] = out[3] = 0; the angle is first folded into -pi..pi. */
void flPS2SinCosFast(f32 *out, f32 x) {
    f32 x2, x4, p;
    s32 neg;

    if (x <= -3.1415927f || !(x < 3.1415927f)) {
        s32 n = (s32)(x * 0.31830987f) + (0.0f < x);
        x -= (f32)(n & ~1) * 3.1415927f;
    }
    neg = x < 0.0f;
    if (neg) {
        x = 1.5707964f + x;
    } else {
        x = 1.5707964f - x;
    }
    x2 = x * x;
    x4 = x2 * x2;
    p = x + x2 * (-0.16666651f * x) + x4 * (0.0083339f * x) + x2 * x4 * (-0.00019807f * x) + x4 * x4 * (0.0000026017f * x);
    out[2] = 0.0f;
    out[3] = 0.0f;
    out[1] = p;
    p = sqrtf(1.0f - p * p);
    out[0] = neg ? -p : p;
}
