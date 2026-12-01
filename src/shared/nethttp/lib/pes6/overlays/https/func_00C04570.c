// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C04570.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00C04570 search
#define func_00C08DF8 sceHTTPLibStrcasecmp
#include "pes6/types.h"
#include "pes6/https/client_state.h"
extern s32 func_00C08DF8(const char *left, const char *right);

// src: PES6 src/overlays/https/func_00C04570.c func_00C04570
HttpHeader *func_00C04570(HttpHeader *header, const char *name) {
    while (header && func_00C08DF8(header->name, name) != 0)
        header = header->next;
    return header;
}
