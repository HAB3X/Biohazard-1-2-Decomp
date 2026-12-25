// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA2C00.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_read.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA2C00.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef struct Bio Bio;

typedef long (*BioCallback)();

typedef struct {
    int type;
    const char *name;
    int (*write)(Bio *, const char *, int);
    s32 (*read)(Bio *, char *, long);
} BioMethod;

extern struct Bio {
    BioMethod *method;
    BioCallback callback;
    void *argument;
    int initialized;
    u8 remaining[0x20];
    unsigned long bytesRead, bytesWritten;
};

extern void ERR_put_error(unsigned long lib, unsigned long operation, unsigned long error, const char *file, int line);

#define BIO_READ_ERROR(reason) ERR_put_error(32, 105, reason, 0, 0)

/* Reads from a data channel, through the kind's own function, telling any watcher function before and after. Out:
   the bytes read; 0 or -1 when nothing came; -2 when the channel cannot read or is not set up.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA2C00.c func_00BA2C00
s32 BIO_read(Bio *bio, char *output, long size) {
    s32 result;
    BioCallback callback;
    if (!bio || !bio->method || !bio->method->read) {
        BIO_READ_ERROR(111);
        return -2;
    }
    callback = bio->callback;
    if (callback && (result = (s32)callback(bio, 2, output, size, 0L, 1L)) <= 0) {
        return result;
    }
    if (!bio->initialized) {
        BIO_READ_ERROR(110);
        return -2;
    }
    result = bio->method->read(bio, output, size);
    if (result > 0) {
        bio->bytesRead += (unsigned long)result;
    }
    if (callback) {
        result = (s32)callback(bio, 0x82, output, size, 0L, (long)result);
    }
    return result;
}
