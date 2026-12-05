/* Byte copy.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/mem_util.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Mem_Copy flMemcpy

#include "mh2/common.h"
#include "mh2/syswork.h"
#include "mh2/heap.h"
#include "mh2/mem_util.h"
#include "mh2/model.h"

/* Copies n bytes.
 * match: the empty `if` on each byte read keeps the source pointer's old value in a register of its own before
 * every step (`move a3, a1; lb t1, 0(a3); addiu a1, a3, 1`), as in Heap_Move; a plain copy loop doesn't. */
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
