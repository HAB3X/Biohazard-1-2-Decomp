// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_rsa_get_info: accepts property 1 and rejects the others with 0x2722; it returns nothing through value. */

#include "pes6/https/key_object.h"

// src: PES6 src/overlays/https/func_00BAE2B8.c func_00BAE2B8
s32 crypto_sslc_rsa_get_info(KeyOwner *owner, s32 property, void *value) {
    return property == 1 ? 0 : 0x2722;
}
