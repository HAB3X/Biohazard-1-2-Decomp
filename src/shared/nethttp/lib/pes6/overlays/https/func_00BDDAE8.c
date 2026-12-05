// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_STORE_CTX_init.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDAE8.c. */

#include "pes6/m2c.h"

/* the state of a certificate verification, as SSLeay's X509_STORE_CTX starts */
typedef struct {
    /* 0x00 */ s32 ctx;
    /* 0x04 */ s32 current_method;
    /* 0x08 */ s32 cert;
    /* 0x0C */ s32 untrusted;
    /* 0x10 */ s32 depth;
    /* 0x14 */ s32 valid;
    /* 0x18 */ s32 last_untrusted;
    /* 0x1C */ s32 chain;
    /* 0x20 */ s32 error_depth;
    /* 0x24 */ s32 error;
    /* 0x28 */ s32 current_cert;
} StoreCtx;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

extern void CRYPTO_new_ex_data(s32, s32, s32);

extern s32 D_00719AB8;

// src: PES6 src/overlays/https/func_00BDDAE8.c func_00BDDAE8
void X509_STORE_CTX_init(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 *temp_s1;

    temp_s1 = arg0 + 0x2C;
    ((StoreCtx *)arg0)->ctx = arg1;
    ((StoreCtx *)arg0)->cert = arg2;
    ((StoreCtx *)arg0)->current_method = 0;
    ((StoreCtx *)arg0)->valid = 0;
    ((StoreCtx *)arg0)->last_untrusted = 0;
    ((StoreCtx *)arg0)->chain = 0;
    ((StoreCtx *)arg0)->error_depth = 0;
    ((StoreCtx *)arg0)->error = 0;
    ((StoreCtx *)arg0)->current_cert = 0;
    ((StoreCtx *)arg0)->untrusted = arg3;
    ((StoreCtx *)arg0)->depth = 0xA;
    memset_call(temp_s1, 0, 8);
    CRYPTO_new_ex_data(D_00719AB8, arg0, (s32)temp_s1);
}
