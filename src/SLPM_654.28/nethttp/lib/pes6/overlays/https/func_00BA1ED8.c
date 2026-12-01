// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA1ED8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA1ED8 buffer_free
#define func_00BC0A88 R_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BC0A88(void *);
typedef struct bio_f_buffer_ctx_struct {
    int ibuf_size;
    int obuf_size;
    char *ibuf;
    int ibuf_len;
    int ibuf_off;
    char *obuf;
    int obuf_len;
    int obuf_off;
} BIO_F_BUFFER_CTX;


// src: PES6 src/overlays/https/func_00BA1ED8.c func_00BA1ED8
int func_00BA1ED8(BIO *a) {
    BIO_F_BUFFER_CTX *b;
    if (a == 0)
        return 0;
    b = (BIO_F_BUFFER_CTX *)a->ptr;
    if (b->ibuf != 0)
        func_00BC0A88((char *)b->ibuf);
    if (b->obuf != 0)
        func_00BC0A88((char *)b->obuf);
    func_00BC0A88((char *)a->ptr);
    a->ptr = (void *)0;
    a->init = 0;
    a->flags = 0;
    return 1;
}
