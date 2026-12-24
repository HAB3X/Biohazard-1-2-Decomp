// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAE2B8.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_rsa_get_info: accepts property 1 and rejects the others with 0x2722; it returns nothing through value.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/key_object.h"

/* Accepts question number 1 about an RSA record and refuses the rest. Out: 0, or the "not supported" error number.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAE2B8.c func_00BAE2B8
s32 crypto_sslc_rsa_get_info(KeyOwner *owner, s32 property, void *value) {
    return property == 1 ? 0 : 0x2722;
}
