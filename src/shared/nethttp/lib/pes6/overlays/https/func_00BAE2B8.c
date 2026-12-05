// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: the HTTPS libraries. */
#include "pes6/https/key_object.h"

// src: PES6 src/overlays/https/func_00BAE2B8.c func_00BAE2B8
s32 crypto_sslc_rsa_get_info(KeyOwner *owner, s32 property, void *value) {
    return property == 1 ? 0 : 0x2722;
}
