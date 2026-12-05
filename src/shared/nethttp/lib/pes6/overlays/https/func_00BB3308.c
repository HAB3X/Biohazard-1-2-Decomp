// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ERR_free_strings.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3308.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/common_global.h"

M2C_UNK lh_free(s32);

M2C_UNK R_lock_ctrl(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

extern char D_0071C188[];

// src: PES6 src/overlays/https/func_00BB3308.c func_00BB3308
void ERR_free_strings(void) {
    s32 temp_a0;
    struct CommonGlobal *temp_s0;

    temp_s0 = get_common_global();
    R_lock_ctrl(9, 1, ((void *)D_0071C188), 0x13E);
    temp_a0 = (s32)temp_s0->err_strings;
    if (temp_a0 != 0) {
        lh_free(temp_a0);
        temp_s0->err_strings = 0;
    }
    R_lock_ctrl(0xA, 1, ((void *)D_0071C188), 0x14D);
}
