// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: R_DIAG_check_stack.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC1128.c. */

#include "pes6/types.h"

extern u32 D_007186B0;

extern s32 D_00720728;

extern s32 D_0072072C;

extern s32 D_00720730;

// src: PES6 src/overlays/https/func_00BC1128.c func_00BC1128
s32 R_DIAG_check_stack(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0 < (u32)D_007186B0) {
        D_007186B0 = arg0;
        D_00720730 = arg1;
        D_00720728 = arg2;
        D_0072072C = arg3;
    }
    return 0;
}
