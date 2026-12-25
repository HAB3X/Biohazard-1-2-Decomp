// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_006E4B40.c */
/* netdnas: SSL-C's accessor for a cipher context's cipher. Syphon Filter's decomp matched the same bytes under a
   name from its own library; that name does not fit this code.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

/* Gives the scrambling method a working record is using. SSL-C's EVP_CIPHER_CTX_cipher: the disc check's list of names
   it shares with the secure web program (netdnas.lib.txt) gives EVP_CIPHER_CTX_cipher this address. That list already
   holds the name, so the C keeps the address name.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/medius/medius_17.c GetCodecType
EVP_CIPHER *func_006E4B40(EVP_CIPHER_CTX *ctx) {
    return ctx->cipher;
}
