/* BOTH GAMES | include > gfxstate_decls.h */
#ifndef GFXSTATE_DECLS_H
#define GFXSTATE_DECLS_H

#include "common.h"
#include "scene.h"
#include "system.h"

extern u32 flSystemRenderState; /* render flags */
extern u32 flSystemRenderOperation; /* GS state flags */
extern u32 flTextureStage; /* cmd 4-7: four values */
extern u32 gMipmapK;
extern u32 flFogColor;
extern u32 gCurrentTexture;
extern Light flLIGHT[3]; /* the lights (cmd 0x5A-0x5C) */
s32 Gs_QueueTexFilter(s32 flags, s32 ctx);
extern s32 flHeight; /* screen height */
extern s32 flWidth; /* screen width */
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
extern u8 flPS2VIEWPROJ[], gProjViewportMatrix[], flACRVIEWPORT[];

#endif
