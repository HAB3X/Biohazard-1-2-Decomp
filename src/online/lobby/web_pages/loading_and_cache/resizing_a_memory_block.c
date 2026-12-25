/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > loading and cache > resizing_a_memory_block.c */
/* NETWK.BIN: gives a block of the browser's heap (the memory the lobby's web browser hands out to itself) a new size.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ao01.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/lobby_f.h"
#include "open_source_newlib_decls.h"

typedef struct MCELL {
    s32 size;           /* 0x0 */
    u8 *ptr;            /* 0x4 */
    struct MCELL *next; /* 0x8 */
} MCELL;

MCELL *_inet_mem_get_this_cell(u8 *p);
u8 *BsMemAlloc(u32 size);
void BsMemFree(u8 *p);

/* BsMemRealloc: changes the size of a piece of memory the lobby's web page viewer is using.

   In: p, the piece (0: just get a new piece); size, the new size in bytes, rounded up to the next 16 (and 16 more
   when it already divides by 16). It gets a new piece, copies the old contents across (as much as fits) and gives
   the old piece back. Out: the new piece; 0 when p is not one of the viewer's pieces or no memory is left.
   Runs while the viewer fetches a page: HttpTaskInitialize hands it to Sony's web library, which calls it when a
   page it is reading needs more room. Name: from Monster Hunter 1's decomp (mh1-xbox).

   @bug (a fault in the original code): the old piece is given back before its contents are copied. The copy still works
   because nothing else takes the memory in between, so the player sees no fault. @bug: the size is rounded up before
   the test for size 0, so a size of 0 gets a 16-byte piece instead of giving p back. Only a size within 16 bytes of
   the largest number the size can hold (4 GB) wraps round to 0, and no caller asks for that much.

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH1 0x005E8590
u8 *BsMemRealloc(u8 *p, u32 size) {
    u8 *q;
    s32 old;
    MCELL *c;

    size = size + (0x10 - (size & 0xF));
    if (p == 0) {
        return BsMemAlloc(size);
    }
    if (size == 0) {
        BsMemFree(p);
        return 0;
    }
    c = _inet_mem_get_this_cell(p);
    if (c == 0) {
        return 0;
    }
    old = c->size;
    q = BsMemAlloc(size);
    if (q == 0) {
        return 0;
    }
    BsMemFree(p);
    if (old < size) {
        memmove(q, p, old);
    } else {
        memmove(q, p, size);
    }
    return q;
}
