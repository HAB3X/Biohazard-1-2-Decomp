// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD948.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA2B20 BIO_free
#define func_00BA3138 BIO_pop
#define func_00BA31B8 BIO_free_all
#define func_00BAA588 BUF_MEM_free
#define func_00BABE90 SSLCERT_free
#define func_00BAC3B0 SSLCERT_NAME_free
#define func_00BB48D0 EVP_MD_CTX_free
#define func_00BB4FC0 CRYPTO_free_ex_data
#define func_00BC0778 R_locked_add
#define func_00BC0A88 R_free
#define func_00BCD3E8 ssl_cert_free
#define func_00BCD948 SSL_free
#define func_00BCE720 SSL_CTX_free
#define func_00BCEFE8 ssl_clear_cipher_ctx
#define func_00BD8F78 SSL_SESSION_free
#define func_00BD9470 ssl_clear_bad_session
#define func_00BD9638 get_sslc_global
#define func_00BDA010 sk_pop_free
#define func_00BDA038 sk_free

#include "pes6/https/ssl_lifetime.h"

extern ExtraMethods *func_00BD9638(void);
extern int func_00BC0778(int *count, int change, int lock, const char *file, int line);
extern char D_0071DF68[];
extern void func_00BB4FC0(STACK *methods, void *owner, CRYPTO_EX_DATA *data);
extern BIO *func_00BA3138(BIO *bio);
extern int func_00BA2B20(BIO *bio);
extern void func_00BA31B8(BIO *bio);
extern void func_00BAA588(void *);
extern void func_00BDA038(STACK *);
extern void func_00BD9470(SSL *);
extern void func_00BD8F78(void *);
extern void func_00BCEFE8(SSL *);
extern void func_00BDA010(STACK *, void (*freeEntry)(void *));
extern void func_00BABE90(void *);
extern void func_00BAC3B0(void *);
extern void func_00BCD3E8(Cert *);
extern void func_00BB48D0(void *);
extern void func_00BCE720(SSL_CTX *);
extern void func_00BC0A88(void *);


// src: PES6 src/overlays/https/func_00BCD948.c func_00BCD948
void func_00BCD948(SSL *s) {
    STACK *methods = func_00BD9638()->connectionMethods;
    if (func_00BC0778(&s->references, -1, 15, D_0071DF68, 352) > 0)
        return;
    func_00BB4FC0(methods, s, &s->extra);
    if (s->bbio) {
        if (s->bbio == s->wbio)
            s->wbio = func_00BA3138(s->bbio);
        func_00BA2B20(s->bbio);
        s->bbio = 0;
    }
    if (s->rbio)
        func_00BA31B8(s->rbio);
    if (s->wbio && s->wbio != s->rbio)
        func_00BA31B8(s->wbio);
    if (s->initBuffer)
        func_00BAA588(s->initBuffer);
    if (s->cipherList)
        func_00BDA038(s->cipherList);
    if (s->cipherListById)
        func_00BDA038(s->cipherListById);
    if (s->session) {
        func_00BD9470(s);
        func_00BD8F78(s->session);
    }
    func_00BCEFE8(s);
    if (s->peerCertificates)
        func_00BDA010(s->peerCertificates, func_00BABE90);
    if (s->cert)
        func_00BCD3E8(s->cert);
    if (s->additionalData)
        func_00BB48D0(s->additionalData);
    if (s->ctx)
        func_00BCE720(s->ctx);
    if (s->clientCA)
        func_00BDA010(s->clientCA, func_00BAC3B0);
    if (s->method)
        s->method->ssl_free(s);
    func_00BC0A88(s);
}
