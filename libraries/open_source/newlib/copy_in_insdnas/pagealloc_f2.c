// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* FILE 2 ONLY | libraries > open source > newlib > copy in insdnas > pagealloc_f2.c */
/* INSDNAS.BIN (File 2): the page allocator under the installer's heap.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "http/types_5.h"

#define NULL 0

typedef struct PageSpan {
    struct PageSpan *next; /* 0x00 */
    struct PageSpan *prev; /* 0x04 */
    u32 addr;              /* 0x08 */
    s32 unkC;              /* 0x0C */
    u32 pages;             /* 0x10 */
} PageSpan;

extern u32 D_006E0A84;      /* end of the arena */
extern u32 D_006E0A88;      /* top of the used part */
extern s32 D_006E0A8C;      /* bytes in a page */
extern s32 D_006E0A90;      /* log2 of a page */
extern u32 D_006E0A94;      /* a page less one */
extern s32 D_006E0AA0;
extern u32 D_006E0AA4;
extern s32 D_006E0AA8;
extern u32 *D_006E0AAC;     /* one state word per page */
extern u32 D_006E0AB0;      /* pages the state table covers */
extern PageSpan *D_006E0AB8; /* free spans */
extern s32 D_006E0AE4;      /* fill new pages */
extern PageSpan *D_006E0AE8;
extern s32 D_006E0AFC;      /* bytes allocated */
extern u32 D_006E0B00;      /* pages allocated */
extern s32 D_006E0B04;      /* most bytes allocated */
extern u32 D_006E0B08;      /* most pages allocated */

void *memset(void *dst, s32 c, u32 n);
void func_006B01C8(PageSpan *span);

/* Takes whole pages from the end of this memory pool's untouched area. In: `pages`, how many. Out: where they start,
   or 0 when the area or the pool's page table is full.
   Games: File 2 only.
   Versions: Japanese. */
u32 func_006AF320(u32 pages) {
    u32 old = D_006E0A88;
    u32 top = old + (pages << D_006E0A90);

    if (top > D_006E0A84) {
        return 0;
    }
    D_006E0A88 = top;
    D_006E0AA8 = ((top + D_006E0AA0) >> D_006E0A90) - D_006E0AA4 - 1;
    return ((top + D_006E0AA0) >> D_006E0A90) - D_006E0AA4 < D_006E0AB0 ? old : 0;
}

/* Hands out whole pages from this memory pool for a request of `size` bytes: from the first free stretch that is big
   enough, otherwise fresh pages from the untouched area. Out: where the pages start, or 0 when there are none.
   Games: File 2 only.
   Versions: Japanese. */
u32 func_006AF398(u32 size) {
    PageSpan *span;
    PageSpan *used = NULL;
    u32 addr = 0;
    u32 index;
    u32 i;

    /* Step 1. Round the size up to whole pages. */
    size = (size + D_006E0A94) & ~D_006E0A94;
    /* match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's
       exact machine code. the goto out of the search; with the found case inside a plain loop, the two stores below
       change places, or the loop itself differs when they are held by the do-while. */
    /* Step 2. Walk the list of free stretches for the first one big enough. */
    for (span = D_006E0AB8;; span = span->next) {
        if (span == NULL) {
            goto searched;
        }
        if (span->pages >= size) {
            break;
        }
    }
    /* Step 3. Found. An exact fit is unlinked from the list; a bigger one is shortened from its front. */
    addr = span->addr;
    if (span->pages == size) {
        if (span->next != NULL) {
            span->next->prev = span->prev;
        }
        span->prev->next = span->next;
        used = span;
    } else {
        /* match: a note for programmers: the code is spelled this way because only this spelling rebuilds the
           game's exact machine code. a loop note between the two stores keeps the second scheduling pass from
           moving the address addition above the page-count store */
        do {
            span->pages -= size;
        } while (0);
        span->addr = addr + size;
    }
searched:
    /* Step 4. None found: take fresh pages. */
    size >>= D_006E0A90;
    if (addr == 0) {
        addr = func_006AF320(size);
        if (addr == 0) {
            goto done;
        }
    }
    /* Step 5. Mark the pages in the page table: the first as "start of a block", the rest as "carries on". */
    index = ((addr + D_006E0AA0) >> D_006E0A90) - D_006E0AA4;
    D_006E0AAC[index] = 2;
    for (i = 1; i < size; i++) {
        D_006E0AAC[index + i] = 3;
    }
    /* Step 6. A developers' switch fills new memory with the byte 0xD0, to show up use of memory before it is set. */
    if (D_006E0AE4 != 0) {
        memset((void *)addr, 0xD0, size << D_006E0A90);
    }
    /* Step 7. Keep the totals: pages in use, the highest that has been, and bytes handed out. */
    D_006E0B00 += size;
    if (D_006E0B00 > D_006E0B08) {
        D_006E0B08 = D_006E0B00;
        D_006E0B04 = D_006E0B00 * D_006E0A8C;
    }
    D_006E0AFC += size * D_006E0A8C;
done:
    /* Step 8. The list entry of a stretch that was used up is kept as a spare, or freed. */
    if (used != NULL) {
        if (D_006E0AE8 == NULL) {
            D_006E0AE8 = used;
        } else {
            func_006B01C8(used);
        }
    }
    return addr;
}

