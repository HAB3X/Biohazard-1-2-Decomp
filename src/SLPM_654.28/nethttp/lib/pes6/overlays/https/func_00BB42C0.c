// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB42C0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB42C0 EVP_CIPHER_CTX_free
#define func_00BB4300 EVP_CIPHER_CTX_cleanup
#define func_00BC0A88 R_free
#include "pes6/m2c.h"

extern void func_00BB4300(s32 *);
extern void func_00BC0A88(void *);


// src: PES6 src/overlays/https/func_00BB42C0.c func_00BB42C0
void func_00BB42C0(void *arg0) {
    void *temp_a0;

    func_00BB4300(arg0);
    temp_a0 = M2C_FIELD(arg0, void **, 0x78);
    if (temp_a0 != NULL) {
        func_00BC0A88(temp_a0);
    }
    func_00BC0A88(arg0);
}
