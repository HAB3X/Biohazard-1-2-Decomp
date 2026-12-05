// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: R_time_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC1228.c. */

#include "pes6/m2c.h"

s32 R_time(s32);

s32 R_malloc(M2C_UNK);

M2C_UNK R_free(s32);

// src: PES6 src/overlays/https/func_00BC1228.c func_00BC1228
s32 R_time_new(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v0;

    temp_v0 = R_malloc(0xC);
    var_v0 = 0;
    if (temp_v0 != 0) {
        temp_v0_2 = R_time(temp_v0);
        var_v0 = temp_v0_2;
        if (temp_v0_2 == 0) {
            R_free(temp_v0);
            var_v0 = temp_v0_2;
        }
    }
    return var_v0;
}
