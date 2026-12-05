// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_d2i_fp.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9D648.c. */

#include "pes6/m2c.h"

s32 ASN1_d2i_bio(s32, s32, s32, s32);

s32 BIO_new(s32);

M2C_UNK BIO_free(s32);

M2C_UNK BIO_ctrl(s32, M2C_UNK, M2C_UNK, s32);

extern s32 *BIO_s_file(void);

M2C_UNK ERR_put_error(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

// src: PES6 src/overlays/https/func_00B9D648.c func_00B9D648
s32 ASN1_d2i_fp(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_s0;
    s32 temp_v0;

    temp_v0 = BIO_new(BIO_s_file());
    if (temp_v0 == 0) {
        ERR_put_error(0xD, 0x69, 0x807, 0, 0);
        return 0;
    }
    BIO_ctrl(temp_v0, 0x6A, 0, arg2);
    temp_s0 = ASN1_d2i_bio(arg0, arg1, temp_v0, arg3);
    BIO_free(temp_v0);
    return temp_s0;
}
