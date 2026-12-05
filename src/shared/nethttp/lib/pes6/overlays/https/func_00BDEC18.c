// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_EXTENSION_set_object.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEC18.c. */

#include "pes6/m2c.h"

M2C_UNK ASN1_OBJECT_free(s32);

s32 OBJ_dup(s32);

// src: PES6 src/overlays/https/func_00BDEC18.c func_00BDEC18
s32 X509_EXTENSION_set_object(s32 *arg0, s32 arg1) {
    if ((arg0 == NULL) || (arg1 == 0)) {
        return 0;
    }
    ASN1_OBJECT_free(*arg0);
    *arg0 = OBJ_dup(arg1);
    return 1;
}
