// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCF568.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_use_PrivateKey: sets this connection's private key, giving it its own certificate set first if it shares the
   context's.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF568.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   error report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the function,
   c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's number). Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "http/ssl_lifetime.h"

typedef struct evp_pkey_st CertInput;

extern Cert *ssl_cert_new(void);

extern void ssl_cert_free(Cert *);

extern int ssl_set_pkey(Cert *, CertInput *);

/* Gives a connection the private key that goes with its certificate. Out: 1, or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by ssl3_send_client_certificate.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCF568.c func_00BCF568
int SSL_use_PrivateKey(SSL *ssl, CertInput *pkey) {
    Cert *c;
    if (!pkey) {
        /* Error report 20/202/35 (SSL): a needed input is missing. */
        ERR_put_error(20, 202, 35, 0, 0);
        return 0;
    }
    if (!ssl->cert || ssl->cert == ssl->ctx->defaultCert) {
        c = ssl_cert_new();
        if (!c) {
            /* Error report 20/202/33 (SSL): out of memory. */
            ERR_put_error(20, 202, 33, 0, 0);
            return 0;
        }
        if (ssl->cert) {
            ssl_cert_free(ssl->cert);
        }
        ssl->cert = c;
    }
    c = ssl->cert;
    return ssl_set_pkey(c, pkey);
}
