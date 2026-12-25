// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* FILE 2 ONLY | libraries > open source > newlib > copy in insdnas > pagealloc_f2.c */
/* The memory pool of INSDNAS.BIN, File 2's DNAS installer (the program that sets up Sony's DNAS disc check for online
   play): the parts that hand memory out. It keeps its own heap (memory handed out as the code asks for it). A page
   is a fixed block of the pool (malloc_pagesize bytes); big requests get whole pages (malloc_pages), small ones
   share a page (malloc_bytes).
   This is phkmalloc, FreeBSD's malloc.c by Poul-Henning Kamp, with a fixed memory area in place of the system's brk
   and running totals added. The online disc check (netdnas) has the same page code (copy_in_netdnas/pagealloc.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "http/types_5.h"

#define NULL 0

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
void func_006B01C8(PageSpan *span); /* phkmalloc's ifree: gives memory back to the pool */

/* Takes `pages` fresh pages from the top of the part of the pool used so far. Out: where they start, or 0 when the
   pool's memory or its page table is full. malloc_pages calls it when no free run is big enough.
   Name: from phkmalloc (FreeBSD's malloc.c), the same routine, with a fixed area end in place of the system's brk.
   Games: File 2 only.
   Versions: Japanese. */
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
   map_pages. Out: where the pages start, or 0 when there are none. imalloc (func_006AF928) calls it for requests over
   half a page; malloc_make_chunks calls it for a page to cut up.
   Name: from phkmalloc (FreeBSD's malloc.c), the same routine with running totals added.
   Games: File 2 only.
   Versions: Japanese. */
u32 malloc_pages(u32 size) {
    PageSpan *span;
    PageSpan *used = NULL;
    u32 addr = 0;
    u32 index;
    u32 i;

    /* Step 1. Round the size up to whole pages. */
    size = (size + malloc_pagemask) & ~malloc_pagemask;
    /* match: the goto out of the search; with the found case inside a plain loop, the two stores below change
       places, or the loop itself differs when they are held by the do-while. */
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
            func_006B01C8(used);
        }
    }
    return addr;
}

/* One page cut into blocks of one size: phkmalloc's struct pginfo. */
typedef struct Slab {
    struct Slab *next; /* 0x00: the next page cut into this size */
    u32 addr;          /* 0x04: where the page starts */
    u16 size;          /* 0x08: bytes in a block */
    u16 shift;         /* 0x0A: the block size as a power of two */
    u16 left;          /* 0x0C: blocks still free */
    u16 total;         /* 0x0E: blocks in the page */
    u32 map[1];        /* 0x10: one bit per block, set while it is free (longer than one word in memory) */
} Slab;

void *func_006AF928(u32 size); /* phkmalloc's imalloc: hands out memory of any size */

/* Bits in one map word (unsigned, as phkmalloc's MALLOC_BITS: the map index divides unsigned). */
#define MAP_BITS (8 * sizeof(u32))

/* Takes one page from this memory pool and cuts it into equal small blocks of one size, for small requests. A small
   header records which blocks are free, one bit each. In: `shift`, the block size as a power of two. Out: 1, or 0 when
   there is no memory. malloc_bytes calls it when no page of that size has a free block; the compiler builds it into
   malloc_bytes, so it has no address of its own.
   Name: from phkmalloc (FreeBSD's malloc.c), the same routine.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 malloc_make_chunks(s32 shift) {
    Slab *slab;
    u32 page;
    s32 i;
    s32 count;
    s32 head;

    /* Step 1. Get a page. Its bytes leave the "handed out" total: only the blocks count, as they go out. */
    page = malloc_pages(malloc_pagesize);
    if (page == 0) {
        return 0;
    }
    malloc_used_bytes -= malloc_pagesize;
    /* Step 2. Work out the header's size: 16 bytes, then one map word for every 32 blocks. For big blocks the header
       gets memory of its own; for small ones it sits at the start of the page. */
    head = 16;
    head += sizeof slab->map[0] * ((((u32)malloc_pagesize >> shift) + MAP_BITS - 1) / MAP_BITS);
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
    slab->total = slab->left = (u32)malloc_pagesize >> shift;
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
        for (i = 0; head > 0; i++) {
            slab->map[i / MAP_BITS] &= ~(1 << (i % MAP_BITS));
            slab->left--;
            slab->total--;
            head -= 1 << shift;
        }
    }
    /* Step 5. Note the header in the page's page-table word, and put the page at the head of the list for its block
       size (the first words of the page table hold those lists, one per size). */
    page_dir[((page + malloc_addr_offset) >> malloc_pageshift) - malloc_origo] = (u32)slab;
    slab->next = (Slab *)page_dir[shift];
    page_dir[shift] = (u32)slab;
    return 1;
}

/* Hands out a small block from this memory pool: the smallest power-of-two size, at least 16 bytes, that holds the
   request. In: `size`, in bytes. Out: the block, or 0 when there is no memory. imalloc (func_006AF928) calls it for
   requests of half a page or less.
   Name: from phkmalloc (FreeBSD's malloc.c), the same routine with the running total added.
   Games: File 2 only.
   Versions: Japanese. */
u32 malloc_bytes(u32 size) {
    u32 shift;
    u32 n;
    u32 bit;
    u32 *map;
    Slab *slab;

    /* Step 1. Round the size up to a power of two: `shift` ends as that power (16 bytes is 4). */
    if (size < 16) {
        size = 16;
    }
    size--;
    shift = 1;
    for (size >>= 1; size != 0; size >>= 1) {
        shift++;
    }
    /* Step 2. Take the first page already cut into that size, cutting a new one if there is none. */
    if (page_dir[shift] == 0 && !malloc_make_chunks(shift)) {
        return 0;
    }
    slab = (Slab *)page_dir[shift];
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
        page_dir[shift] = (u32)slab->next;
        slab->next = NULL;
    }
    /* Step 5. Work out the block's address: its number in the page (32 blocks per map word) times the block size. The
       developers' switch fills it with the byte 0xD0. Add to the count of bytes handed out. */
    n += (map - slab->map) * 32;
    n <<= slab->shift;
    if (malloc_junk != 0) {
        memset((void *)(slab->addr + n), 0xD0, slab->size);
    }
    malloc_used_bytes += slab->size;
    return slab->addr + n;
}
