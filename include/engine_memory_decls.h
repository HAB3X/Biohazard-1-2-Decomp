/* BOTH GAMES | include > engine_memory_decls.h */
#ifndef ENGINE_MEMORY_DECLS_H
#define ENGINE_MEMORY_DECLS_H

#include "common.h"
#include "system.h"

void flPS2_Mem_move16_16A(u128 *src, u128 *dst, s32 n);
void flPS2_Mem_move64(u128 *src, u128 *dst, s32 count);
void flReleaseFrame(u32 *mark);
u32 fmsAllocMemory(LinearHeap *heap, u32 size, s32 fromTop);
void flPS2_Clear_Mem16_16A(u128 *dst, s32 count); /* asm: clear 16-byte units */
s32 flPS2DmaTerminate(void);

#endif
