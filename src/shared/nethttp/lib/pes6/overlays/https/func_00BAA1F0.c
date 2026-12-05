// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: library code: sock_free. */

/* the donor headers' and sources' names for these */
#define func_00C04228 sceNetGlueShutdown
#include "pes6/https/bio_io.h"

// src: PES6 src/overlays/https/func_00BAA1F0.c func_00BAA1F0
int sock_free(BIO *bio) {
    if (!bio) {
        return 0;
    }
    if (bio->shutdown) {
        if (bio->init) {
            func_00C04228(bio->num, 2);
            func_00C04228(bio->num, 2);
        }
        bio->init = 0;
        bio->flags = 0;
    }
    return 1;
}
