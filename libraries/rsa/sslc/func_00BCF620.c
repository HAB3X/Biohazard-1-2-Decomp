// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCF620.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   SSL_CTX_use_certificate: sets the context's default certificate.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF620.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   error report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the function,
   c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's number). Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct x509_st X509;

typedef struct ssl_ctx_st {
    unsigned char reserved_00[160];
    struct cert_st *default_cert;
    unsigned char reserved_a4[28];
} SSL_CTX;

typedef struct cert_st CERT;

extern CERT *ssl_cert_new(void);

extern int ssl_set_cert(CERT *c, X509 *cert);

/* Gives a settings record the certificate its connections show. Out: 1, or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by sceHTTPSOpen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCF620.c func_00BCF620
int SSL_CTX_use_certificate(SSL_CTX *ctx, X509 *cert) {
    CERT *c;
    if (cert == ((void *)0)) {
        /* Error report 20/171/35 (SSL): a needed input is missing. */
        ERR_put_error(20, 171, 3 | 32, (void *)0, 0);
        return 0;
    }
    if (ctx->default_cert == ((void *)0)) {
        c = ssl_cert_new();
        if (c == ((void *)0)) {
            /* Error report 20/171/33 (SSL): out of memory. */
            ERR_put_error(20, 171, 1 | 32, (void *)0, 0);
            return 0;
        }
        ctx->default_cert = c;
    }
    c = ctx->default_cert;
    return ssl_set_cert(c, cert);
}
