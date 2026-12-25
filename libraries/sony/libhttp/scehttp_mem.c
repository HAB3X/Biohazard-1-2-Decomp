// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-common -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttp_mem.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp_mem.c). Memory of the HTTP library: the xmalloc family (through
   replaceable function pointers), the user allocation hooks and the internal page pool.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "http/scehttp_2.h"
#include "nethttp/libhttp_gp.h"

extern void *(*sceHTTPLibMallocFunction)(size_t);

extern void *(*sceHTTPLibReallocFunction)(void *, size_t);

extern void (*sceHTTPLibFreeFunction)(void *);

/* Gets memory for `n` items of `size` bytes each, filled with zeros, through the function the game gave the web
   library or the C library's own. Out: the memory, or 0 when none is left or the total size is too big to count.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c xcalloc
void *xcalloc(size_t n, size_t size) {
    size_t total = size * n;
    void *p;

    /* Only when either number is over 65,535 (0xffff), check that the product did not grow too big to hold. */
    if ((size | n) > 0xffff) {
        if (n == 0) {
            return 0;
        }
        if (total / n != size) {
            return 0;
        }
    }
    /* The game's function gives memory that is not cleared, so clear it here. */
    if (sceHTTPLibMallocFunction) {
        p = (*sceHTTPLibMallocFunction)(total);
        if (p) {
            memset(p, 0, total);
        }
    } else {
        p = Libc_Calloc(n, size);
    }
    return p;
}

/* The pool's table entry for one 4,096-byte page. `type`: 0, a page inside a run (no mark of its own); 1, the first or
   last page of a run in use; 2, the first or last page of a free run; 4 to 11, a page cut into pieces of 16 (type 4),
   32, 64 ... 2,048 bytes (type 11). For a run, `count` is its length in pages and `next` / `prev` link the free runs;
   for a cut page, `count` is its free pieces and `prev` the place of its first free piece. In the code, ">> 12"
   turns bytes into pages (divides by 4,096) and "<< 12" turns pages into bytes. */
struct PoolEntry {
    char type;
    char pad_01[3];
    unsigned int next;
    unsigned int prev;
    int count;
};

/* Head of a free piece in a split page; next and prev are offsets in the page. */
struct PoolChunk {
    int next;
    int prev;
};

extern struct PoolEntry *ptes;

extern char *base;

extern int npages;

extern unsigned int frees[8];

/* first free block, -1 = pool not initialized */
extern unsigned int first_free;

/* the pool's lock is a kernel semaphore here: WaitSema and SignalSema take its id */
extern int memlock;

extern unsigned int free_memory_size;

extern unsigned int min_free_memory_size;

/* lowest free_memory_size so far */
extern char D_0071A988[];

/* the semaphore's name, "httpLock" */
struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

int CreateSema(struct SemaParam *param);

int WaitSema(int id);

int SignalSema(int id);

int lfree(void *p);

/* Sets up the web library's own memory pool in a block of memory the game hands over. sceHTTPInitMemory calls it.
   The block is cut into pages of
   4,096 bytes. The first pages hold a table with one 16-byte entry for each page; the rest are handed out.
   In: `mem`, `size`, the block. Out: 0, or -1 when the block is too small.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c lmalloc_init
int lmalloc_init(unsigned int mem, int size) {
    char *aligned;
    int pad, pages, i, usable;
    struct SemaParam sema;

    /* Step 1. Start at the next multiple of 4,096 bytes (a page start) and count the whole pages. Set aside enough of
       them for the table (16 bytes a page); `i` holds that count for now. */
    aligned = (char *)((mem + 4095) & ~4095);
    pad = aligned - (char *)mem;
    pages = (size - pad) >> 12;
    i = (pages * 16 + 4095) >> 12;
    usable = pages - i;
    if (usable <= 0) {
        return -1;
    }
    /* Step 2. Note where the pages to hand out start and how many there are. Clear the table. */
    base = aligned + i * 4096;
    npages = usable;
    ptes = (struct PoolEntry *)aligned;
    memset(aligned, 0, pages * 16);
    /* Step 3. To begin with there is one free run (type 2): all the pages. */
    first_free = 0;
    ptes->type = 2;
    ptes->next = -1;
    ptes->count = npages;
    ptes->prev = -1;
    /* Step 4. The lists of part-used pages, one for each small size, start empty. */
    for (i = 4; i < 12; i++) {
        frees[i - 4] = -1;
    }
    /* Step 5. Note the free total and its lowest point, and make the pool's lock. */
    sema.option = (unsigned int)D_0071A988; /* the lock's label, "httpLock" */
    sema.initCount = 1;
    free_memory_size = npages << 12;
    sema.maxCount = 1;
    min_free_memory_size = npages << 12;
    memlock = CreateSema(&sema);
    return 0;
}

