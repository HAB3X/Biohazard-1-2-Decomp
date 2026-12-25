/* BOTH GAMES | engine > drawing > projection.c */
/* The projection: how the 3D world becomes the flat picture on screen. A matrix is a 4 by 4 table of numbers that
   moves, turns, scales or squashes points; multiplying two puts one change after the other. The projection matrix makes
   far things smaller (perspective: the field of view is the angle the camera sees, the aspect ratio the screen's width
   over its height); the viewport matrix places the result in an area of the screen. The scratchpad (a small, fast
   memory at 0x70000000) holds the renderer's matrix slots from 0x70003700. The graphics chip (the GS) draws in a
   4096-pixel-wide area with the screen in its middle (2048 is its centre). Also small matrix helpers. Places are in
   pixels, angles in radians.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "ps2mem.h"
#include "system.h"
#include "vu0.h"
#include "engine_decls.h"
#include "engine_drawing_types.h"
#include "projection_decls.h"

/* Builds a perspective matrix (the table of numbers that makes far things look smaller, as a camera lens does): fov is
   the field of view, how wide the camera sees, in radians (a full turn is about 6.28); aspect the screen's width over
   its height; a the far distance and b the near distance (in game units) the picture keeps. The callers pass the far
   one first (Camera_SendToRenderer: the camera's far, then near; Camera_SetFixedView: 50000, then 1.0). The game calls
   it when the camera's view is set up. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00171660
void flmatMakeProjection(void *lpmat, f32 a, f32 b, f32 fov, f32 aspect) {
    Mat44 *m = lpmat;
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

/* flPS2MakeClipProjection: flPS2 stands for Capcom's PS2 hardware code. Makes the clip copy of a projection
   (flPS2CLIPPROJ): the same lens matrix scaled to the screen's area, which the drawing uses to cut away what lies off
   screen. Runs whenever the lens or the screen area is set (flmatrMakeProjection, flmatrMakeViewport). Name: from
   Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00171730
void flPS2MakeClipProjection(void *m) {
    flmatCopy(&flPS2CLIPPROJ, m);
    flPS2CLIPPROJ.m[0][0] = 2.0f * flPS2CLIPPROJ.m[0][0] / (flViewportLX / (0.5f * flViewportDW));
    flPS2CLIPPROJ.m[1][1] = 2.0f * flPS2CLIPPROJ.m[1][1] / (flViewportLY / (0.5f * flViewportDH));
}

/* Builds the projection (the lens matrix) in one of the matrix slots kept in the scratchpad (the console's small fast
   memory: 32 slots start at 0x70003700, and slot 0x20 at 0x70003F00 holds the projection, 0x21 at 0x70003F40 the
   camera's view, 0x22 at 0x70003F80 the viewport), with its clip copy. Then it makes the two combined matrices the
   renderer uses (projection times viewport, twice: flPS2VIEWPROJ and gProjViewportMatrix). The game calls it when the
   camera's view is set up. Name: from Auto Modellista's names (another Capcom game with the same library;
   map/names-automodellista.csv).
   Games: Both games.
   Versions: Japanese. */
void flmatrMakeProjection(s32 slot, f32 a, f32 b, f32 fov, f32 aspect) {
    Mat44 *m = &((Mat44 *)PS2_SPR(0x70003700))[slot];

    flmatMakeProjection(m, a, b, fov, aspect);
    flPS2MakeClipProjection(m);
    flmatMul(&flPS2VIEWPROJ, PS2_SPR(0x70003F00), PS2_SPR(0x70003F80));
    flmatMul(&gProjViewportMatrix, PS2_SPR(0x70003F00), &flACRVIEWPORT);
}

/* Builds the viewport matrix m: the table of numbers that turns the lens's -1 to 1 range into places on the screen. It
   puts the picture in the screen area x, y, w, h (in screen dots) with depths zn to zf, and keeps the same area in the
   viewport's shared notes (flViewportCX and the rest), the clip viewport and flACRVIEWPORT. When the screen draws one
   field (every other line) at a time, y and h are halved for the chip. Name: from Street Fighter III's decomp, the same
   library (both games build this one; the Street Fighter donor's copy that File 2 once held was never linked, so it is
   gone).

   match: m is used as it comes in, as the original does, so the code builds the same bytes.

   Games: Both games.
   Versions: Japanese. */
