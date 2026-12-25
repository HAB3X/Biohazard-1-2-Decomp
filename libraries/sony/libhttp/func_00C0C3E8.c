// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C0C3E8.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   sceHTTPLibTerminateMemory: shuts the library's own allocator down when it is the one in use.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef void *Allocator(u32 size);

extern Allocator *sceHTTPLibMallocFunction;

extern Allocator lmalloc;

extern u64 lmalloc_terminate(void);

/* Shuts down the web library's own memory pool (the block it would hand out piece by piece), if that is the one in
   use. sceHTTPTerminate calls it when the game leaves the online lobby. Out: its result, or 0 when the game supplied
   the memory functions.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00C0C3E8.c func_00C0C3E8
u64 sceHTTPLibTerminateMemory(void) {
    if (sceHTTPLibMallocFunction == lmalloc) {
        return lmalloc_terminate();
    }
    return 0;
}
