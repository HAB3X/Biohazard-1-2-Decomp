// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BADA68_1.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_rsa_public_decrypt: RSA public-key decryption through RCOM's PK layer.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/key_object.h"

/* Undoes a private-key step with an RSA public key. Out: 0, or an error number.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BADA68.c func_00BADA68
s32 crypto_sslc_rsa_public_decrypt(KeyOwner *owner, const u8 *input, u32 length, u8 *output, u32 *written) {
    return PK_pub_dec(owner->key, output, written, 0xffffffffU, input, length, 0);
}
