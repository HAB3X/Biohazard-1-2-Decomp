// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA2C00.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_read.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA2C00.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - watcher function (callback): a function handed in by the caller for the library to call at certain steps.
   Longer explanations: libraries/README.md.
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

/* Reads up to `size` bytes from a data channel, through its kind's own read function. A watcher function, when there
   is one, is told before (and can stop the read) and after (and can change the answer). Out: the bytes read; 0 or
   -1 when nothing came; -2 when the channel cannot read or is not set up.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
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
