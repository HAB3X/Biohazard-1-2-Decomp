// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BCE720.c */
/* netdnas: drops one reference to an SSL context and, when none is left, frees its session cache, certificate store,
   cipher lists, default certificate, client CA names and extra certificates. The source path is ./ssl/ssl_lib.c. SSL-C
   2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE720.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - session: one secure connection's agreed keys, kept so a later connection can reuse them.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006F0A40 func_006E0178
#define D_006DC358 func_006CBA90
#define D_006DC878 func_006CBFB0
#define func_006DCCD0 func_006CC408
#define func_006E5488 func_006D4BC0
#define func_006E6138 func_006D5870
#define func_006F0730 func_006DFE68
#define func_00708FB8 func_006F86F0
#define func_00709250 func_006F8988
#define func_00709C28 func_006F9360
#define func_00709C50 func_006F9388
#define D_00777F50 f2_D_0074E250
#endif

#include "ssl/netdnas_sslc.h"
#include "http/ssl_lifetime.h"

extern ExtraMethods *func_00709250(void);
extern void func_006E5488(STACK *methods, void *owner, CRYPTO_EX_DATA *data); /* likely CRYPTO_free_ex_data */
extern void D_006DC878(void *name);                                           /* likely X509_NAME_free */
extern void func_006DCCD0(void *store);                                       /* likely X509_STORE_free */
extern void func_00708FB8(SSL_CTX *ctx, int time);                            /* likely SSL_CTX_flush_sessions */
extern char D_00777F50[];                                                     /* "./ssl/../ssl/ssl_lib.c" */

/* Lets go of a secure-connection settings record (the shared settings each connection is made from). The record counts
   its users: this takes one away and stops while any is left. Then it frees the record's extra data, empties and frees
   its saved sessions, and frees its store of trusted certificates, its two lists of allowed scrambling choices, its
   default certificate record, its list of accepted certificate signers, its extra certificates and the record itself.
   Likely library name: SSL_CTX_free (SSLeay's ssl_lib.c function frees the same parts in this order).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