void *lmalloc(size_t size);

void *lrealloc(void *p, size_t size);

int lfree(void *p);

/* Makes the web library take its memory from a block the game hands over, managed by the library's own pool. No code
   in the game calls it, so the pool is never used: the library's memory comes from the game's own function (see
   cooked_malloc). In: `pool`, `size`, the block (0 leaves things as they are). Out: 0, or -1 when the block is too
   small.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c sceHTTPInitMemory
int sceHTTPInitMemory(unsigned int pool, unsigned int size) {
    if (pool == 0) {
        return 0;
    }
    if (lmalloc_init(pool, size)) {
        return -1;
    }
    sceHTTPLibMallocFunction = lmalloc;
    sceHTTPLibReallocFunction = lrealloc;
    sceHTTPLibFreeFunction = (void (*)(void *))lfree;
    return 0;
}

/* Hands out memory from the web library's pool. lrealloc calls it; nothing else in the game does, as the game never
   sets the pool up (see sceHTTPInitMemory). A request over 2,048 bytes gets a run of whole 4,096-byte pages. A smaller
   one gets a piece of a page that has been cut into equal pieces of that size (16, 32, 64 ... 2,048 bytes). The page
   kinds ("type" 0, 1, 2, 4 to 11) are listed at struct PoolEntry above.
   In: `size`. Out: the memory, or 0 when nothing fits.
   Step map: 1 lock; 2 a large request; 3 a small request; 4 count and unlock.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c lmalloc
void *lmalloc(size_t size) {
    char *ret = 0;
    int *chunk = 0;
    unsigned int i, j;
    int k, shift;

    /* Step 1. No free pages at all: fail. Otherwise take the pool's lock. */
    if (first_free == -1) {
        return 0;
    }
    WaitSema(memlock);
    /* Step 2. Large. Round up to whole pages and walk the free runs. */
    if (size > 2048) {
        k = (size + 4095) >> 12;
        size = k << 12;
        for (i = first_free; i != -1; i = ptes[i].next) {
            j = ptes[i].count;
            /* A longer run: take the pages from its end, shorten it, and mark its new last page with where the run
               starts. */
            if (k < j) {
                int n = i + j - k;

                ret = base + (n << 12);
                ptes[n].type = 1;
                ptes[n].count = k;
                ptes[i].count = j - k;
                ptes[n - 1].type = 2;
                *(int *)(base + ((n - 1) << 12)) = i;
                break;
            }
            /* A run of exactly the right length: take it all (type 1) and take it out of the list of free runs. */
            if (j == k) {
                ret = base + (i << 12);
                ptes[i].type = 1;
                ptes[i].count = j;
                j = ptes[i].next;
                if (j != -1) {
                    ptes[j].prev = ptes[i].prev;
                }
                j = ptes[i].prev;
                if (j == -1) {
                    first_free = ptes[i].next;
                } else {
                    ptes[j].next = ptes[i].next;
                }
                break;
            }
        }
        /* No run fits: fail. */
        if (i == -1) {
            goto fail;
        }
        /* Mark the last page handed out as in use. */
        j = ((unsigned int)(ret - base) >> 12) + k - 1;
        ptes[j].type = 1;
    } else {
        /* Step 3. Small. Round the size up to the next of 16, 32, 64 ... 2,048 bytes. */
        for (shift = 4; shift < 12 && (1 << shift) < size; shift++) {
        }
        size = 1 << shift;
        k = frees[shift - 4];
        /* A page already cut into this size has a free piece: take its first, and move the page off the list when that
           was its last. */
        if (k != -1) {
            ret = base + (k << 12) + ptes[k].prev;
            ptes[k].prev = *(int *)ret;
            if (*(int *)ret != -1) {
                ((int *)(base + (k << 12) + *(int *)ret))[1] = -1;
            } else {
                frees[shift - 4] = ptes[k].next;
            }
            ptes[k].count--;
        /* None: take one page from the first free run (its last page, or the whole run when it is one page long). */
        } else {
            int n;

            i = first_free;
            k = ptes[i].count;
            if (k > 1) {
                ptes[i].count = k - 1;
                n = i + k;
                ptes[n - 2].type = 2;
                *(int *)(base + ((n - 2) << 12)) = i;
                i = n - 1;
            } else {
                j = ptes[i].next;
                if (j != -1) {
                    ptes[j].prev = -1;
                }
                first_free = ptes[i].next;
            }
            /* Cut the new page into pieces. The first is handed out; each other piece holds the places of the next
               and the previous free piece, so they form a list. */
            ret = base + (i << 12);
            ptes[i].type = shift;
            ptes[i].prev = size;
            ptes[i].count = (1 << (12 - shift)) - 1;
            frees[shift - 4] = i;
            ptes[i].next = -1;
            for (i = size; i < 4096; i += size) {
                chunk = (int *)(ret + i);
                chunk[0] = i + size;
                chunk[1] = i - size;
            }
            chunk[0] = -1;
            ((int *)(ret + size))[1] = -1;
        }
    }
    /* Step 4. Lower the free total, note a new lowest point, unlock. */
    free_memory_size -= size;
    if (free_memory_size < min_free_memory_size) {
        min_free_memory_size = free_memory_size;
    }
    SignalSema(memlock);
    return ret;

