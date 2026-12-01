// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0B7D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C4798C sceHTTPLibFreeFunction
#define func_001C0290 free
#define func_00C0B7D0 xfree
#include "pes6/https/client_state.h"
extern void (*D_00C4798C)(void *buffer);
extern void func_001C0290(void *buffer);

// src: PES6 src/overlays/https/func_00C0B7D0.c func_00C0B7D0
void func_00C0B7D0(void *buffer) {
    if (!D_00C4798C) {
        func_001C0290(buffer);
        return;
    }
    D_00C4798C(buffer);
}
