/* BOTH GAMES | include > sprite2d_decls.h */
#ifndef SPRITE2D_DECLS_H
#define SPRITE2D_DECLS_H

#include "common.h"
#include "system.h"

s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
extern s32 flHeight;
extern s32 flWidth;
extern u16 gCurrentTexture; /* the current texture */
extern f32 gProjViewportMatrix[]; /* the third of the three matrices a 3D point goes through */
s16 flPS2ConvScreenX(s16 x);
f32 flPS2ConvScreenFX(f32 x);
f32 flPS2ConvScreenFY(f32 y);
f32 flPS2ConvScreenFZ(f32 z);

#endif
