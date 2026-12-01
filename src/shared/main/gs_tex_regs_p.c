// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/gs_tex_regs.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Gs_DepthToZ flPS2ConvScreenFZ
#define Gs_ScreenX flPS2ConvScreenX
#define Gs_ScreenXf flPS2ConvScreenFX

#include "mh2/common.h"
#include "mh2/syswork.h"
#include "mh2/dma.h"
#include "mh2/texture.h"
#include "mh2/render_state.h"
#include "mh2/hw_regs.h"
#include "mh2/prim.h"
#include "mh2/gs_tex_regs.h"

#pragma optimization_level 4

extern s32 gSysFrameMode;
extern f32 gSysZMax;
extern s32 gSysScrollX;
extern s32 gSysScrollY;
extern s32 gRenderFlags;
extern u32 gGsStateTextures[];

#define gGsTexLodK (gGsStateTextures[RS_TEXTURE_2 - RS_TEXTURE])
extern u32 gGsTexLodL;
extern u8 gTexRegPacket[];
extern u64 gTexRegTexa;
extern u64 gTexRegTex1;
extern u64 gTexRegTex0;
extern u64 gTexRegClamp;
extern u64 gTexRegMiptbp1;
extern u64 gTexRegMiptbp2;
s32 Gs_BuildTexRegs(u32 handle, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2,
                  u32 flags);

#define TEXA_TA0_FULL 0x80
#define TEXA_TA1_FULL ((u64)128 << 32)
#define TEX0_TCC_RGBA ((u64)1 << 34)
#define TEX0_CLD_LOAD ((u64)2 << 61)
#define CLAMP_REGION 2                  /* WMS and WMT: REGION_CLAMP */
#define MIP_LEVELS_MAX 6                /* the levels after the first that MIPTBP1/2 hold */

s32 Gs_SetTexture(s32 handle);

s32 Gs_BuildTexRegs(u32 handle, u64 *texAlphaReg, u64 *texLodReg, u64 *texBaseReg, u64 *clampReg, u64 *mipBaseLow, u64 *mipBaseHigh, u32 flags);


/* Screen x to GS x: subtracts the scroll (gSysScrollX). */
// src: MH2 0x00186B20
// src: MH1 0x00179BC0
s16 Gs_ScreenX(s16 x) {
    x -= gSysScrollX;
    return x;
}

s16 Gs_ScreenY(s16 y);


/* Gs_ScreenX for a float. */
// src: MH2 0x00186B80
// src: MH1 0x00179C20
f32 Gs_ScreenXf(f32 x) {
    x -= gSysScrollX;
    return x;
}

f32 Gs_ScreenYf(f32 y);


/*
 * Depth z in -1..1 to a GS Z value: (1 - z) / 2 times gSysZMax, so 1 maps
 * to 0 and -1 to gSysZMax.
 */
// src: MH2 0x00186BE0
// src: MH1 0x00179C80
f32 Gs_DepthToZ(f32 z) {
    z -= 1.0f;
    z *= -0.5f;
    z *= gSysZMax;
    return z;
}

u32 Gs_ColorToGs(u32 color, s32 alphaOnly);

extern u8 gTexRegPacket[32];
#pragma explicit_zero_data on
extern u64 gTexRegTexa;
#pragma explicit_zero_data reset
extern u64 gTexRegTexaAddr[1];
#pragma explicit_zero_data on
extern u64 gTexRegTex1;
#pragma explicit_zero_data reset
extern u64 gTexRegTex1Addr[1];
#pragma explicit_zero_data on
extern u64 gTexRegTex0;
#pragma explicit_zero_data reset
extern u64 gTexRegTex0Addr[1];
#pragma explicit_zero_data on
extern u64 gTexRegClamp;
#pragma explicit_zero_data reset
extern u64 gTexRegClampAddr[1];
#pragma explicit_zero_data on
extern u64 gTexRegMiptbp1;
#pragma explicit_zero_data reset
extern u64 gTexRegMiptbp1Addr[1];
#pragma explicit_zero_data on
extern u64 gTexRegMiptbp2;
#pragma explicit_zero_data reset
extern u64 gTexRegMiptbp2Addr[1];