void flmatMakeViewport(void *m, s32 x, s32 y, s32 w, s32 h, f32 zn, f32 zf) {
    s32 hw = w / 2;
    f32 fw;
    f32 fh;
    f32 dz;
    f32 fx;
    f32 fy;

    fw = hw;
    fh = h / 2;
    /* The viewport in screen pixels: half the width and height, depth from zn to zf, centred on the area. */
    flmatInit(&flACRVIEWPORT);
    flACRVIEWPORT.m[0][0] = fw;
    flACRVIEWPORT.m[1][1] = -fh;
    flACRVIEWPORT.m[3][2] = zn;
    dz = zf - zn;
    flACRVIEWPORT.m[3][3] = 1.0f;
    flACRVIEWPORT.m[2][2] = dz;
    flACRVIEWPORT.m[3][0] = (f32)x + fw;
    flACRVIEWPORT.m[3][1] = (f32)y + fh;
    /* For the chip: halve the height for one field, scale depth to its range (zMax) and move to the middle of its
       drawing space, which is 4096 dots each way: its centre is at 2048, so the screen's centre goes there. */
    if (flPs2State.field == 0) {
        y /= 2;
        h /= 2;
    }
    fw = hw;
    fh = h / 2;
    flmatInit(m);
    fx = x;
    fy = y;
    ((Mat44 *)m)->m[0][0] = fw;
    ((Mat44 *)m)->m[1][1] = -fh;
    ((Mat44 *)m)->m[2][2] = dz;
    ((Mat44 *)m)->m[3][0] = fx + fw;
    ((Mat44 *)m)->m[3][1] = fy + fh;
    ((Mat44 *)m)->m[3][3] = 1.0f;
    ((Mat44 *)m)->m[2][2] *= 0.5f * -flPs2State.zMax;
    ((Mat44 *)m)->m[3][0] += 2048 - (flWidth >> 1);
    ((Mat44 *)m)->m[3][1] += 2048 - (flHeight >> 1);
    ((Mat44 *)m)->m[3][2] = 0.5f * flPs2State.zMax;
    /* Keep the area and, for the clip, how far its centre may reach in each direction inside the chip's 4096-dot
       drawing space (LX across, LY down: 2048 less the centre's distance from 2048). */
    flViewportCX = ((Mat44 *)m)->m[3][0];
    flViewportCY = ((Mat44 *)m)->m[3][1];
    flViewportDX = fx;
    flViewportDY = fy;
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

/* Builds the viewport in one of the scratchpad's matrix slots (32 slots from 0x70003700; slot 0x20 at 0x70003F00 is the
   projection, 0x22 at 0x70003F80 the viewport), the combined matrices, and the graphics chip's clip box (scissor: the
   box outside which nothing is drawn) for the area, halved in height when the screen draws one field at a time. Name:
   from Auto Modellista's names (another Capcom game with the same library; map/names-automodellista.csv). Called when
   the drawing state is set for a frame (Render_ApplyState).
   Games: Both games.
   Versions: Japanese. */
void flmatrMakeViewport(s32 slot, s32 x, s32 y, s32 w, s32 h, f32 zn, f32 zf) {
    flmatMakeViewport(&((Mat44 *)PS2_SPR(0x70003700))[slot], x, y, w, h, zn, zf);
    flPS2MakeClipProjection(PS2_SPR(0x70003F00));
    flmatMul(&flPS2VIEWPROJ, PS2_SPR(0x70003F00), PS2_SPR(0x70003F80));
    flmatMul(&gProjViewportMatrix, PS2_SPR(0x70003F00), &flACRVIEWPORT);
    if (flPs2State.field == 0) {
        y /= 2;
        h /= 2;
    }
    flPS2SendRenderState_SCISSOR(x, y, w, h, 2);
}

/* Undoes a matrix that only turns and moves (no scale), in place: the turn backwards, then the move backwards. Name:
   worked out from what it does.
   Called when the camera's view matrix is built (build_view_matrix) and when the shadow list is cleared.
   Games: Both games.
   Versions: Japanese. */
void Mat_InvertRigid(Mat44 *m) {
    Vec3 t;

    t.x = -m->m[3][0];
    t.y = -m->m[3][1];
    t.z = -m->m[3][2];
    flmatTranspose33(m);
    flvecApplyMat33(m->m[3], &t, m);
}

/* Moves a matrix by (x, y, z) game units. Name: worked out from what it does.
   The game uses it to place effects and the parts of a model.
   Games: Both games.
   Versions: Japanese. */
void add_matrix_translation_xyz(Mat44 *m, f32 x, f32 y, f32 z) {
    m->m[3][0] += x;
    m->m[3][1] += y;
    m->m[3][2] += z;
}

/* Moves a matrix by the vector v (x, y, z). Name: from Monster Hunter 1's decomp (mh1-xbox).
   The game uses it when it draws effects and room parts.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00171EA0
void flmatAddTrans2(void *lpmat, const void *trans) {
    Mat44 *m = lpmat;
    const f32 *v = trans;

    m->m[3][0] += v[0];
    m->m[3][1] += v[1];
    m->m[3][2] += v[2];
}

/* Sets a matrix's move part (its translation row) to (x, y, z). Name: from Monster Hunter 1's decomp (mh1-xbox).
   The game uses it to put an effect or a curve at its place.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00171E90
void flmatSetTrans(void *lpmat, f32 x, f32 y, f32 z) {
    f32 *m = lpmat;

    m[12] = x;
    m[13] = y;
    m[14] = z;
}

/* Gives a matrix's move part (its translation row). Name: from Monster Hunter 1's decomp (mh1-xbox).
   The game uses it to read where a bone or hand is, for example to put an item in a character's hand.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00171EE0
void flmatGetTrans(void *trans, const void *lpmat) {
    f32 *out = trans;
    const Mat44 *m = lpmat;

    out[0] = m->m[3][0];
    out[1] = m->m[3][1];
    out[2] = m->m[3][2];
}

/* Copies a matrix's 3 by 3 turn-and-scale part. Name: from the game's symbols (Monster Hunter 1's symbol table, the
   same library).
   The game uses it when an effect starts at an item (Item_SpawnPickUpEffect) or a motion event.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00172CE0
void flmatCopy33(void *lpdst, const void *lpsrc) {
    Mat44 *dst = lpdst;
    const Mat44 *src = lpsrc;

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

/* The three axis words of a vector, for copying into aligned stack quadwords. */

/* clang-format off */
/* Builds a matrix whose axes are at right angles and of length 1 (an orthonormal basis), from two directions: row 0 (x)
   is a, made length 1; row 2 (z) is at right angles to both a and b, and row 1 (y) completes it. Written in the
   instructions of VU0 (the vector unit: the console's maths helper that works on four numbers at once). Name: worked
   out from what it does.

   match: written as machine instructions; C cannot write VU0's instructions, nor the four separate stores of the
   last column as the original makes them.

   The game uses it in the leg and arm bending (the two-bone solver) and pose blending.
   Games: Both games.
   Versions: Japanese. */
void Mat_MakeBasisXAxisXY(void *lpmat, const void *a, const void *b) {
    register void *m = lpmat;
    f32 x[4];
    f32 y[4];
    register f32 *px = x;
    register f32 *py = y;

    *(BasisAxis *)px = *(const BasisAxis *)a;
    *(BasisAxis *)py = *(const BasisAxis *)b;
    asm {
        .set noreorder
        /* Load the two directions into the vector unit (VU0, the console's maths helper that works on four numbers at
           once). */
        lqc2 vf4, 0x0(px)
        lqc2 vf5, 0x0(py)
        /* Make each direction one unit long: times one over the square root of its length squared (vrsqrt asks for it;
           vwaitq waits for the answer). */
        vmul.xyz vf10, vf4, vf4
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        vmul.xyz vf10, vf5, vf5
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf5, vf5, Q
        /* The cross product: a third direction at right angles to both, made one unit long. A second cross product then
           rebuilds the other direction at right angles to these two. */
        vopmula.xyz ACC, vf4, vf5
        vopmsub.xyz vf6, vf5, vf4
        vmul.xyz vf8, vf6, vf6
        vaddy.x vf8, vf8, vf8y
        vaddz.x vf8, vf8, vf8z
        vrsqrt Q, vf0w, vf8x
        vwaitq
        vmulq.xyz vf6, vf6, Q
        vopmula.xyz ACC, vf6, vf4
        vopmsub.xyz vf5, vf4, vf6
        /* Store the three rows. */
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
        /* The fourth number of each row: 0, 0, 0, and 1 in the last row (0x3F80 is the top half of 1.0), so the matrix
           moves nothing. */
        mtc1 zero, f3
        lui v1, 0x3F80
        mtc1 zero, f2
        mtc1 zero, f1
        swc1 f3, 0xC(m)
        swc1 f2, 0x1C(m)
        mtc1 v1, f0
        nop
        swc1 f1, 0x2C(m)
        swc1 f0, 0x3C(m)
    }
}

/* As Mat_MakeBasisXAxisXY, but row 0 (the matrix's first line of four numbers, its x direction) is a and row 1 (y) is
   at right angles to b and a; row 2 (z) completes it. Name: worked out from what it does.

   match: written as machine instructions; C cannot write VU0's instructions, nor the four separate stores of the
   last column as the original makes them.

   Called by the two-bone leg and arm solver.
   Games: Both games.
   Versions: Japanese. */
void Mat_BuildBasisXZ(void *lpmat, const void *a, const void *b) {
    register void *m = lpmat;
    f32 x[4];
    f32 y[4];
    register f32 *px = x;
    register f32 *py = y;

    *(BasisAxis *)px = *(const BasisAxis *)a;
    *(BasisAxis *)py = *(const BasisAxis *)b;
    asm {
        .set noreorder
        /* Load the two directions into the vector unit (VU0, the console's maths helper that works on four numbers at
           once). */
        lqc2 vf4, 0x0(px)
        lqc2 vf5, 0x0(py)
        /* Make each direction one unit long: times one over the square root of its length squared (vrsqrt asks for it;
           vwaitq waits for the answer). */
        vmul.xyz vf10, vf4, vf4
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        vmul.xyz vf10, vf5, vf5
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf5, vf5, Q
        /* The cross product: a third direction at right angles to both, made one unit long. A second cross product then
           rebuilds the other direction at right angles to these two. */
        vopmula.xyz ACC, vf5, vf4
        vopmsub.xyz vf5, vf4, vf5
        vmul.xyz vf8, vf5, vf5
        vaddy.x vf8, vf8, vf8y
        vaddz.x vf8, vf8, vf8z
        vrsqrt Q, vf0w, vf8x
        vwaitq
        vmulq.xyz vf5, vf5, Q
        vopmula.xyz ACC, vf4, vf5
        vopmsub.xyz vf6, vf5, vf4
        /* Store the three rows. */
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
        /* The fourth number of each row: 0, 0, 0, and 1 in the last row (0x3F80 is the top half of 1.0), so the matrix
           moves nothing. */
        mtc1 zero, f3
        lui v1, 0x3F80
        mtc1 zero, f2
        mtc1 zero, f1
        swc1 f3, 0xC(m)
        swc1 f2, 0x1C(m)
        mtc1 v1, f0
        nop
        swc1 f1, 0x2C(m)
        swc1 f0, 0x3C(m)
    }
}

/* As Mat_MakeBasisXAxisXY, but row 1 (y) is a and row 0 is at right angles to a and b; row 2 completes it. Name: worked
   out from what it does.

   match: written as machine instructions; C cannot write VU0's instructions, nor the four separate stores of the
   last column as the original makes them.

   The game uses it to tilt a character to the slope of the floor (Char_TiltToGround).
   Games: Both games.
   Versions: Japanese. */
void Mat_MakeBasisYAxisYZ(void *lpmat, const void *a, const void *b) {
    register void *m = lpmat;
    f32 x[4];
    f32 y[4];
    register f32 *px = x;
    register f32 *py = y;

    *(BasisAxis *)px = *(const BasisAxis *)a;
    *(BasisAxis *)py = *(const BasisAxis *)b;
    asm {
        .set noreorder
        /* Load the two directions into the vector unit (VU0, the console's maths helper that works on four numbers at
           once). */
        lqc2 vf4, 0x0(py)
        lqc2 vf5, 0x0(px)
        /* Make each direction one unit long: times one over the square root of its length squared (vrsqrt asks for it;
           vwaitq waits for the answer). */
        vmul.xyz vf10, vf4, vf4
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        vmul.xyz vf10, vf5, vf5
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf5, vf5, Q
        /* The cross product: a third direction at right angles to both, made one unit long. A second cross product then
           rebuilds the other direction at right angles to these two. */
        vopmula.xyz ACC, vf5, vf4
        vopmsub.xyz vf4, vf4, vf5
        vmul.xyz vf8, vf4, vf4
        vaddy.x vf8, vf8, vf8y
        vaddz.x vf8, vf8, vf8z
        vrsqrt Q, vf0w, vf8x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        vopmula.xyz ACC, vf4, vf5
        vopmsub.xyz vf6, vf5, vf4
        /* Store the three rows. */
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
        /* The fourth number of each row: 0, 0, 0, and 1 in the last row (0x3F80 is the top half of 1.0), so the matrix
           moves nothing. */
        mtc1 zero, f3
        lui v1, 0x3F80
        mtc1 zero, f2
        mtc1 zero, f1
        swc1 f3, 0xC(m)
        swc1 f2, 0x1C(m)
        mtc1 v1, f0
        nop
        swc1 f1, 0x2C(m)
        swc1 f0, 0x3C(m)
    }
}

/* As Mat_MakeBasisXAxisXY, but row 2 (z) is dir and row 0 is at right angles to up and dir; row 1 completes it (a
   matrix that looks along dir with up kept up). Name: worked out from what it does.

   match: written as machine instructions; C cannot write VU0's instructions, nor the four separate stores of the
   last column as the original makes them.

   The game uses it to build the camera's view and to turn effects to face the camera.
   Games: Both games.
   Versions: Japanese. */
void Mat_MakeBasisZAxisZY(void *lpmat, const void *dir, const void *up) {
    register void *m = lpmat;
    f32 x[4];
    f32 y[4];
    register f32 *px = x;
    register f32 *py = y;

    *(BasisAxis *)px = *(const BasisAxis *)dir;
    *(BasisAxis *)py = *(const BasisAxis *)up;
    asm {
        .set noreorder
        /* Load the two directions into the vector unit (VU0, the console's maths helper that works on four numbers at
           once). */
        lqc2 vf4, 0x0(py)
        lqc2 vf6, 0x0(px)
        /* Make each direction one unit long: times one over the square root of its length squared (vrsqrt asks for it;
           vwaitq waits for the answer). */
        vmul.xyz vf10, vf4, vf4
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        vmul.xyz vf10, vf6, vf6
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf6, vf6, Q
        /* The cross product: a third direction at right angles to both, made one unit long. A second cross product then
           rebuilds the other direction at right angles to these two. */
        vopmula.xyz ACC, vf4, vf6
        vopmsub.xyz vf4, vf6, vf4
        vmul.xyz vf8, vf4, vf4
        vaddy.x vf8, vf8, vf8y
        vaddz.x vf8, vf8, vf8z
        vrsqrt Q, vf0w, vf8x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        vopmula.xyz ACC, vf6, vf4
        vopmsub.xyz vf5, vf4, vf6
        /* Store the three rows. */
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
        /* The fourth number of each row: 0, 0, 0, and 1 in the last row (0x3F80 is the top half of 1.0), so the matrix
           moves nothing. */
        mtc1 zero, f3
        lui v1, 0x3F80
        mtc1 zero, f2
        mtc1 zero, f1
        swc1 f3, 0xC(m)
        swc1 f2, 0x1C(m)
        mtc1 v1, f0
        nop
        swc1 f1, 0x2C(m)
        swc1 f0, 0x3C(m)
    }
}
/* clang-format on */

/* clang-format off */
/* Multiplies every number of the 4 by 4 matrix m by s, with the VU0 vector unit. Name: worked out from what it does.

   match: written as machine instructions: the C compiler cannot write VU0's instructions (VU0, the vector unit: the
   console's maths helper that works on four numbers at once).

   The game uses it when it shows an item's model in the item screen (setup_item_preview_model).
   Games: Both games.
   Versions: Japanese. */
asm void Mat_ScaleAll(void *m, f32 s) {
    .set noreorder
    /* Hand s to the vector unit (VU0, the console's maths helper that works on four numbers at once) and load the
       rows. */
    mfc1 a2, f12
    lqc2 vf4, 0x0(a0)
    lqc2 vf5, 0x10(a0)
    lqc2 vf6, 0x20(a0)
    qmtc2.ni a2, vf20
    lqc2 vf7, 0x30(a0)
    vnop
    vnop
    /* Each row times s. */
    vmulx.xyzw vf4, vf4, vf20x
    vmulx.xyzw vf5, vf5, vf20x
    vmulx.xyzw vf6, vf6, vf20x
    vmulx.xyzw vf7, vf7, vf20x
    /* Store the rows back in m. */
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    sqc2 vf6, 0x20(a0)
    jr ra
    sqc2 vf7, 0x30(a0)
}
/* clang-format on */

/* clang-format off */
/* flmatScale33: flmat stands for matrix maths.
   Multiplies the 3 by 3 part of m by s, with the VU0 vector unit. Name: from Auto Modellista's names (another Capcom
   game with the same library; map/names-automodellista.csv).

   match: written as machine instructions: the C compiler cannot write VU0's instructions (VU0, the vector unit: the
   console's maths helper that works on four numbers at once).

   The game uses it to size models and effects.
   Games: Both games.
   Versions: Japanese. */
asm void flmatScale33(void *m, f32 s) {
    .set noreorder
    /* Hand s to the vector unit (VU0, the console's maths helper that works on four numbers at once) and load the
       rows. */
    mfc1 a2, f12
    lqc2 vf4, 0x0(a0)
    lqc2 vf5, 0x10(a0)
    lqc2 vf6, 0x20(a0)
    qmtc2.ni a2, vf20
    /* Each row times s. */
    vmulx.xyz vf4, vf4, vf20x
    vmulx.xyz vf5, vf5, vf20x
    vmulx.xyz vf6, vf6, vf20x
    /* Store the rows back in m. */
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    jr ra
    sqc2 vf6, 0x20(a0)
}
/* clang-format on */

/* Scales a matrix by (x, y, z). Name: from Monster Hunter 1's decomp (mh1-xbox).
   The game uses it to size a character's blob shadow and effects, and while a licker pounces.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00171E50
void flmatScaleFactor33(void *m, f32 x, f32 y, f32 z) {
    Mat44 s;

    flmatMakeScale33(&s, x, y, z);
    flmatMul33_2(m, &s);
}

/* Works out where the point v appears on screen: through the thing's own place (matrix slot 0 in the scratchpad, at
   0x70003700: the matrix that puts the thing's points in the world), then the camera's world-to-view matrix (slot 0x21,
   0x70003F40, where Render_ApplyState puts RS_VIEW_MTX), then the projection-viewport matrix. Name: from Auto
   Modellista's names (another Capcom game with the same library; map/names-automodellista.csv). The game uses it to
   tell whether a point is on screen and where a sound should come from (left or right).
   Games: Both games.
   Versions: Japanese. */
void flvecrRotTransPers(void *out, const void *v) {
    Mat44 m;

    flmatMul(&m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40));
    flmatMul2(&m, &gProjViewportMatrix);
    flvecApplyMatTrans(out, v, &m);
}

/* Copies scratchpad matrix slot n to dst. Name: worked out from what it does.
   Called by the debug drawing of a model's axes.
   Games: Both games.
   Versions: Japanese. */
void Mat_CopySlot(Mat44 *dst, s32 n) {
    *dst = ((Mat44 *)PS2_SPR(0x70003700))[n];
}
