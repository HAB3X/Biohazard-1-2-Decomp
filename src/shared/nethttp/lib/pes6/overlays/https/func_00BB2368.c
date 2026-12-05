// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: DSA_free_internal.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2368.c. */

#include "pes6/m2c.h"

/* a DSA key, in SSLeay's layout */
typedef struct {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s32 p;
    /* 0x10 */ s32 q;
    /* 0x14 */ s32 g;
    /* 0x18 */ s32 pub_key;
    /* 0x1C */ s32 priv_key;
    /* 0x20 */ s32 kinv;
    /* 0x24 */ s32 r;
    /* 0x28 */ s32 flags;
    /* 0x2C */ s32 method_mont_p;
    /* 0x30 */ s32 references;
} DsaKey;

extern void BN_clear_free(s32);

M2C_UNK BN_MONT_CTX_free(s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(void *);

extern char D_0071C160[];

// src: PES6 src/overlays/https/func_00BB2368.c func_00BB2368
void DSA_free_internal(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_8;

    if (arg0 != NULL) {
        if (R_locked_add(arg0 + 0x30, -1, 8, ((void *)D_0071C160), 0x45) <= 0) {
            temp_a0 = ((DsaKey *)arg0)->p;
            if (temp_a0 != 0) {
                BN_clear_free(temp_a0);
            }
            temp_a0_2 = ((DsaKey *)arg0)->q;
            if (temp_a0_2 != 0) {
                BN_clear_free(temp_a0_2);
            }
            temp_a0_3 = ((DsaKey *)arg0)->g;
            if (temp_a0_3 != 0) {
                BN_clear_free(temp_a0_3);
            }
            temp_a0_4 = ((DsaKey *)arg0)->pub_key;
            if (temp_a0_4 != 0) {
                BN_clear_free(temp_a0_4);
            }
            temp_a0_5 = ((DsaKey *)arg0)->priv_key;
            if (temp_a0_5 != 0) {
                BN_clear_free(temp_a0_5);
            }
            temp_a0_6 = ((DsaKey *)arg0)->kinv;
            if (temp_a0_6 != 0) {
                BN_clear_free(temp_a0_6);
            }
            temp_a0_7 = ((DsaKey *)arg0)->r;
            if (temp_a0_7 != 0) {
                BN_clear_free(temp_a0_7);
            }
            temp_a0_8 = ((DsaKey *)arg0)->method_mont_p;
            if (temp_a0_8 != 0) {
                BN_MONT_CTX_free(temp_a0_8);
            }
            R_free(arg0);
        }
    }
}
