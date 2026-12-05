// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (evp_lib_iv.c). */
/*
 * EVP_CIPHER_CTX_iv, from crypto/evp/evp_lib.c.
 */

#include <stdio.h>
#include "openbn/sslc-2.1.0/crypto/cryptlib.h"
#include "openbn/sslc-2.1.0/crypto/evp/evp.h"

// src: OPENBN ref/sslc-2.1.0/crypto/evp/evp_lib_iv.c EVP_CIPHER_CTX_iv
unsigned char *EVP_CIPHER_CTX_iv(ctx)
EVP_CIPHER_CTX *ctx; {
    return(ctx->iv);
    }
