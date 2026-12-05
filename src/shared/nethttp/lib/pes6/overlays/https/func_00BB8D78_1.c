// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: library code: OP_CTX_init_read.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8D78.c. */

#include "pes6/types.h"

extern void OP_CTX_init_meth(s32, s32);

extern s32 OP_read_funcs(void);

// src: PES6 src/overlays/https/func_00BB8D78.c func_00BB8D78
void OP_CTX_init_read(s32 arg0) {
    OP_CTX_init_meth(arg0, OP_read_funcs());
}
