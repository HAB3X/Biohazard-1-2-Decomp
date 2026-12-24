// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-common -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttp_mem.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp_mem.c). Memory of the HTTP library: the xmalloc family (through
   replaceable function pointers), the user allocation hooks and the internal page pool.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define calloc Libc_Calloc
#define pool_free lfree
#define pool_init lmalloc_init
#define pool_malloc lmalloc
#define pool_npages npages
#define pool_realloc lrealloc
#define pool_table ptes
#define pool_data base
#define pool_avail free_memory_size
#define pool_free_list frees
#define pool_head first_free
#define pool_lock memlock
#define pool_low min_free_memory_size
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
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c xcalloc
void *xcalloc(size_t n, size_t size) {
    size_t total = size * n;
    void *p;

    /* Only when either number is large, check that multiplying them did not overflow. */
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
        p = calloc(n, size);
    }
    return p;
}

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

extern struct PoolEntry *pool_table;

extern char *pool_data;

extern int pool_npages;

extern unsigned int pool_free_list[8];

/* first free block, -1 = pool not initialized */
extern unsigned int pool_head;

/* the pool's lock is a kernel semaphore here: WaitSema and SignalSema take its id */
extern int pool_lock;

extern unsigned int pool_avail;

extern unsigned int pool_low;

/* lowest pool_avail so far */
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

int pool_free(void *p);

/* Sets up the web library's own memory pool in a block of memory the game hands over. The block is cut into pages of
   4,096 bytes. The first pages hold a table with one 16-byte entry for each page; the rest are handed out.
   In: `mem`, `size`, the block. Out: 0, or -1 when the block is too small.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c pool_init
int pool_init(unsigned int mem, int size) {
    char *aligned;
    int pad, pages, i, usable;
    struct SemaParam sema;

    /* Step 1. Start on a page boundary and count the whole pages. Set aside enough of them for the table. */
    aligned = (char *)((mem + 4095) & ~4095);
    pad = aligned - (char *)mem;
    pages = (size - pad) >> 12;
    i = (pages * 16 + 4095) >> 12;
    usable = pages - i;
    if (usable <= 0) {
        return -1;
    }
    /* Step 2. Note where the pages to hand out start and how many there are. Clear the table. */
    pool_data = aligned + i * 4096;
    pool_npages = usable;
    pool_table = (struct PoolEntry *)aligned;
    memset(aligned, 0, pages * 16);
    /* Step 3. To begin with there is one free run: all the pages. */
    pool_head = 0;
    pool_table->type = 2;
    pool_table->next = -1;
    pool_table->count = pool_npages;
    pool_table->prev = -1;
    /* Step 4. The lists of part-used pages, one for each small size, start empty. */
    for (i = 4; i < 12; i++) {
        pool_free_list[i - 4] = -1;
    }
    /* Step 5. Note the free total and its lowest point, and make the pool's lock. */
    sema.option = (unsigned int)D_0071A988;
    sema.initCount = 1;
    pool_avail = pool_npages << 12;
    sema.maxCount = 1;
    pool_low = pool_npages << 12;
    pool_lock = CreateSema(&sema);
    return 0;
}

void *pool_malloc(size_t size);

void *pool_realloc(void *p, size_t size);

int pool_free(void *p);

