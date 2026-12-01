// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB43C0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAF0D0 passwd_read_pw_string
#define func_00BB43C0 EVP_read_pw_string

#include "pes6/https/evp_prompt.h"


// src: PES6 src/overlays/https/func_00BB43C0.c func_00BB43C0
int func_00BB43C0(char *buffer, int size, char *prompt, int verify) {
    if (!prompt && D_007206A8[0])
        prompt = D_007206A8;
    return func_00BAF0D0(buffer, size, prompt, verify);
}
