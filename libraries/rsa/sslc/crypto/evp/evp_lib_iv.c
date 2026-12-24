// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > evp > evp_lib_iv.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (evp_lib_iv.c).
   EVP_CIPHER_CTX_iv: the context's current IV.
   Games: File 1 JP/US + File 2 only. Versions: Japanese. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/evp/evp_2.h"

// src: OPENBN ref/sslc-2.1.0/crypto/evp/evp_lib_iv.c EVP_CIPHER_CTX_iv
unsigned char *EVP_CIPHER_CTX_iv(ctx)
EVP_CIPHER_CTX *ctx;
{
    return (ctx->iv);
}
