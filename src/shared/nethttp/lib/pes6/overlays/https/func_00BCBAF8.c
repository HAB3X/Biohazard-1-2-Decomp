// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCBAF8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCBAF8 ssl3_final_finish_mac
#define func_00BCBB90 ssl3_handshake_mac
#include "pes6/types.h"
extern s32 func_00BCBB90(void *, const void *, const void *, s32, u8 *);

// src: PES6 src/overlays/https/func_00BCBAF8.c func_00BCBAF8
s32 func_00BCBAF8(void *ssl, const void *first, const void *second, const void *data, s32 size,
                  u8 *out) {
    s32 a, b;
    a = func_00BCBB90(ssl, first, data, size, out);
    if (a) {
        b = func_00BCBB90(ssl, second, data, size, out + a);
        if (b)
            return a + b;
    }
    return 0;
}
