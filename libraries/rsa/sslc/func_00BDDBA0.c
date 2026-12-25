// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDDBA0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_STORE_CTX_cleanup: frees the verified chain and the context's extra data.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDBA0.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   stack (sk_): SSL-C's growable list of pointers; extra data (ex_data): numbered places where the program using the
   library can hang its own values on a record. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssl_records.h"

extern void *memset(void *, int, size_t);

extern void CRYPTO_free_ex_data(STACK *meth, char *obj, CRYPTO_EX_DATA *ad);

extern void X509_free(X509 *a);

extern STACK *D_00719AB8;

/* Empties a chain-checking record: frees the chain it built and its extra data.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by X509_STORE_CTX_free.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDDBA0.c func_00BDDBA0
void X509_STORE_CTX_cleanup(X509_STORE_CTX *ctx) {
    if (ctx->chain != 0) {
        sk_pop_free(ctx->chain, X509_free);
        ctx->chain = (void *)0;
    }
    CRYPTO_free_ex_data(D_00719AB8, (char *)ctx, &ctx->ex_data);
    memset(&ctx->ex_data, 0, sizeof(CRYPTO_EX_DATA));
}
