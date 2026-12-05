// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-common -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp_mem.c). */
#define calloc Libc_Calloc
#define pool_free lfree
#define pool_init lmalloc_init
#define pool_malloc lmalloc
#define pool_npages npages
#define pool_realloc lrealloc
#define pool_table ptes
#define pool_data base
/*
 * Memory of the HTTP library: the xmalloc family (through replaceable
 * function pointers), the user allocation hooks and the internal page pool.
 */
/* The allocator used by xmalloc and friends (NULL = libc), then the user
 * hooks and the caller address saved by the trampolines. */

#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#include "openbn/http/scehttp.h"

extern void *(*sceHTTPLibMallocFunction)(size_t);
extern void *(*sceHTTPLibReallocFunction)(void *, size_t);
extern void (*sceHTTPLibFreeFunction)(void *);

/* calloc through the replaceable malloc; fails on overflow of n * size. */
// src: OPENBN src/http/scehttp_mem.c xcalloc
void *xcalloc(size_t n, size_t size) {
    size_t total = size * n;
    void *p;

    if ((size | n) > 0xffff) {
        if (n == 0)
            return 0;
        if (total / n != size)
            return 0;
    }
    if (sceHTTPLibMallocFunction) {
        p = (*sceHTTPLibMallocFunction)(total);
        if (p)
            memset(p, 0, total);
    } else {
        p = calloc(n, size);
    }
    return p;
}

struct PoolEntry {
      char type;
    char pad_01[3];
      int next;
      int prev;
      int count;
};

struct PoolChunk {
      int next;
      int prev;
};

extern struct PoolEntry *pool_table;
extern char *pool_data;
extern int pool_npages;
/* the pool's lock is a kernel semaphore here: WaitSema and SignalSema take its id */
extern int memlock;
extern unsigned int free_memory_size;
extern unsigned int min_free_memory_size;
int WaitSema(int id);
int SignalSema(int id);

int pool_free(void *p);

int pool_init(unsigned int base, int size);

void *pool_malloc(size_t size);

void *pool_realloc(void *p, size_t size);

int pool_free(void *p);

/* Makes the library allocate from the pool at `pool` (no-op if pool is 0).
 * Returns 0, or -1 if the area is too small. */
// src: OPENBN src/http/scehttp_mem.c sceHTTPInitMemory
int sceHTTPInitMemory(unsigned int pool, unsigned int size) {
    if (pool == 0)
        return 0;
    if (pool_init(pool, size))
        return -1;
    sceHTTPLibMallocFunction = pool_malloc;
    sceHTTPLibReallocFunction = pool_realloc;
    sceHTTPLibFreeFunction = (void (*)(void *))pool_free;
    return 0;
}

/* Grows by allocate-copy-free; a block that is big enough is kept. */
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
    WaitSema(memlock);
    if (pool_table[page].type == 1) {
        old = pool_table[page].count << 12;
    } else {
        old = 1 << pool_table[page].type;
    }
    SignalSema(memlock);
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

/* Reports the pool's free bytes and their lowest value; -1 unless the library allocates from its own pool. */
// src: OPENBN src/http/scehttp_mem.c sceHTTPGetMemoryStatus
int sceHTTPGetMemoryStatus(unsigned int *out_free, unsigned int *out_min) {
    if (sceHTTPLibMallocFunction != pool_malloc) {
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

/* The application's allocators run with its own global pointer: the hooks save the caller's, switch, call and
   switch back. */
#define GET_GP(v) __asm__ __volatile__("move %0, $gp" : "=r"(v)) /* match: only asm reads or writes $gp */
#define SET_GP(v) __asm__ __volatile__("move $gp, %0" : : "r"(v))

extern void *(*raw_malloc)(size_t);
extern void *(*raw_realloc)(void *, size_t);
extern void *(*raw_free)(void *);
extern void *raw_malloc_gp;
extern void *raw_realloc_gp;
extern void *raw_free_gp;
extern void *last_mfunc_ra;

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

void sceHTTPSetMallocFunction(void *(*fn)(size_t)) {
    raw_malloc = fn;
    GET_GP(raw_malloc_gp);
    sceHTTPLibMallocFunction = cooked_malloc;
}

void sceHTTPSetReallocFunction(void *(*fn)(void *, size_t)) {
    raw_realloc = fn;
    GET_GP(raw_realloc_gp);
    sceHTTPLibReallocFunction = cooked_realloc;
}

void sceHTTPSetFreeFunction(void *(*fn)(void *)) {
    raw_free = fn;
    GET_GP(raw_free_gp);
    sceHTTPLibFreeFunction = (void (*)(void *))cooked_free;
}