fail:
    SignalSema(memlock);
    return 0;
}

/* Changes the size of a block from the web library's pool. A block already big enough is kept as it is; otherwise a
   new block is got, the contents copied and the old block freed. In: `p`, the block (0 just gets a new one); `size` (0
   just frees it). Out: the block, or 0 on failure or when `p` is not a block in use.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c lrealloc
void *lrealloc(void *p, size_t size) {
    unsigned int page;
    size_t old;
    void *q;

    if (p == 0) {
        return lmalloc(size);
    }
    if (size == 0) {
        lfree(p);
        return 0;
    }
    /* Find the block's page and check it is in use. */
    page = (unsigned int)((char *)p - base) >> 12;
    if (page >= npages) {
        return 0;
    }
    /* A free page (type 2) or one inside a run (type 0) is not the start of a block: refuse. */
    if (ptes[page].type == 2) {
        return 0;
    }
    if (ptes[page].type == 0) {
        return 0;
    }
    /* The block's present size: its run of pages (type 1), or its page's piece size (16 to 2,048 bytes). */
    WaitSema(memlock);
    if (ptes[page].type == 1) {
        old = ptes[page].count << 12;
    } else {
        old = 1 << ptes[page].type;
    }
    SignalSema(memlock);
    if (old >= size) {
        return p;
    }
    q = lmalloc(size);
    if (q) {
        memcpy(q, p, old);
        lfree(p);
    }
    return q;
}


