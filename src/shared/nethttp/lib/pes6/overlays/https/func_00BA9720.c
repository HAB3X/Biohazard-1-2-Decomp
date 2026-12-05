// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: library code: scefd_free. */

/* the donor headers' and sources' names for these */
#define func_0010A978 sceClose
#include "pes6/https/bio_io.h"

// src: PES6 src/overlays/https/func_00BA9720.c func_00BA9720
int scefd_free(BIO *bio) {
    if (!bio) {
        return 0;
    }
    if (bio->shutdown) {
        if (bio->init) {
            func_0010A978(bio->num);
        }
        bio->init = 0;
        bio->flags = 0;
    }
    return 1;
}
