// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8D78.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB8D78 OP_CTX_init_read
#define func_00BB9048 OP_CTX_init_meth
#define func_00BB9248 OP_read_funcs
#include "pes6/types.h"

extern void func_00BB9048(s32, s32);
extern s32 func_00BB9248(void);


// src: PES6 src/overlays/https/func_00BB8D78.c func_00BB8D78
void func_00BB8D78(s32 arg0) {
    func_00BB9048(arg0, func_00BB9248());
}
