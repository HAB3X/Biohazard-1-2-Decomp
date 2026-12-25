// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCE720.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   SSL_CTX_free: drops a reference to a context and, with the last, flushes its session cache and frees what it
   holds.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE720.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three); session: the keys agreed with one server,
   kept so the next link can reuse them; reference count: how many parts of the program still use a record; it is freed
   when that reaches 0; stack (sk_): SSL-C's growable list of pointers; LHASH: SSL-C's hash table, which grows and
   shrinks as entries come and go. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssl_lifetime.h"

extern ExtraMethods *get_sslc_global(void);

extern int R_locked_add(int *count, int change, int lock, const char *file, int line);

extern char D_0071E0E0[];

extern void CRYPTO_free_ex_data(STACK *methods, void *owner, CRYPTO_EX_DATA *data);

extern void sk_free(STACK *);

extern void SSLCERT_free(void *);

extern void SSLCERT_NAME_free(void *);

extern void ssl_cert_free(Cert *);

extern void SSL_CTX_flush_sessions(SSL_CTX *, int);

extern void lh_free(void *);

extern void SSLCERT_STORE_free(void *);

/* Lets go of a secure-connection settings record: counts one user out and, when nobody is left, frees its saved
   sessions, certificate store, lists and keys.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by SSL_free and sceHTTPSClose.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCE720.c func_00BCE720
void SSL_CTX_free(SSL_CTX *ctx) {
    STACK *methods = get_sslc_global()->contextMethods;
    if (!ctx) {
        return;
    }
    /* Count one user out, under the library's lock number 12 (the source file and line, 1493, go to the lock's own
       checks). Stop while others still use it. */
    if (R_locked_add(&ctx->references, -1, 12, D_0071E0E0, 1493) > 0) {
        return;
    }
    /* Free the extra data hung on the record, then every stored session (flushed, then their table). */
    CRYPTO_free_ex_data(methods, ctx, &ctx->extra);
    if (ctx->sessions) {
        SSL_CTX_flush_sessions(ctx, 0);
        lh_free(ctx->sessions);
    }
    /* Free the store of trusted certificates, both cipher lists, the default certificates, the list of accepted
       certificate signers and the extra certificates, then the record. */
    if (ctx->certStore) {
        SSLCERT_STORE_free(ctx->certStore);
    }
    if (ctx->cipherList) {
        sk_free(ctx->cipherList);
    }
    if (ctx->cipherListById) {
        sk_free(ctx->cipherListById);
    }
    if (ctx->defaultCert) {
        ssl_cert_free(ctx->defaultCert);
    }
    if (ctx->clientCA) {
        sk_pop_free(ctx->clientCA, SSLCERT_NAME_free);
    }
    if (ctx->extraCerts) {
        sk_pop_free(ctx->extraCerts, SSLCERT_free);
    }
    R_free(ctx);
}
