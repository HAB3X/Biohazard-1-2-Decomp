// cc: ee-gcc2.96 -O2 -G0
/* INSDNAS.BIN (File 2): the page allocator under the installer's heap. */
#include "pes6/types.h"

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

/* Takes `pages` pages from the top of the arena; 0 if it or the state table is full. */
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

/* Hands out whole pages for `size` bytes: the first free span big enough, else new pages from the arena. */
u32 func_006AF398(u32 size) {
    PageSpan *span;
    PageSpan *used = NULL;
    u32 addr = 0;
    u32 index;
    u32 i;

    size = (size + D_006E0A94) & ~D_006E0A94;
    for (span = D_006E0AB8;; span = span->next) {
        if (span == NULL) {
            goto searched;
        }
        if (span->pages >= size) {
            break;
        }
    }
    addr = span->addr;
    if (span->pages == size) {
        if (span->next != NULL) {
            span->next->prev = span->prev;
        }
        span->prev->next = span->next;
        used = span;
    } else {
        /* match: a loop note between the two stores keeps the second scheduling pass from moving the address
           addition above the page-count store */
        do {
            span->pages -= size;
        } while (0);
        span->addr = addr + size;
    }
searched:
    size >>= D_006E0A90;
    if (addr == 0) {
        addr = func_006AF320(size);
        if (addr == 0) {
            goto done;
        }
    }
    index = ((addr + D_006E0AA0) >> D_006E0A90) - D_006E0AA4;
    D_006E0AAC[index] = 2;
    for (i = 1; i < size; i++) {
        D_006E0AAC[index + i] = 3;
    }
    if (D_006E0AE4 != 0) {
        memset((void *)addr, 0xD0, size << D_006E0A90);
    }
    D_006E0B00 += size;
    if (D_006E0B00 > D_006E0B08) {
        D_006E0B08 = D_006E0B00;
        D_006E0B04 = D_006E0B00 * D_006E0A8C;
    }
    D_006E0AFC += size * D_006E0A8C;
done:
    if (used != NULL) {
        if (D_006E0AE8 == NULL) {
            D_006E0AE8 = used;
        } else {
            func_006B01C8(used);
        }
    }
    return addr;
}
