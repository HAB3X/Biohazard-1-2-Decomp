// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl3_tmp_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC458.c. */

/* the donor headers' and sources' names for these */
#define func_00BCB8C8 ssl3_cleanup_key_block
#define func_00BCC458 ssl3_tmp_free
#include "pes6/https/ssl_lifetime.h"

extern struct X509_name_st;

extern void DH_free(DH *key);
extern void SSLCERT_NAME_free(struct X509_name_st *name);
extern void sk_pop_free(STACK *stack, void (*freeEntry)());

// src: PES6 src/overlays/https/func_00BCC458.c func_00BCC458
void func_00BCC458(SSL *ssl) {
    func_00BCB8C8(ssl);
    if (ssl->s3->temporaryDH) {
        DH_free(ssl->s3->temporaryDH);
        ssl->s3->temporaryDH = 0;
    }
    if (ssl->s3->caNames) {
        sk_pop_free(ssl->s3->caNames, SSLCERT_NAME_free);
        ssl->s3->caNames = 0;
    }
}
