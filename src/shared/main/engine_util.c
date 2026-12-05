/* Bitmap pixel offsets and 3-vector helpers.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/engine_util.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Bmp_GetPixels plBMPGetPixelAddressFromImage
#define Debug_Sprintf plReport
#define Vec_Cross2 plvecOuterProduct
#define Vec_Length2 plvecCalcLength
#define Vec_Normalize2 plvecNormalize

#include "mh2/common.h"
#include "mh2/motion.h"
#include "mh2/image.h"
#include "mh2/heap.h"
#include "mh2/engine_util.h"
#include "mh2/libgcc.h"
#include "mh2/libm.h"

/* The pixels of BMP file bmp (its header's offBits on from its start), or NULL with a
 * debug message when bmp has no BMP_SIGNATURE. The lobby calls it. */
extern char D_00223B70[];

f32 sqrtf(f32 x);

// src: MH2 0x002F8F00
// src: MH1 0x00192DD0
u8 *Bmp_GetPixels(u8 *bmp) {
    BmpFileHeader *header = (BmpFileHeader *)bmp;

    if (header->type != BMP_SIGNATURE) {
        Debug_Sprintf(D_00223B70 /* "This is not BMP image. @plCreateContextFromBMPImage" */);
        return NULL;
    }
    return bmp + (header->offBits[0] | (header->offBits[1] << 16));
}

/* |vec| (the length of a 3-vector). */
// src: MH2 0x002F9280
// src: MH1 0x00193150
f32 Vec_Length2(f32 *vec) {
    return sqrtf(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]);
}

/* Scales the 3-vector vec to unit length (as Vec_Normalize); a zero vector stays zero. */
// src: MH2 0x002F92B0
// src: MH1 0x00193180
void Vec_Normalize2(f32 *vec) {
    f32 len;

    len = Vec_Length2(vec);
    if (len == 0.0f) {
        vec[2] = 0.0f;
        vec[1] = 0.0f;
        vec[0] = 0.0f;
        return;
    }
    vec[0] /= len;
    vec[1] = vec[1] / len;
    vec[2] = vec[2] / len;
}

/* dst = lhs x rhs. */
// src: MH2 0x002F9350
// src: MH1 0x00193220
void Vec_Cross2(f32 *dst, f32 *lhs, f32 *rhs) {
    dst[0] = lhs[1] * rhs[2] - rhs[1] * lhs[2];
    dst[1] = lhs[2] * rhs[0] - rhs[2] * lhs[0];
    dst[2] = lhs[0] * rhs[1] - rhs[0] * lhs[1];
}
