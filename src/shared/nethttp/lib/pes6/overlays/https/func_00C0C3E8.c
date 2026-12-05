// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: the HTTPS libraries. */
#define D_00C47984 sceHTTPLibMallocFunction
#define func_00C0B970 lmalloc_terminate
#define func_00C0B9B8 lmalloc
#include "pes6/types.h"

typedef void *Allocator(u32 size);
extern Allocator *D_00C47984;
extern Allocator func_00C0B9B8;
extern u64 func_00C0B970(void);

// src: PES6 src/overlays/https/func_00C0C3E8.c func_00C0C3E8
u64 sceHTTPLibTerminateMemory(void) {
    if (D_00C47984 == func_00C0B9B8)
        return func_00C0B970();
    return 0;
}
