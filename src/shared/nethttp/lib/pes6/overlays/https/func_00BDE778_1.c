// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_NAME_get_index_by_NID.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE778.c. */

#include "pes6/types.h"

s32 OBJ_nid2obj(s32);

s32 X509_NAME_get_index_by_OBJ(s32, s32, s32);

// src: PES6 src/overlays/https/func_00BDE778.c func_00BDE778
s32 X509_NAME_get_index_by_NID(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    temp_v0 = OBJ_nid2obj(arg1);
    if (temp_v0 == 0) {
        return -2;
    }
    return X509_NAME_get_index_by_OBJ(arg0, temp_v0, arg2);
}