/* Gives a block back to the web library's pool. lrealloc calls it. The page kinds ("type" 0 inside a run, 1 a run in
   use, 2 a free run, 4 to 11 a cut page) are listed at struct PoolEntry above. A small piece goes back on its page's
   chain of free pieces; when every
   piece of a page is free, the page itself becomes free. A free page or run of pages is joined to free neighbours on
   either side, so large runs form again.
   In: `p`, the block. Out: 0, or -1 when `p` is not a block in use.
   Name: Sony's, from Monster Hunter's symbol list (open-bn's source calls it pool_free).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c pool_free
int lfree(void *p) {
    unsigned int i, next, prev, link, j, head;
    size_t size = 0;
    char *page;
    int shift, old, off, merged, count, cnt;

    /* Step 1. Find the block's page and check it is in use. Take the lock. */
    i = (unsigned int)((char *)p - base) >> 12;
    if (i >= npages) {
        return -1;
    }
    /* A free page (type 2) or one inside a run (type 0) is not the start of a block: refuse. */
    if (ptes[i].type == 2) {
        return -1;
    }
    if (ptes[i].type == 0) {
        return -1;
    }
    WaitSema(memlock);
    shift = ptes[i].type;
    /* Step 2. A small piece: make it the first in its page's list of free pieces. A page that had no free piece goes
       back on the list of pages for its size. */
    if (shift != 1) {
        size = 1 << shift;
        page = base + (i << 12);
        old = ptes[i].prev;
        off = (char *)p - page;
        ptes[i].prev = off;
        ptes[i].count++;
        if (old == -1) {
            ptes[i].next = frees[shift - 4];
            frees[shift - 4] = i;
        } else {
            ((struct PoolChunk *)(page + old))->prev = off;
        }
        ((struct PoolChunk *)(page + off))->next = old;
        ((struct PoolChunk *)(page + off))->prev = -1;
        /* Every piece of the page is now free: take the page off that list and treat it as one free page. */
        if ((ptes[i].count << shift) == 4096) {
            link = ptes[i].next;
            if (i == frees[shift - 4]) {
                frees[shift - 4] = link;
            } else {
                j = frees[shift - 4];
                while (j != -1 && ptes[j].next != i) {
                    j = ptes[j].next;
                }
                if (j == -1) {
                    SignalSema(memlock);
                    return -1;
                }
                ptes[j].next = link;
            }
            ptes[i].type = 2;
            ptes[i].count = 1;
        }
    /* A run of whole pages: mark it free. */
    } else {
        ptes[i].type = 2;
    }
    /* Step 3. Join up free pages. If the pages just after are free, absorb that run and take over its place in the
       list of free runs. */
    if (ptes[i].type == 2) {
        count = ptes[i].count;
        if (size == 0) {
            size = count << 12;
        }
        merged = 0;
        if (i + count < npages && ptes[i + count].type == 2) {
            ptes[i].next = ptes[i + count].next;
            ptes[i].prev = ptes[i + count].prev;
            next = ptes[i].next;
            prev = ptes[i].prev;
            if (next != -1) {
                ptes[next].prev = i;
            }
            if (prev == -1) {
                first_free = i;
            } else {
                ptes[prev].next = i;
            }
            cnt = ptes[i + count].count;
            ptes[i].count += cnt;
            merged = 1;
        }
        /* If the page just before is the end of a free run (type 2), or inside one (type 0), the two runs become one.
           That run's last page holds where it starts. */
        if (i != 0 && (ptes[i - 1].type == 2 || ptes[i - 1].type == 0)) {
            head = *(int *)(base + ((i - 1) << 12));
            if (merged) {
                next = ptes[i].next;
                prev = ptes[i].prev;
                if (next != -1) {
                    ptes[next].prev = prev;
                }
                if (prev == -1) {
                    first_free = next;
                } else {
                    ptes[prev].next = next;
                }
            }
            count = ptes[i].count;
            ptes[head].count += count;
            i = head;
            merged = 1;
        }
        /* Mark the run's new last page with where the run starts. */
        count = ptes[i].count;
        ptes[i + count - 1].type = 2;
        *(int *)(base + ((i + count - 1) << 12)) = i;
        /* A run that joined nothing goes at the head of the list of free runs. */
        if (!merged) {
            ptes[i].next = first_free;
            ptes[i].prev = -1;
            if (first_free != -1) {
                ptes[first_free].prev = i;
            }
            first_free = i;
        }
    }
    /* Step 4. Raise the free total and unlock. */
    free_memory_size += size;
    SignalSema(memlock);
    return 0;
}

