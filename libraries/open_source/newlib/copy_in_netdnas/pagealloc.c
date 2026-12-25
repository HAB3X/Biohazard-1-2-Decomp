// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > open source > newlib > copy in netdnas > pagealloc.c */
/* The online disc check's memory pool, the part that hands out whole pages. The disc check program (netdnas), which
   checks the disc with Sony's DNAS service for online play, keeps its own heap (memory handed out as the code asks
   for it). A page is a fixed block of the pool (malloc_pagesize bytes); big requests get whole pages, small ones
   share a page.
   This is phkmalloc, FreeBSD's malloc.c by Poul-Henning Kamp, with a fixed memory area in place of the system's brk
   and running totals added. INSDNAS.BIN (File 2) has the same code (copy_in_insdnas/pagealloc_f2.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/types_5.h"

#define NULL 0

#ifdef VERSION_F2
/* File 2's symbol lists name this routine (phkmalloc's ifree) D_<File 1 address>. */
#define func_006C8A18 D_006C8A18
#endif

/* One run of free pages in the pool, on the free list. phkmalloc's struct pgfree; names from phkmalloc. */
typedef struct PageSpan {
    struct PageSpan *next; /* 0x00: the next free run, or 0 */
    struct PageSpan *prev; /* 0x04: the one before (the first run's is the list head) */
    u32 page;              /* 0x08: where the run starts */
    u32 end;               /* 0x0C: where it ends (not used here) */
    u32 size;              /* 0x10: its size in bytes, a whole number of pages */
} PageSpan;

/* The pool's settings and state. Names from phkmalloc (FreeBSD's malloc.c) where it has the same word; the area end,
   the address offset and the four totals are not in phkmalloc, so their names are worked out from what they do. */
extern u32 malloc_arena_end;    /* the end of the memory the pool may use */
extern u32 malloc_brk;          /* the top of the part used so far; fresh pages come from here */
extern s32 malloc_pagesize;     /* bytes in a page */
extern s32 malloc_pageshift;    /* the page size as a power of two (shifting by it turns pages into bytes) */
extern u32 malloc_pagemask;     /* the page size less one, for rounding up to whole pages */
extern s32 malloc_addr_offset;  /* added to an address before it becomes a page number */
extern u32 malloc_origo;        /* the page number of the pool's first page */
extern s32 last_index;          /* the page number of the last page in use */
extern u32 *page_dir;           /* the page table: one word per page saying what it holds */
extern u32 malloc_ninfo;        /* pages the page table has room for */
extern PageSpan *free_list;     /* the first free run (phkmalloc's free_list.next) */
extern s32 malloc_junk;         /* a developers' switch: fill new memory with 0xD0 */
extern PageSpan *spare_pgfree;  /* one spare free-run record, kept for reuse (phkmalloc's px) */
extern s32 malloc_used_bytes;   /* bytes handed out now */
extern u32 malloc_used_pages;   /* whole pages handed out now */
extern s32 malloc_peak_bytes;   /* the most whole pages ever handed out, in bytes */
extern u32 malloc_peak_pages;   /* the most whole pages ever handed out */

void *memset(void *dst, s32 c, u32 n);
void func_006C8A18(PageSpan *span); /* phkmalloc's ifree: gives memory back to the pool */

/* Takes `pages` fresh pages from the top of the part of the pool used so far. Out: where they start, or 0 when the
   pool's memory or its page table is full. malloc_pages calls it when no free run is big enough.
   Name: from phkmalloc (FreeBSD's malloc.c), the same routine, with a fixed area end in place of the system's brk.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
u32 map_pages(u32 pages) {
    u32 old = malloc_brk;
    u32 top = old + (pages << malloc_pageshift); /* the new top: `pages` pages, turned into bytes, higher */

    /* Refuse past the end of the pool's memory. */
    if (top > malloc_arena_end) {
        return 0;
    }
    /* Move the top up and note the page number of the last page now in use. */
    malloc_brk = top;
    last_index = ((top + malloc_addr_offset) >> malloc_pageshift) - malloc_origo - 1;
    /* The pages are only usable if the page table has a word for each (phkmalloc would make the table bigger). */
    return ((top + malloc_addr_offset) >> malloc_pageshift) - malloc_origo < malloc_ninfo ? old : 0;
}

/* Hands out whole pages for a request of `size` bytes: from the first free run big enough, otherwise fresh pages from
   map_pages. Out: where the pages start, or 0 when there are none. func_006C8178 and func_006C7DF8 call it (not in C
   yet; by their place and calls, phkmalloc's imalloc, for big requests, and malloc_bytes, for a page to cut up).
   Name: from phkmalloc (FreeBSD's malloc.c), the same routine with running totals added.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
u32 malloc_pages(u32 size) {
    PageSpan *span;
    PageSpan *used = NULL;
    u32 addr = 0;
    u32 index;
    u32 i;

    /* Step 1. Round the size up to whole pages. */
    size = (size + malloc_pagemask) & ~malloc_pagemask;
    /* Step 2. Walk the free list for the first run big enough. */
    for (span = free_list;; span = span->next) {
        if (span == NULL) {
            goto searched;
        }
        if (span->size >= size) {
            break;
        }
    }
    /* Step 3. Found. An exact fit comes off the list; a bigger run gives up its front pages. */
    addr = span->page;
    if (span->size == size) {
        if (span->next != NULL) {
            span->next->prev = span->prev;
        }
        span->prev->next = span->next;
        used = span;
    } else {
        /* Take the front of the run: it shrinks by `size` and starts `size` bytes later. (The do-while around
           the first store does nothing; see the match: note.)
           match: the do-while between the two stores keeps the second scheduling pass from moving the address
           addition above the size store. */
        do {
            span->size -= size;
        } while (0);
        span->page = addr + size;
    }
searched:
    /* Step 4. Turn the size into pages. None found: take fresh pages. */
    size >>= malloc_pageshift;
    if (addr == 0) {
        addr = map_pages(size);
        if (addr == 0) {
            goto done;
        }
    }
    /* Step 5. Mark the pages in the page table: 2 for the first page of the block, 3 for each page after it
       (phkmalloc's MALLOC_FIRST and MALLOC_FOLLOW). */
    index = ((addr + malloc_addr_offset) >> malloc_pageshift) - malloc_origo;
    page_dir[index] = 2;
    for (i = 1; i < size; i++) {
        page_dir[index + i] = 3;
    }
    /* Step 6. A developers' switch fills new memory with the byte 0xD0. */
    if (malloc_junk != 0) {
        memset((void *)addr, 0xD0, size << malloc_pageshift);
    }
    /* Step 7. Keep the totals: pages in use, the most there have been, and bytes handed out. */
    malloc_used_pages += size;
    if (malloc_used_pages > malloc_peak_pages) {
        malloc_peak_pages = malloc_used_pages;
        malloc_peak_bytes = malloc_used_pages * malloc_pagesize;
    }
    malloc_used_bytes += size * malloc_pagesize;
done:
    /* Step 8. The record of a run used up whole is kept as the spare, or given back with ifree. */
    if (used != NULL) {
        if (spare_pgfree == NULL) {
            spare_pgfree = used;
        } else {
            func_006C8A18(used);
        }
    }
    return addr;
}
