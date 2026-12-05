// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_get_notBefore_buf.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCEB8.c. */

#include "pes6/m2c.h"

s32 BIO_new(s32);

M2C_UNK BIO_free(s32);

M2C_UNK BIO_gets(s32, s8 *, s32);

extern s32 *BIO_s_mem(void);

s32 ASN1_UTCTIME_print(s32, s32);

s32 X509_get_notBefore(s32);

// src: PES6 src/overlays/https/func_00BDCEB8.c func_00BDCEB8
s8 *X509_get_notBefore_buf(s32 arg0, s8 *arg1, s32 arg2) {
    s32 temp_v0;

    *arg1 = 0;
    temp_v0 = BIO_new(BIO_s_mem());
    if (temp_v0 != 0) {
        if (ASN1_UTCTIME_print(temp_v0, X509_get_notBefore(arg0)) != 0) {
            BIO_gets(temp_v0, arg1, arg2);
            BIO_free(temp_v0);
            return arg1;
        }
        BIO_free(temp_v0);
        return NULL;
    }
    return NULL;
}
