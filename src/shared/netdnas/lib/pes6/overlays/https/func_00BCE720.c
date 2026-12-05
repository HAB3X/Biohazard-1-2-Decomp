// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* netdnas: drops one reference to an SSL context and, when none is left, frees its session cache, certificate store,
   cipher lists, default certificate, client CA names and extra certificates. The source path is ./ssl/ssl_lib.c. SSL-C
   2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE720.c. */
#include "netdnas_sslc.h"
#include "pes6/https/ssl_lifetime.h"

extern ExtraMethods *func_00709250(void);
extern void func_006E5488(STACK *methods, void *owner, CRYPTO_EX_DATA *data); /* likely CRYPTO_free_ex_data */
extern void D_006DC878(void *name);                                           /* likely X509_NAME_free */
extern void func_006DCCD0(void *store);                                       /* likely X509_STORE_free */
extern void func_00708FB8(SSL_CTX *ctx, int time);                            /* likely SSL_CTX_flush_sessions */
extern char D_00777F50[];                                                     /* "./ssl/../ssl/ssl_lib.c" */

/* likely: SSL_CTX_free (high; SSLeay's ssl_lib.c function: counted release, flush sessions, then each owned member) */
// src: PES6 src/overlays/https/func_00BCE720.c func_00BCE720
void func_006FE6D8(SSL_CTX *ctx) {
    STACK *methods = func_00709250()->contextMethods;
    if (!ctx) {
        return;
    }
    if (func_006F0730(&ctx->references, -1, 12, D_00777F50, 1493) > 0) {
        return;
    }
    func_006E5488(methods, ctx, &ctx->extra);
    if (ctx->sessions) {
        func_00708FB8(ctx, 0);
        func_006E6138(ctx->sessions);
    }
    if (ctx->certStore) {
        func_006DCCD0(ctx->certStore);
    }
    if (ctx->cipherList) {
        func_00709C50(ctx->cipherList);
    }
    if (ctx->cipherListById) {
        func_00709C50(ctx->cipherListById);
    }
    if (ctx->defaultCert) {
        func_006FD3A0(ctx->defaultCert);
    }
    if (ctx->clientCA) {
        func_00709C28(ctx->clientCA, D_006DC878);
    }
    if (ctx->extraCerts) {
        func_00709C28(ctx->extraCerts, D_006DC358);
    }
    func_006F0A40(ctx);
}
