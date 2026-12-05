// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: EVP_PKEY_get_DSA.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA890.c. */

#include "pes6/m2c.h"

/* a key pair, as far as this reaches it (SSLeay's EVP_PKEY) */
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ s32 pkey; /* the RSA, DSA or DH key */
    /* 0x10 */ s32 save_parameters;
} EvpPkey;

// src: PES6 src/overlays/https/func_00BBA890.c func_00BBA890
s32 EVP_PKEY_get_DSA(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (arg0 != NULL) {
        var_v0 = ((EvpPkey *)arg0)->pkey;
    }
    return var_v0;
}