/* Makes the web library take its memory from a block the game hands over, managed by the library's own pool. In:
   `pool`, `size`, the block (0 leaves things as they are). Out: 0, or -1 when the block is too small.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c sceHTTPInitMemory
int sceHTTPInitMemory(unsigned int pool, unsigned int size) {
    if (pool == 0) {
        return 0;
    }
    if (pool_init(pool, size)) {
        return -1;
    }
    sceHTTPLibMallocFunction = pool_malloc;
    sceHTTPLibReallocFunction = pool_realloc;
    sceHTTPLibFreeFunction = (void (*)(void *))pool_free;
    return 0;
}

/* Hands out memory from the web library's pool. A request over 2,048 bytes gets a run of whole pages. A smaller one
   gets a piece of a page that has been cut into equal pieces of that size (16, 32, 64 ... 2,048 bytes).
   In: `size`. Out: the memory, or 0 when nothing fits.
   Step map: 1 lock; 2 a large request; 3 a small request; 4 count and unlock.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c pool_malloc
void *pool_malloc(size_t size) {
    char *ret = 0;
    int *chunk = 0;
    unsigned int i, j;
    int k, shift;

    /* Step 1. No free pages at all: fail. Otherwise take the pool's lock. */
    if (pool_head == -1) {
        return 0;
    }
    WaitSema(pool_lock);
    /* Step 2. Large. Round up to whole pages and walk the free runs. */
    if (size > 2048) {
        k = (size + 4095) >> 12;
        size = k << 12;
        for (i = pool_head; i != -1; i = pool_table[i].next) {
            j = pool_table[i].count;
            /* A longer run: take the pages from its end, shorten it, and mark its new last page with where the run
               starts. */
            if (k < j) {
                int n = i + j - k;

                ret = pool_data + (n << 12);
                pool_table[n].type = 1;
                pool_table[n].count = k;
                pool_table[i].count = j - k;
                pool_table[n - 1].type = 2;
                *(int *)(pool_data + ((n - 1) << 12)) = i;
                break;
            }
            /* A run of exactly the right length: take it all and unlink it from the list of free runs. */
            if (j == k) {
                ret = pool_data + (i << 12);
                pool_table[i].type = 1;
                pool_table[i].count = j;
                j = pool_table[i].next;
                if (j != -1) {
                    pool_table[j].prev = pool_table[i].prev;
                }
                j = pool_table[i].prev;
                if (j == -1) {
                    pool_head = pool_table[i].next;
                } else {
                    pool_table[j].next = pool_table[i].next;
                }
                break;
            }
        }
        /* No run fits: fail. */
        if (i == -1) {
            goto fail;
        }
        /* Mark the last page handed out as in use. */
        j = ((unsigned int)(ret - pool_data) >> 12) + k - 1;
        pool_table[j].type = 1;
    } else {
        /* Step 3. Small. Round the size up to a power of two. */
        for (shift = 4; shift < 12 && (1 << shift) < size; shift++) {
        }
        size = 1 << shift;
        k = pool_free_list[shift - 4];
        /* A page already cut into this size has a free piece: take its first, and move the page off the list when that
           was its last. */
        if (k != -1) {
            ret = pool_data + (k << 12) + pool_table[k].prev;
            pool_table[k].prev = *(int *)ret;
            if (*(int *)ret != -1) {
                ((int *)(pool_data + (k << 12) + *(int *)ret))[1] = -1;
            } else {
                pool_free_list[shift - 4] = pool_table[k].next;
            }
            pool_table[k].count--;
        /* None: take one page from the first free run (its last page, or the whole run when it is one page long). */
        } else {
            int n;

            i = pool_head;
            k = pool_table[i].count;
            if (k > 1) {
                pool_table[i].count = k - 1;
                n = i + k;
                pool_table[n - 2].type = 2;
                *(int *)(pool_data + ((n - 2) << 12)) = i;
                i = n - 1;
            } else {
                j = pool_table[i].next;
                if (j != -1) {
                    pool_table[j].prev = -1;
                }
                pool_head = pool_table[i].next;
            }
            /* Cut the new page into pieces. The first is handed out; the rest are chained together as free. */
            ret = pool_data + (i << 12);
            pool_table[i].type = shift;
            pool_table[i].prev = size;
            pool_table[i].count = (1 << (12 - shift)) - 1;
            pool_free_list[shift - 4] = i;
            pool_table[i].next = -1;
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
    pool_avail -= size;
    if (pool_avail < pool_low) {
        pool_low = pool_avail;
    }
    SignalSema(pool_lock);
    return ret;

fail:
    SignalSema(pool_lock);
    return 0;
}

/* Changes the size of a block from the web library's pool. A block already big enough is kept as it is; otherwise a
   new block is got, the contents copied and the old block freed. In: `p`, the block (0 just gets a new one); `size` (0
   just frees it). Out: the block, or 0 on failure or when `p` is not a block in use.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c pool_realloc
void *pool_realloc(void *p, size_t size) {
    unsigned int page;
    size_t old;
    void *q;

    if (p == 0) {
        return pool_malloc(size);
    }
    if (size == 0) {
        pool_free(p);
        return 0;
    }
    /* Find the block's page and check it is in use. */
    page = (unsigned int)((char *)p - pool_data) >> 12;
    if (page >= pool_npages) {
        return 0;
    }
    if (pool_table[page].type == 2) {
        return 0;
    }
    if (pool_table[page].type == 0) {
        return 0;
    }
    /* The block's present size: its run of pages, or its page's piece size. */
    WaitSema(pool_lock);
    if (pool_table[page].type == 1) {
        old = pool_table[page].count << 12;
    } else {
        old = 1 << pool_table[page].type;
    }
    SignalSema(pool_lock);
    if (old >= size) {
        return p;
    }
    q = pool_malloc(size);
    if (q) {
        memcpy(q, p, old);
        pool_free(p);
    }
    return q;
}


