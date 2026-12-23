/* BOTH GAMES | include > mesh_packets_decls.h */
#ifndef MESH_PACKETS_DECLS_H
#define MESH_PACKETS_DECLS_H

#include "common.h"
#include "capcom/model_2.h"
#include "system.h"

extern s32 flClayNum;
extern u32 flSystemRenderState;
extern s32 gVu1ProgLayouts[][2]; /* {bytes per vertex, VTX_ bits} */
extern s32 gVu1GifInfos[][3]; /* {GS PRIM, GIF REGS, registers per vertex} */
extern f32 flPS2FrameTexScaleY;
extern f32 flPS2FrameTexScaleX;
extern char gMeshSizeMismatchMsg[];
void flPS2GetMLCLAY(ModelEntry *entry, MeshDesc *mesh);
s32 flPS2CreateClay(ModelEntry *entry, MeshDesc *mesh);
s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
s32 Gs_BuildTexRegisters(u32 h, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2, u32 flags);

#endif
