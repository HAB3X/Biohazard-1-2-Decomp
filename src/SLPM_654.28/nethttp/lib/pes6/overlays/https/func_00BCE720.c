// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE720.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BABE90 SSLCERT_free
#define func_00BAC3B0 SSLCERT_NAME_free
#define func_00BAC808 SSLCERT_STORE_free
#define func_00BB4FC0 CRYPTO_free_ex_data
#define func_00BB6148 lh_free
#define func_00BC0778 R_locked_add
#define func_00BC0A88 R_free
#define func_00BCD3E8 ssl_cert_free
#define func_00BCE720 SSL_CTX_free
#define func_00BD93A0 SSL_CTX_flush_sessions
#define func_00BD9638 get_sslc_global
#define func_00BDA010 sk_pop_free
#define func_00BDA038 sk_free

#include "pes6/https/ssl_lifetime.h"

extern ExtraMethods *func_00BD9638(void);
extern int func_00BC0778(int *count, int change, int lock, const char *file, int line);
extern char D_0071E0E0[];
extern void func_00BB4FC0(STACK *methods, void *owner, CRYPTO_EX_DATA *data);
extern void func_00BDA038(STACK *);
extern void func_00BDA010(STACK *, void (*freeEntry)(void *));
extern void func_00BABE90(void *);
extern void func_00BAC3B0(void *);
extern void func_00BCD3E8(Cert *);
extern void func_00BC0A88(void *);
extern void func_00BD93A0(SSL_CTX *, int);
extern void func_00BB6148(void *);
extern void func_00BAC808(void *);


// src: PES6 src/overlays/https/func_00BCE720.c func_00BCE720
void func_00BCE720(SSL_CTX *ctx) {
    STACK *methods = func_00BD9638()->contextMethods;
    if (!ctx)
        return;
    if (func_00BC0778(&ctx->references, -1, 12, D_0071E0E0, 1493) > 0)
        return;
    func_00BB4FC0(methods, ctx, &ctx->extra);
    if (ctx->sessions) {
        func_00BD93A0(ctx, 0);
        func_00BB6148(ctx->sessions);
    }
    if (ctx->certStore)
        func_00BAC808(ctx->certStore);
    if (ctx->cipherList)
        func_00BDA038(ctx->cipherList);
    if (ctx->cipherListById)
        func_00BDA038(ctx->cipherListById);
    if (ctx->defaultCert)
        func_00BCD3E8(ctx->defaultCert);
    if (ctx->clientCA)
        func_00BDA010(ctx->clientCA, func_00BAC3B0);
    if (ctx->extraCerts)
        func_00BDA010(ctx->extraCerts, func_00BABE90);
    func_00BC0A88(ctx);
}