/* Gives a block back to the web library's pool. A small piece goes back on its page's chain of free pieces; when every
   piece of a page is free, the page itself becomes free. A free page or run of pages is joined to free neighbours on
   either side, so large runs form again.
   In: `p`, the block. Out: 0, or -1 when `p` is not a block in use.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c pool_free
int pool_free(void *p) {
    unsigned int i, next, prev, link, j, head;
    size_t size = 0;
    char *page;
    int shift, old, off, merged, count, cnt;

    /* Step 1. Find the block's page and check it is in use. Take the lock. */
    i = (unsigned int)((char *)p - pool_data) >> 12;
    if (i >= pool_npages) {
        return -1;
    }
    if (pool_table[i].type == 2) {
        return -1;
    }
    if (pool_table[i].type == 0) {
        return -1;
    }
    WaitSema(pool_lock);
    shift = pool_table[i].type;
    /* Step 2. A small piece: put it at the head of its page's chain. A page that had no free piece goes back on the
       list for its size. */
    if (shift != 1) {
        size = 1 << shift;
        page = pool_data + (i << 12);
        old = pool_table[i].prev;
        off = (char *)p - page;
        pool_table[i].prev = off;
        pool_table[i].count++;
        if (old == -1) {
            pool_table[i].next = pool_free_list[shift - 4];
            pool_free_list[shift - 4] = i;
        } else {
            ((struct PoolChunk *)(page + old))->prev = off;
        }
        ((struct PoolChunk *)(page + off))->next = old;
        ((struct PoolChunk *)(page + off))->prev = -1;
        /* Every piece of the page is now free: take the page off that list and treat it as one free page. */
        if ((pool_table[i].count << shift) == 4096) {
            link = pool_table[i].next;
            if (i == pool_free_list[shift - 4]) {
                pool_free_list[shift - 4] = link;
            } else {
                j = pool_free_list[shift - 4];
                while (j != -1 && pool_table[j].next != i) {
                    j = pool_table[j].next;
                }
                if (j == -1) {
                    SignalSema(pool_lock);
                    return -1;
                }
                pool_table[j].next = link;
            }
            pool_table[i].type = 2;
            pool_table[i].count = 1;
        }
    /* A run of whole pages: mark it free. */
    } else {
        pool_table[i].type = 2;
    }
    /* Step 3. Join up free pages. If the pages just after are free, absorb that run and take over its place in the
       list of free runs. */
    if (pool_table[i].type == 2) {
        count = pool_table[i].count;
        if (size == 0) {
            size = count << 12;
        }
        merged = 0;
        if (i + count < pool_npages && pool_table[i + count].type == 2) {
            pool_table[i].next = pool_table[i + count].next;
            pool_table[i].prev = pool_table[i + count].prev;
            next = pool_table[i].next;
            prev = pool_table[i].prev;
            if (next != -1) {
                pool_table[next].prev = i;
            }
            if (prev == -1) {
                pool_head = i;
            } else {
                pool_table[prev].next = i;
            }
            cnt = pool_table[i + count].count;
            pool_table[i].count += cnt;
            merged = 1;
        }
        /* If the page just before is free, that run absorbs this one. Its last page says where it starts. */
        if (i != 0 && (pool_table[i - 1].type == 2 || pool_table[i - 1].type == 0)) {
            head = *(int *)(pool_data + ((i - 1) << 12));
            if (merged) {
                next = pool_table[i].next;
                prev = pool_table[i].prev;
                if (next != -1) {
                    pool_table[next].prev = prev;
                }
                if (prev == -1) {
                    pool_head = next;
                } else {
                    pool_table[prev].next = next;
                }
            }
            count = pool_table[i].count;
            pool_table[head].count += count;
            i = head;
            merged = 1;
        }
        /* Mark the run's new last page with where the run starts. */
        count = pool_table[i].count;
        pool_table[i + count - 1].type = 2;
        *(int *)(pool_data + ((i + count - 1) << 12)) = i;
        /* A run that joined nothing goes at the head of the list of free runs. */
        if (!merged) {
            pool_table[i].next = pool_head;
            pool_table[i].prev = -1;
            if (pool_head != -1) {
                pool_table[pool_head].prev = i;
            }
            pool_head = i;
        }
    }
    /* Step 4. Raise the free total and unlock. */
    pool_avail += size;
    SignalSema(pool_lock);
    return 0;
}

