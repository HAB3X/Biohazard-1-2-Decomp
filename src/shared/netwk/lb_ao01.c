/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_ao01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lobby_f.h"
typedef struct MCELL { s32 size; u8 *ptr; struct MCELL *next; } MCELL;
extern MCELL BsMemCell[0x200];
extern u8 D_0070FFF0[];
extern u8 BsCommonTemp1[];
extern u8 BsCommonTemp2[0x1A000];
void *memmove(void *, const void *, unsigned int);

void BsMemAllocInitialize(void);

MCELL *_inet_mem_get_free_cell_005E83C0(void);

MCELL *_inet_mem_get_this_cell(u8 *p);

u8 *BsMemAlloc(u32 size);

void BsMemFree(u8 *p);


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
