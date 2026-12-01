// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCB8C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC0A88 R_free
#define func_00BCB8C8 ssl3_cleanup_key_block

#include "pes6/https/ssl_lifetime.h"

extern void *memset(void *, int, unsigned int);
extern void func_00BC0A88(void *);


// src: PES6 src/overlays/https/func_00BCB8C8.c func_00BCB8C8
void func_00BCB8C8(SSL *ssl) {
    if (ssl->s3->keyBlock) {
        memset(ssl->s3->keyBlock, 0, ssl->s3->keyBlockLength);
        func_00BC0A88(ssl->s3->keyBlock);
        ssl->s3->keyBlock = 0;
    }
    ssl->s3->keyBlockLength = 0;
}