/* Reports how much of the web library's pool is free now and the least that has ever been free. A developers' aid for
   sizing the pool. Out: 0, or -1 when the pool is not in use or a place to put an answer is missing.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp_mem.c sceHTTPGetMemoryStatus
int sceHTTPGetMemoryStatus(unsigned int *out_free, unsigned int *out_min) {
    if (sceHTTPLibMallocFunction != pool_malloc) {
        return -1;
    }
    if (out_free == 0 || out_min == 0) {
        return -1;
    }
    WaitSema(pool_lock);
    *out_free = pool_avail;
    *out_min = pool_low;
    SignalSema(pool_lock);
    return 0;
}

/* The application's allocators run with its own global pointer: the hooks save the caller's, switch, call and
   switch back. */

extern void *(*raw_malloc)(size_t);

extern void *(*raw_realloc)(void *, size_t);

extern void *(*raw_free)(void *);

extern void *raw_malloc_gp;

extern void *raw_realloc_gp;

extern void *raw_free_gp;

extern void *last_mfunc_ra;

/* Asks the game's own function for memory on behalf of the web library. The data base register ($gp) is switched to
   the game's for the call and back afterwards, so the game's function can find its data. In: `size`. Out: the memory.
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

/* Asks the game's own function to resize a block of memory, switching the data base register ($gp) for the call as
   cooked_malloc does. In: `old`, `size`. Out: the block.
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

/* Hands a block of memory back through the game's own function, switching the data base register ($gp) for the call as
   cooked_malloc does. In: `old`, the block.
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

/* Tells the web library to get its memory from the game's function. The caller's data base register is saved for the
   calls. In: `fn`, the function.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void sceHTTPSetMallocFunction(void *(*fn)(size_t)) {
    raw_malloc = fn;
    GET_GP(raw_malloc_gp);
    sceHTTPLibMallocFunction = cooked_malloc;
}

/* Tells the web library to resize its memory through the game's function. In: `fn`, the function.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void sceHTTPSetReallocFunction(void *(*fn)(void *, size_t)) {
    raw_realloc = fn;
    GET_GP(raw_realloc_gp);
    sceHTTPLibReallocFunction = cooked_realloc;
}

/* Tells the web library to free its memory through the game's function. In: `fn`, the function.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void sceHTTPSetFreeFunction(void *(*fn)(void *)) {
    raw_free = fn;
    GET_GP(raw_free_gp);
    sceHTTPLibFreeFunction = (void (*)(void *))cooked_free;
}
