// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl2_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA140.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

M2C_UNK R_free(s32 *);

// src: PES6 src/overlays/https/func_00BCA140.c func_00BCA140
void ssl2_free(void *arg0) {
    s32 *temp_a0;
    s32 *temp_a0_2;
    s32 *temp_s0;

    temp_s0 = (s32 *)((SslcConn *)arg0)->s2;
    temp_a0 = ((SslcSsl2State *)temp_s0)->unk_30;
    if (temp_a0 != NULL) {
        R_free(temp_a0);
    }
    temp_a0_2 = ((SslcSsl2State *)temp_s0)->unk_34;
    if (temp_a0_2 != NULL) {
        R_free(temp_a0_2);
    }
    memset_call(temp_s0, 0, 0x130);
    R_free(temp_s0);
    ((SslcConn *)arg0)->s2 = NULL;
}
