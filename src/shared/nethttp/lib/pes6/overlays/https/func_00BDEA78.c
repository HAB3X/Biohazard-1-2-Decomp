// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_EXTENSION_create_by_NID.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEA78.c. */

#include "pes6/m2c.h"

extern void ERR_put_error(s32, s32, s32, s32, s32);

M2C_UNK ASN1_OBJECT_free(s32);

s32 OBJ_nid2obj(s32);

s32 X509_EXTENSION_create_by_OBJ(s32, s32, s32, s32);

// src: PES6 src/overlays/https/func_00BDEA78.c func_00BDEA78
s32 X509_EXTENSION_create_by_NID(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0_2 = OBJ_nid2obj(arg1);
    if (temp_v0_2 == 0) {
        ERR_put_error(0xB, 0xDD, 0xA3, 0, 0);
        return 0;
    }
    temp_v0 = X509_EXTENSION_create_by_OBJ(arg0, temp_v0_2, arg2, arg3);
    if (temp_v0 == 0) {
        ASN1_OBJECT_free(temp_v0_2);
    }
    return temp_v0;
}
