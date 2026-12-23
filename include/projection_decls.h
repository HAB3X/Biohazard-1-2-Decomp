/* BOTH GAMES | include > projection_decls.h */
#ifndef PROJECTION_DECLS_H
#define PROJECTION_DECLS_H

#include "common.h"

extern f32 flViewportLY;
extern f32 flViewportLX;
extern f32 flViewportDH;
extern f32 flViewportDW;
extern Mat44 flPS2VIEWPROJ;
extern Mat44 gProjViewportMatrix;
extern Mat44 flACRVIEWPORT;
extern f32 flViewportCY;
extern f32 flViewportCX;
extern f32 flViewportDY;
extern f32 flViewportDX;
extern s32 flHeight; /* frame buffer height */
extern s32 flWidth; /* frame buffer width */
s32 flPS2SendRenderState_SCISSOR(s32 dx, s32 dy, s32 dw, s32 dh, u32 context);

#endif
