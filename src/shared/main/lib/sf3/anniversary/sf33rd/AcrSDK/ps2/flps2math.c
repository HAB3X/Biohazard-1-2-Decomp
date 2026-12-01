// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/sf33rd/AcrSDK/ps2/flps2math.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sf3/sf33rd/AcrSDK/ps2/flps2math.h"
#include "sf3/common.h"
#include "sf3/sf33rd/AcrSDK/ps2/flps2render.h"
#include "sf3/sf33rd/AcrSDK/ps2/foundaps2.h"
#include "sf3/structs.h"

void flmatCopy(MTX* dst, const MTX* src);
void flPS2MakeClipViewport(s32 /* unused */, s32 /* unused */, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz);
void flmatInit(MTX* lpmat);

void flPS2MakeClipProjection(MTX* lppro);

void flmatrMakeViewport(s32 mdst, s32 dwx, s32 dwy, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz);


// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2math.c flmatMakeViewport
/* flmatMakeViewport: built from src/shared/main/projection.c */


// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2math.c flPS2MakeClipViewport
void flPS2MakeClipViewport(s32  , s32  , s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz) {
    f32 width = dwWidth / 2;
    f32 height = dwHeight / 2;

    flmatInit(&flPS2VIEWPORT);
    flPS2VIEWPORT.f[0] = width;
    flPS2VIEWPORT.f[5] = -height;
    flPS2VIEWPORT.f[0xA] = dvMaxz - dvMinz;
    flPS2VIEWPORT.f[0xF] = 1.0f;
    flPS2VIEWPORT.f[0xA] *= 0.5f * -flPs2State.ZBuffMax;
    flPS2VIEWPORT.f[0xC] = flViewportCX;
    flPS2VIEWPORT.f[0xD] = flViewportCY;
    flPS2VIEWPORT.f[0xE] = 0.5f * flPs2State.ZBuffMax;
}

void flmatInit(MTX* lpmat);

void flmatMul(MTX* lpdst, const MTX* lpsrc1, const MTX* lpsrc2);

void flmatCopy(MTX* dst, const MTX* src);

void flvecNormalize(Vec3* lpvec);
