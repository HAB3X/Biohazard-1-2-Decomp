// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C0B7D0.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   xfree: frees through the application's free function when one is set.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0B7D0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00C0B7D0 xfree
#include "http/client_state.h"

extern void (*sceHTTPLibFreeFunction)(void *buffer);

extern void free(void *buffer);

/* Frees a block of memory through the function the game gave the web library, or through the C library's own (the
   standard helpers every C program has) when it gave none. Every part of the web library frees its memory through
   here. In: `buffer`, the block.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00C0B7D0.c func_00C0B7D0
void xfree(void *buffer) {
    if (!sceHTTPLibFreeFunction) {
        free(buffer);
        return;
    }
    sceHTTPLibFreeFunction(buffer);
}
