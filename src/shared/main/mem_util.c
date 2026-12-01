/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/mem_util.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Mem_GetAddr flPS2GetSystemBuffAdrs
#define Mem_Free flPS2ReleaseSystemMemory
#define Mem_Copy flMemcpy

#include "mh2/common.h"
#include "mh2/syswork.h"
#include "mh2/heap.h"
#include "mh2/mem_util.h"
#include "mh2/model.h"

extern u8 gSysHeap[];
extern s32 gFlipCountdown;

void Mem_Fill(void *dst, u8 value, s32 n);


/*
 * Byte copy. The empty `if` on each byte read keeps the source pointer's
 * old value in a register of its own before every step (`move a3, a1; lb
 * t1, 0(a3); addiu a1, a3, 1`), as in Heap_Move.
 */
// src: MH2 0x0017FEB0
// src: MH1-SYM 0x0016F680
void Mem_Copy(void *dst, void *src, s32 n) {
    s32 i;
    s8 *dstCursor = dst;
    s8 *srcCursor = src;
    s8 value;

    for (i = 0; i < n; i++) {
        if (value = *srcCursor++) {
        }
        *dstCursor++ = value;
    }
}

void *SysHeap_Alloc(u32 size);

s32 SysHeap_GetMark(void *mark);

void SysHeap_Release(void *mark);

void *SysHeap_AllocTop(u32 size);

void *Mem_Alloc(u32 size, s32 flag);

void Mem_Free(void *handle);

void *Mem_GetAddr(void *handle);

void Mem_Compact(void);

