// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC658.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BC6730 RSA_free
#define func_00BC6FB0 RSA_dup
#define func_00BCC658 set_rsa
#include "pes6/types.h"
extern void *func_00BC6FB0(const void *);
extern void func_00BC6730(void *), func_00BB3380(s32, s32, s32, const char *, s32);

// src: PES6 src/overlays/https/func_00BCC658.c func_00BCC658
s32 func_00BCC658(void **slot, const void *key) {
    void *copy = func_00BC6FB0(key);
    if (!copy) {
        func_00BB3380(20, 215, 0x804, 0, 0);
        return 0;
    }
    if (*slot)
        func_00BC6730(*slot);
    *slot = copy;
    return 1;
}
