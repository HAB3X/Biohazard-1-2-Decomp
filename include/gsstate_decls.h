/* BOTH GAMES | include > gsstate_decls.h */
#ifndef GSSTATE_DECLS_H
#define GSSTATE_DECLS_H

#include "common.h"
#include "system.h"

s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
extern s32 gMipmapK; /* mipmap K (cmd 6) */
extern s32 flSystemRenderOperation;

#endif
