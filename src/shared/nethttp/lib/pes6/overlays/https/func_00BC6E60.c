// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_RSAPrivateKey. */

/* the donor headers' and sources' names for these */
#define func_00BBF9F0 PK_decode_rsa_private_key
#define func_00BC0210 R_EITEMS_compact
#define func_00BC6730 RSA_free
#define func_00BC67C8 RSA_new
#include "pes6/https/rsa_encoding.h"

// src: PES6 src/overlays/https/func_00BC6E60.c func_00BC6E60
struct rsa_st *d2i_RSAPrivateKey(struct rsa_st **owner, u8 **input, long length) {
    u64 consumed;
    struct rsa_st *rsa = 0;

    if (owner) {
        rsa = *owner;
    }
    if (!rsa) {
        rsa = (struct rsa_st *)func_00BC67C8();
        if (!rsa) {
            goto done;
        }
    }
    if (func_00BBF9F0(((struct HttpsExtendedPropertyContext *)rsa)->parameters, *input, length, &consumed) ||
        func_00BC0210(((struct HttpsExtendedPropertyContext *)rsa)->parameters, 0)) {
        if (!owner || *owner != rsa) {
            func_00BC6730(rsa);
        }
        rsa = 0;
    }
done:
    if (rsa && owner) {
        *owner = rsa;
    }
    return rsa;
}
