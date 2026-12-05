// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_new_socket.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA170.c. */

#include "pes6/m2c.h"

s32 BIO_new(s32);

M2C_UNK BIO_int_ctrl(s32, M2C_UNK, s32, s32);

extern s32 *BIO_s_socket(void);

// src: PES6 src/overlays/https/func_00BAA170.c func_00BAA170
s32 BIO_new_socket(s32 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = BIO_new(BIO_s_socket());
    if (temp_v0 == 0) {
        return 0;
    }
    BIO_int_ctrl(temp_v0, 0x68, arg1, arg0);
    return temp_v0;
}
