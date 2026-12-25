/* BOTH GAMES | engine > maths > engine_util.c */
/* Capcom's small helpers for pictures and directions: where a BMP picture file's pixels start, a turn (rotation matrix)
   that faces a model along a direction, and plain-C length, normalise and cross product for vectors (the faster VU0
   versions are in engine_math.c). A vector here is a point or direction as three numbers (x, y, z); a matrix is a table
   of 16 numbers (4 rows of 4) that turns and moves a model; see docs/GLOSSARY.md. The names are Capcom's, from Monster
   Hunter's symbols (its file plvec_nm.c); the one marked as a guess in the symbol list is ours. The code was first
   written for Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/engine_util.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "capcom/motion_2.h"
#include "capcom/image.h"
#include "capcom/heap.h"
#include "capcom/engine_util.h"
#include "capcom/libgcc.h"
#include "capcom/libm.h"
#include "engine_util_decls.h"

/* Finds where the pixels start in a BMP picture file held in memory (its header's offBits, in bytes from the file's
   start), when the game makes a texture from a BMP (flCreateTextureFromBMP_mem). A file that does not start with "BM"
   (BMP_SIGNATURE) gets a debug message and NULL.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002F8F00
// src: MH1 0x00192DD0
u8 *plBMPGetPixelAddressFromImage(u8 *bmp) {
    BmpFileHeader *header = (BmpFileHeader *)bmp;

    if (header->type != BMP_SIGNATURE) {
        plReport(gNotBmpImageMessage);
        return NULL;
    }
    return bmp + (header->offBits[0] | (header->offBits[1] << 16));
}

/* Fills m with a turn that faces along dir, with up as the rough "up": row 0 is dir, row 1 up made square to dir, row 2
   the side direction, each of length 1. The last column becomes (0, 0, 0, 1); the move part (m[12] to m[14]) is left as
   it was. Its one caller is not in C yet (blend_six_face_matrix_banks_and_rebuild_basis_candidate).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void plmatMakeLookDir(f32 *m, const f32 *dir, const f32 *up) {
    f32 front[4];
    f32 newUp[4];
    f32 side[4];
    f32 dirCopy[4];
    f32 upCopy[4];

    dirCopy[0] = dir[0];
    dirCopy[1] = dir[1];
    dirCopy[2] = dir[2];
    upCopy[0] = up[0];
    upCopy[1] = up[1];
    upCopy[2] = up[2];
    /* Length 1 for both directions; side is square to front and up, and the new up square to side and front. */
    plvecNormalize(dirCopy);
    plvecNormalize(upCopy);
    front[0] = dirCopy[0];
    front[1] = dirCopy[1];
    front[2] = dirCopy[2];
    plvecOuterProduct(side, front, upCopy);
    plvecNormalize(side);
    plvecOuterProduct(newUp, side, front);
    /* The last column (0, 0, 0, 1), then the three rows. */
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
    m[0] = front[0];
    m[1] = front[1];
    m[2] = front[2];
    m[4] = newUp[0];
    m[5] = newUp[1];
    m[6] = newUp[2];
    m[8] = side[0];
    m[9] = side[1];
    m[10] = side[2];
}

/* The length of a 3-number vector (a direction or a point given as x, y and z: the square root of x*x + y*y + z*z), in
   plain C. Used by plvecNormalize, when plmatMakeLookDir builds a facing.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002F9280
// src: MH1 0x00193150
f32 plvecCalcLength(f32 *vec) {
    return sqrtf(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]);
}

/* Scales the vector vec to length 1, keeping its direction; a zero vector stays zero. Used when plmatMakeLookDir builds
   a facing along a direction.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002F92B0
// src: MH1 0x00193180
void plvecNormalize(f32 *vec) {
    f32 length = plvecCalcLength(vec);

    if (length == 0.0f) {
        vec[2] = 0.0f;
        vec[1] = 0.0f;
        vec[0] = 0.0f;
        return;
    }
    vec[0] /= length;
    vec[1] = vec[1] / length;
    vec[2] = vec[2] / length;
}

/* dst = the cross product lhs x rhs: a direction square to both, used to build a turn's side and up directions.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002F9350
// src: MH1 0x00193220
void plvecOuterProduct(f32 *dst, f32 *lhs, f32 *rhs) {
    dst[0] = lhs[1] * rhs[2] - rhs[1] * lhs[2];
    dst[1] = lhs[2] * rhs[0] - rhs[2] * lhs[0];
    dst[2] = lhs[0] * rhs[1] - rhs[0] * lhs[1];
}
