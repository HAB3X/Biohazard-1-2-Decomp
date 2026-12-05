// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: HMAC_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5708.c. */

#include "pes6/m2c.h"

/* an HMAC context, as far as this reaches it */
typedef struct {
    /* 0x00 */ s32 md;
    /* 0x04 */ s32 md_ctx;
    /* 0x08 */ s32 i_ctx;
    /* 0x0C */ s32 o_ctx;
} HmacCtx;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

M2C_UNK EVP_MD_CTX_free(s32);

M2C_UNK R_free(s32 *);

// src: PES6 src/overlays/https/func_00BB5708.c func_00BB5708
void HMAC_free(s32 *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;

    temp_a0 = ((HmacCtx *)arg0)->md_ctx;
    if (temp_a0 != 0) {
        EVP_MD_CTX_free(temp_a0);
    }
    temp_a0_2 = ((HmacCtx *)arg0)->i_ctx;
    if (temp_a0_2 != 0) {
        EVP_MD_CTX_free(temp_a0_2);
    }
    temp_a0_3 = ((HmacCtx *)arg0)->o_ctx;
    if (temp_a0_3 != 0) {
        EVP_MD_CTX_free(temp_a0_3);
    }
    memset_call(arg0, 0, 0x58);
    R_free(arg0);
}
