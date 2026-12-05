// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: PK_CTX_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBDD68.c. */

/* the donor headers' and sources' names for these */
#define func_00BBFDA0 R_EITEMS_free
#define func_00BC0A88 R_free
#include "pes6/types.h"
#include "pes6/https/key_object.h"

// src: PES6 src/overlays/https/func_00BBDD68.c func_00BBDD68
void PK_CTX_free(KeyObject *key) {
    const KeyMethods *methods = key->methods;
    if (methods) {
        methods->destroy(key);
    }
    if (key->parameters) {
        func_00BBFDA0(key->parameters);
    }
    if (key->flags & 1) {
        func_00BC0A88(key);
    }
}
