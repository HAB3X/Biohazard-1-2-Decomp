// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: library code: SIO_sock_should_retry.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD7168.c. */

#include "pes6/types.h"

s32 *__sceNetGlueErrnoLoc(s32);

s32 SIO_sock_non_fatal_error(s32);

// src: PES6 src/overlays/https/func_00BD7168.c func_00BD7168
s32 SIO_sock_should_retry(s32 arg0) {
    s32 temp_a0;

    temp_a0 = (u32)(arg0 + 1) < 2U;
    if (temp_a0 != 0) {
        return SIO_sock_non_fatal_error(*__sceNetGlueErrnoLoc(temp_a0));
    }
    return 0;
}