/* One page cut into blocks of one size. */
typedef struct Slab {
    struct Slab *next; /* 0x00 */
    u32 addr;          /* 0x04 */
    u16 size;          /* 0x08: bytes in a block */
    u16 shift;         /* 0x0A: log2 of it */
    u16 left;          /* 0x0C: free blocks */
    u16 total;         /* 0x0E */
    u32 map[1];        /* 0x10: one bit per free block */
} Slab;

void *func_006AF928(u32 size);

/* Bits in one map word (unsigned, as phkmalloc's MALLOC_BITS: the map index divides unsigned). */
#define MAP_BITS (8 * sizeof(u32))

/* Takes one page from this memory pool and cuts it into equal small blocks of one size, for small requests. A small
   header records which blocks are free, one bit each. In: `shift`, the block size as a power of two. Out: 1, or 0 when
   there is no memory.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 slab_new(s32 shift) {
    Slab *slab;
    u32 page;
    s32 i;
    s32 count;
    s32 head;

    /* Step 1. Get a page. */
    page = func_006AF398(D_006E0A8C);
    if (page == 0) {
        return 0;
    }
    D_006E0AFC -= D_006E0A8C;
    /* the header: the fixed part, then one map word for every 32 blocks */
    /* Step 2. Work out the header's size. For big blocks the header gets memory of its own; for small ones it sits at
       the start of the page. */
    head = 16;
    head += sizeof slab->map[0] * ((((u32)D_006E0A8C >> shift) + MAP_BITS - 1) / MAP_BITS);
    if ((1 << shift) <= head + head) {
        slab = (Slab *)page;
    } else {
        slab = func_006AF928(head);
        if (slab == NULL) {
            func_006B01C8((PageSpan *)page);
            return 0;
        }
    }
    /* Step 3. Fill in the header and mark every block free. */
    slab->size = 1 << shift;
    slab->shift = shift;
    slab->total = slab->left = (u32)D_006E0A8C >> shift;
    slab->addr = page;
    count = slab->total;
    i = 0;
    for (; count - i >= MAP_BITS; i += MAP_BITS) {
        slab->map[i / MAP_BITS] = ~0;
    }
    for (; i < count; i++) {
        slab->map[i / MAP_BITS] |= 1 << (i % MAP_BITS);
    }
    /* Step 4. A header inside the page takes up the first blocks: mark those as used. */
    if ((u32)slab == slab->addr) {
        /* a header inside the page uses up its own first blocks */
        for (i = 0; head > 0; i++) {
            slab->map[i / MAP_BITS] &= ~(1 << (i % MAP_BITS));
            slab->left--;
            slab->total--;
            head -= 1 << shift;
        }
    }
    /* Step 5. Note the page in the page table, and put the page at the head of the list for its block size. */
    D_006E0AAC[((page + D_006E0AA0) >> D_006E0A90) - D_006E0AA4] = (u32)slab;
    slab->next = (Slab *)D_006E0AAC[shift];
    D_006E0AAC[shift] = (u32)slab;
    return 1;
}

/* Hands out a small block from this memory pool: the smallest power-of-two size, at least 16 bytes, that holds the
   request. In: `size`. Out: the block, or 0 when there is no memory.
   Games: File 2 only.
   Versions: Japanese. */
u32 func_006AF5A8(u32 size) {
    u32 shift;
    u32 n;
    u32 bit;
    u32 *map;
    Slab *slab;

    /* Step 1. Round the size up to a power of two. */
    if (size < 16) {
        size = 16;
    }
    size--;
    shift = 1;
    for (size >>= 1; size != 0; size >>= 1) {
        shift++;
    }
    /* Step 2. Take the first page already cut into that size, cutting a new one if there is none. */
    if (D_006E0AAC[shift] == 0 && !slab_new(shift)) {
        return 0;
    }
    slab = (Slab *)D_006E0AAC[shift];
    /* Step 3. Find the first free block in the page's map of free bits and mark it used. */
    for (map = slab->map; *map == 0; map++) {
    }
    n = 0;
    for (bit = 1; !(*map & bit); bit <<= 1) {
        n++;
    }
    *map ^= bit;
    /* Step 4. A page with no free block left comes off the list for its size. */
    if (--slab->left == 0) {
        D_006E0AAC[shift] = (u32)slab->next;
        slab->next = NULL;
    }
    /* Step 5. Work out the block's address. The developers' switch fills it with the byte 0xD0. Add to the count of
       bytes handed out. */
    n += (map - slab->map) * 32;
    n <<= slab->shift;
    if (D_006E0AE4 != 0) {
        memset((void *)(slab->addr + n), 0xD0, slab->size);
    }
    D_006E0AFC += slab->size;
    return slab->addr + n;
}