/* Reports how much of the web library's pool is free now and the least that has ever been free. A developers' aid for
   sizing the pool. Out: 0, or -1 when the pool is not in use or a place to put an answer is missing.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c sceHTTPGetMemoryStatus
int sceHTTPGetMemoryStatus(unsigned int *out_free, unsigned int *out_min) {
    if (sceHTTPLibMallocFunction != lmalloc) {
        return -1;
    }
    if (out_free == 0 || out_min == 0) {
        return -1;
    }
    WaitSema(memlock);
    *out_free = free_memory_size;
    *out_min = min_free_memory_size;
    SignalSema(memlock);
    return 0;
}

/* The game's memory functions must run with the game's own data place ($gp, the setting code uses to find its data).
   The three "cooked" go-betweens below save the web library's, switch to the game's, call, and switch back. */

extern void *(*raw_malloc)(size_t);

extern void *(*raw_realloc)(void *, size_t);

extern void *(*raw_free)(void *);

extern void *raw_malloc_gp;

extern void *raw_realloc_gp;

extern void *raw_free_gp;

extern void *last_mfunc_ra; /* where the last memory call came from, kept for finding faults */

/* Asks the game's own function for memory on behalf of the web library. It first writes down the address of the code
   that called it (last_mfunc_ra, for sceHTTPLibGetMemoryFunctionRA). Then it switches the value code uses to find its
   own data ($gp, the data base register) to the game's for the call, and back afterwards, so the game's function can
   find its data. The lobby's web browser sets the game's function at start-up (HttpTaskInitialize, through
   sceHTTPSetMallocFunction), so the web library's memory requests come through here. In: `size`. Out: the memory.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *cooked_malloc(size_t size) {
    void *gp;
    void *p;

    GET_GP(gp);
    last_mfunc_ra = __builtin_return_address(0);
    SET_GP(raw_malloc_gp);
    p = raw_malloc(size);
    SET_GP(gp);
    return p;
}

/* Asks the game's own function to resize a block of memory, switching the data place ($gp) for the call as
   cooked_malloc does. In: `old`, `size`. Out: the block.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *cooked_realloc(void *old, size_t size) {
    void *gp;
    void *p;

    GET_GP(gp);
    last_mfunc_ra = __builtin_return_address(0);
    SET_GP(raw_realloc_gp);
    p = raw_realloc(old, size);
    SET_GP(gp);
    return p;
}

/* Hands a block of memory back through the game's own function, switching the data place ($gp) for the call as
   cooked_malloc does. In: `old`, the block. Out: whatever the game's function answers.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *cooked_free(void *old) {
    void *gp;
    void *p;

    GET_GP(gp);
    last_mfunc_ra = __builtin_return_address(0);
    SET_GP(raw_free_gp);
    p = raw_free(old);
    SET_GP(gp);
    return p;
}

/* Tells the web library to get its memory ("malloc": memory allocate) from the game's function. The library then
   calls cooked_malloc, which calls the game's function with the game's data place ($gp), saved here. In: `fn`.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void sceHTTPSetMallocFunction(void *(*fn)(size_t)) {
    raw_malloc = fn;
    GET_GP(raw_malloc_gp);
    sceHTTPLibMallocFunction = cooked_malloc;
}

/* Tells the web library to resize its memory ("realloc") through the game's function, through cooked_realloc. The
   game's data place ($gp) is saved for the calls. In: `fn`, the function.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void sceHTTPSetReallocFunction(void *(*fn)(void *, size_t)) {
    raw_realloc = fn;
    GET_GP(raw_realloc_gp);
    sceHTTPLibReallocFunction = cooked_realloc;
}

/* Tells the web library to hand memory back ("free") through the game's function, through cooked_free. The game's
   data place ($gp) is saved for the calls. In: `fn`, the function.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void sceHTTPSetFreeFunction(void *(*fn)(void *)) {
    raw_free = fn;
    GET_GP(raw_free_gp);
    sceHTTPLibFreeFunction = (void (*)(void *))cooked_free;
}
