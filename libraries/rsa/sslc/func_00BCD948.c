// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCD948.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_free: drops a reference to a connection and, with the last, frees its BIOs, buffers, ciphers, session,
   certificates and context reference.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD948.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   BIO: SSL-C's stand-in for a file or a network line, so code reads and writes without caring which; cipher: one way of
   scrambling data with a key (DES, RC2 and RC4 are three); session: the keys agreed with one server, kept so the next
   link can reuse them; reference count: how many parts of the program still use a record; it is freed when that reaches
   0; stack (sk_): SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssl_lifetime.h"

extern ExtraMethods *get_sslc_global(void);

extern int R_locked_add(int *count, int change, int lock, const char *file, int line);

extern char D_0071DF68[];

extern void CRYPTO_free_ex_data(STACK *methods, void *owner, CRYPTO_EX_DATA *data);

extern BIO *BIO_pop(BIO *bio);

extern int BIO_free(BIO *bio);

extern void BIO_free_all(BIO *bio);

extern void BUF_MEM_free(void *);

extern void sk_free(STACK *);

extern void ssl_clear_bad_session(SSL *);

extern void SSL_SESSION_free(void *);

extern void ssl_clear_cipher_ctx(SSL *);

extern void SSLCERT_free(void *);

extern void SSLCERT_NAME_free(void *);

extern void ssl_cert_free(Cert *);

extern void EVP_MD_CTX_free(void *);

extern void SSL_CTX_free(SSL_CTX *);

/* Lets go of a secure connection: counts one user out and, when nobody is left, frees its channels, session, cipher
   lists, certificates and version state.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by sceHTTPSClose.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCD948.c func_00BCD948
void SSL_free(SSL *s) {
    STACK *methods = get_sslc_global()->connectionMethods;
    /* Count one user out, under the library's lock number 15 (the source file and line, 352, go to the lock's own
       checks). Stop while others still use it. */
    if (R_locked_add(&s->references, -1, 15, D_0071DF68, 352) > 0) {
        return;
    }
    /* Free the extra data the program hung on the connection. */
    CRYPTO_free_ex_data(methods, s, &s->extra);
    /* Free the channels: the write buffer (taken out of the write chain first when it is in it), the read channel, and
       the write channel when it is not the same as the read one. */
    if (s->bbio) {
        if (s->bbio == s->wbio) {
            s->wbio = BIO_pop(s->bbio);
        }
        BIO_free(s->bbio);
        s->bbio = 0;
    }
    if (s->rbio) {
        BIO_free_all(s->rbio);
    }
    if (s->wbio && s->wbio != s->rbio) {
        BIO_free_all(s->wbio);
    }
    /* Free the handshake's work area and the two cipher lists. */
    if (s->initBuffer) {
        BUF_MEM_free(s->initBuffer);
    }
    if (s->cipherList) {
        sk_free(s->cipherList);
    }
    if (s->cipherListById) {
        sk_free(s->cipherListById);
    }
    /* Let go of the session (a bad one is first dropped from the store), then free the scrambling records and the
       server's certificates. */
    if (s->session) {
        ssl_clear_bad_session(s);
        SSL_SESSION_free(s->session);
    }
    ssl_clear_cipher_ctx(s);
    if (s->peerCertificates) {
        sk_pop_free(s->peerCertificates, SSLCERT_free);
    }
    /* Let go of our own certificates, the extra fingerprint record, the shared settings (ctx) and the list of accepted
       certificate signers. */
    if (s->cert) {
        ssl_cert_free(s->cert);
    }
    if (s->additionalData) {
        EVP_MD_CTX_free(s->additionalData);
    }
    if (s->ctx) {
        SSL_CTX_free(s->ctx);
    }
    if (s->clientCA) {
        sk_pop_free(s->clientCA, SSLCERT_NAME_free);
    }
    /* Let the version's own code (SSL 2, SSL 3 or TLS 1) free its state, then free the connection record. */
    if (s->method) {
        s->method->ssl_free(s);
    }
    R_free(s);
}
