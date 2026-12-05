// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: library code: scefd_read. */

/* the donor headers' and sources' names for these */
#define func_0010AD30 sceRead
#define func_001C1AE8 __errno
#define func_00BA28D8 BIO_set_retry_read
#define func_00BA2910 BIO_clear_retry_flags
#define func_00BD7168 SIO_fd_should_retry
#include "pes6/https/bio_io.h"

// src: PES6 src/overlays/https/func_00BA9778.c func_00BA9778
int scefd_read(BIO *bio, char *buffer, int length) {
    int result = 0;

    if (buffer) {
        *func_001C1AE8() = 0;
        result = func_0010AD30(bio->num, buffer, length);
        func_00BA2910(bio);
        if (result <= 0 && func_00BD7168(result)) {
            func_00BA28D8(bio);
        }
    }
    return result;
}
