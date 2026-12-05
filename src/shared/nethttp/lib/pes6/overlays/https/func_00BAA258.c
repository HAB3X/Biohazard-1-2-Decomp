// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: library code: sock_read. */

/* the donor headers' and sources' names for these */
#define func_00BA28D8 BIO_set_retry_read
#define func_00BA2910 BIO_clear_retry_flags
#define func_00BD7200 SIO_sock_should_retry
#define func_00C04080 sceNetGlueRecv
#define func_00C043E8 __sceNetGlueErrnoLoc
#include "pes6/https/bio_io.h"

// src: PES6 src/overlays/https/func_00BAA258.c func_00BAA258
int sock_read(BIO *bio, char *buffer, int length) {
    int result = 0;

    if (buffer) {
        *func_00C043E8() = 0;
        result = func_00C04080(bio->num, buffer, length, 0);
        func_00BA2910(bio);
        if (result <= 0 && func_00BD7200(result)) {
            func_00BA28D8(bio);
        }
    }
    return result;
}
