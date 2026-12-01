// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF310.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BCD378 ssl_cert_new
#define func_00BCD3E8 ssl_cert_free
#define func_00BCF310 SSL_use_certificate
#define func_00BCF6A8 ssl_set_cert

#include "pes6/https/ssl_lifetime.h"
typedef struct x509_st CertInput;
extern void func_00BB3380(int, int, int, char *, int);
extern Cert *func_00BCD378(void);
extern void func_00BCD3E8(Cert *);
extern int func_00BCF6A8(Cert *, CertInput *);

// src: PES6 src/overlays/https/func_00BCF310.c func_00BCF310
int func_00BCF310(SSL *ssl, CertInput *x) {
    Cert *c;
    if (!x) {
        func_00BB3380(20, 199, 35, 0, 0);
        return 0;
    }
    if (!ssl->cert || ssl->cert == ssl->ctx->defaultCert) {
        c = func_00BCD378();
        if (!c) {
            func_00BB3380(20, 199, 33, 0, 0);
            return 0;
        }
        if (ssl->cert)
            func_00BCD3E8(ssl->cert);
        ssl->cert = c;
    }
    c = ssl->cert;
    return func_00BCF6A8(c, x);
}
