// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > x509 > x509_st_ctx.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (x509_st_ctx.c).
   X509_STORE_CTX_set_depth and X509_STORE_CTX_set_error.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/lhash/lhash_2.h"
#include "ssl/crypto/x509/x509_2.h"

/* Sets how long a chain of certificates (each one vouching for the one below, up to one the game trusts) the
   certificate check in this working record accepts.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_st_ctx.c X509_STORE_CTX_set_depth
void X509_STORE_CTX_set_depth(ctx, depth) X509_STORE_CTX *ctx;
int depth;
{
    ctx->depth = depth;
    return;
}

/* Sets the reason a certificate check failed (one of the library's check-reason numbers), in the check's working
   record.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_st_ctx.c X509_STORE_CTX_set_error
void X509_STORE_CTX_set_error(ctx, err) X509_STORE_CTX *ctx;
int err;
{
    ctx->error = err;
}
