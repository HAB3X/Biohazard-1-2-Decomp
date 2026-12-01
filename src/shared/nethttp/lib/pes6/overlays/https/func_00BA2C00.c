// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA2C00.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA2C00 BIO_read
#define func_00BB3380 ERR_put_error

#include "pes6/types.h"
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
extern void func_00BB3380(unsigned long lib, unsigned long operation, unsigned long error,
                          const char *file, int line);
#define BIO_READ_ERROR(reason) func_00BB3380(32, 105, reason, 0, 0)

// src: PES6 src/overlays/https/func_00BA2C00.c func_00BA2C00
s32 func_00BA2C00(Bio *bio, char *output, long size) {
    s32 result;
    BioCallback callback;
    if (!bio || !bio->method || !bio->method->read) {
        BIO_READ_ERROR(111);
        return -2;
    }
    callback = bio->callback;
    if (callback && (result = (s32)callback(bio, 2, output, size, 0L, 1L)) <= 0)
        return result;
    if (!bio->initialized) {
        BIO_READ_ERROR(110);
        return -2;
    }
    result = bio->method->read(bio, output, size);
    if (result > 0)
        bio->bytesRead += (unsigned long)result;
    if (callback)
        result = (s32)callback(bio, 0x82, output, size, 0L, (long)result);
    return result;
}
