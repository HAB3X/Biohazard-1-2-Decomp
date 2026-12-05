// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_RSAPublicKey. */

/* the donor headers' and sources' names for these */
#define func_00BBF920 PK_encode_rsa_public_key
#include "pes6/https/rsa_encoding.h"

// src: PES6 src/overlays/https/func_00BC6F30.c func_00BC6F30
s32 i2d_RSAPublicKey(struct rsa_st *rsa, u8 **output) {
    u64 written;
    s32 length = -1;

    if (!func_00BBF920(((struct HttpsExtendedPropertyContext *)rsa)->parameters, 0, &written, 0)) {
        length = (s32)written;
        if (output &&
            func_00BBF920(((struct HttpsExtendedPropertyContext *)rsa)->parameters, *output, &written, written)) {
            length = -1;
        }
    }
    return length;
}
