// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl3_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC268.c. */

/* the donor headers' and sources' names for these */
#define func_00BCC458 ssl3_tmp_free
#include "pes6/m2c.h"
#include "pes6/https/ssl_lifetime.h"
#include "nethttp/sslc/ssl_obj.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

M2C_UNK EVP_MD_CTX_free(s32);

M2C_UNK R_free(s32 *);

// src: PES6 src/overlays/https/func_00BCC268.c func_00BCC268
void ssl3_free(SSL *arg0) {
    s32 *temp_a0;
    s32 *temp_v0_3;
    s32 *temp_v0_4;
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = ((SslcConn *)arg0)->s3->finish_dgst1;
    if (temp_v0 != 0) {
        EVP_MD_CTX_free(temp_v0);
    }
    temp_v0_2 = ((SslcConn *)arg0)->s3->finish_dgst2;
    if (temp_v0_2 != 0) {
        EVP_MD_CTX_free(temp_v0_2);
    }
    temp_v0_3 = ((SslcConn *)arg0)->s3->unk_94;
    if (temp_v0_3 != NULL) {
        R_free(temp_v0_3);
    }
    temp_v0_4 = ((SslcConn *)arg0)->s3->unk_AC;
    if (temp_v0_4 != NULL) {
        R_free(temp_v0_4);
    }
    temp_a0 = ((SslcConn *)arg0)->s3->unk_C8;
    if (temp_a0 != NULL) {
        R_free(temp_a0);
    }
    func_00BCC458(arg0);
    memset_call((s32 *)((SslcConn *)arg0)->s3, 0, 0x198);
    R_free((s32 *)((SslcConn *)arg0)->s3);
    ((SslcConn *)arg0)->s3 = NULL;
}
