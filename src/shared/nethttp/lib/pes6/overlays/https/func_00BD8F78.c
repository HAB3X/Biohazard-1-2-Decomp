// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSL_SESSION_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8F78.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/session.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
M2C_UNK memset_call(void *, M2C_UNK, M2C_UNK) __asm__("memset");

M2C_UNK SSLCERT_free(s32);

M2C_UNK CRYPTO_free_ex_data(s32, void *, s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(void *);

M2C_UNK R_time_free(s32);

M2C_UNK ssl_cert_free(s32);

M2C_UNK sk_free(s32);

extern s32 D_0071994C;

extern char D_0071F558[];

// src: PES6 src/overlays/https/func_00BD8F78.c func_00BD8F78
void SSL_SESSION_free(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;

    if (R_locked_add(arg0 + 0x98, -1, 0xE, ((void *)D_0071F558), 0x172) <= 0) {
        CRYPTO_free_ex_data(D_0071994C, arg0, arg0 + 0xBC);
        memset_call(arg0 + 8, 0, 8);
        memset_call(arg0 + 0x14, 0, 0x30);
        memset_call(arg0 + 0x48, 0, 0x20);
        temp_a0 = ((SslcSession *)arg0)->time;
        if (temp_a0 != 0) {
            R_time_free(temp_a0);
        }
        temp_a0_2 = ((SslcSession *)arg0)->sess_cert;
        if (temp_a0_2 != 0) {
            ssl_cert_free(temp_a0_2);
        }
        temp_a0_3 = ((SslcSession *)arg0)->peer;
        if (temp_a0_3 != 0) {
            SSLCERT_free(temp_a0_3);
        }
        temp_a0_4 = ((SslcSession *)arg0)->ciphers;
        if (temp_a0_4 != 0) {
            sk_free(temp_a0_4);
        }
        memset_call(arg0, 0, 0xD0);
        R_free(arg0);
    }
}
