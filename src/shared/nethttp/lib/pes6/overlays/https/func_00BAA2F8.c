// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: library code: sock_write. */

/* the donor headers' and sources' names for these */
#define func_00BA28E8 BIO_set_retry_write
#define func_00BA2910 BIO_clear_retry_flags
#define func_00BD7200 SIO_sock_should_retry
#define func_00C03F20 sceNetGlueSend
#define func_00C043E8 __sceNetGlueErrnoLoc
#include "pes6/https/bio_io.h"

// src: PES6 src/overlays/https/func_00BAA2F8.c func_00BAA2F8
int sock_write(BIO *bio, const char *buffer, int length) {
    int result = 0;

    *func_00C043E8() = 0;
    result = func_00C03F20(bio->num, buffer, length, 0);
    func_00BA2910(bio);
    if (result <= 0 && func_00BD7200(result)) {
        func_00BA28E8(bio);
    }
    return result;
}
