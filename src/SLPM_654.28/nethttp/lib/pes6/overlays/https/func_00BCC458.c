// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC458.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC3B0 SSLCERT_NAME_free
#define func_00BB1A28 DH_free
#define func_00BCB8C8 ssl3_cleanup_key_block
#define func_00BCC458 ssl3_tmp_free
#define func_00BDA010 sk_pop_free

#include "pes6/https/ssl_lifetime.h"

extern struct X509_name_st;

extern void func_00BB1A28(DH *key);
extern void func_00BAC3B0(struct X509_name_st *name);
extern void func_00BDA010(STACK *stack, void (*freeEntry)());


// src: PES6 src/overlays/https/func_00BCC458.c func_00BCC458
void func_00BCC458(SSL *ssl) {
    func_00BCB8C8(ssl);
    if (ssl->s3->temporaryDH) {
        func_00BB1A28(ssl->s3->temporaryDH);
        ssl->s3->temporaryDH = 0;
    }
    if (ssl->s3->caNames) {
        func_00BDA010(ssl->s3->caNames, func_00BAC3B0);
        ssl->s3->caNames = 0;
    }
}
