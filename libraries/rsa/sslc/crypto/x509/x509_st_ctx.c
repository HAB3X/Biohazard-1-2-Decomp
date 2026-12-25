// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > x509 > x509_st_ctx.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (x509_st_ctx.c).
   X509_STORE_CTX_set_depth and X509_STORE_CTX_set_error.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/lhash/lhash_2.h"
#include "ssl/crypto/x509/x509_2.h"

/* Sets how long a chain of certificates the checker accepts.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_st_ctx.c X509_STORE_CTX_set_depth
void X509_STORE_CTX_set_depth(ctx, depth) X509_STORE_CTX *ctx;
int depth;
{
    ctx->depth = depth;
    return;
}

/* Sets the reason a certificate check failed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_st_ctx.c X509_STORE_CTX_set_error
void X509_STORE_CTX_set_error(ctx, err) X509_STORE_CTX *ctx;
int err;
{
    ctx->error = err;
}
