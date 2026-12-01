// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB29D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB29D0 rc4_init_key
#define func_00BB4690 EVP_CIPHER_CTX_key_length
#define func_00BC5EC0 RC4_set_key
#include "pes6/m2c.h"

void * func_001C4730__as_memcpy(void *, void *, u32) __asm__("memcpy");
extern void *func_001C4730__as_memcpy(void *, void *, u32);
extern s32 func_00BB4690(void *);
extern void func_00BC5EC0(void *, s32, s32);


// src: PES6 src/overlays/https/func_00BB29D0.c func_00BB29D0
void func_00BB29D0(s32 arg0, s32 arg1) {
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x78);
    if (arg1 != 0) {
        func_001C4730__as_memcpy(temp_s1, (void *)arg1, func_00BB4690((void *)arg0));
    }
    func_00BC5EC0(temp_s1 + 0x10, func_00BB4690((void *)arg0), (s32)temp_s1);
}
