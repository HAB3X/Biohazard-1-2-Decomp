// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C07CB8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00C07CB8 sceHTTPFreeHeaderList
#define func_00C0B7D0 xfree
#include "pes6/https/client_state.h"

// src: PES6 src/overlays/https/func_00C07CB8.c func_00C07CB8
s32 func_00C07CB8(HttpHeader *header) {
    HttpHeader *next;
    while (header) {
        next = header->next;
        if (header->name)
            func_00C0B7D0(header->name);
        if (header->value)
            func_00C0B7D0(header->value);
        func_00C0B7D0(header);
        header = next;
    }
    return 0;
}
