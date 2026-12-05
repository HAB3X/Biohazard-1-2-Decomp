// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: the HTTPS libraries. */
#define func_00B9E548 i2t_ASN1_OBJECT_ex
#include "pes6/types.h"

typedef struct {
    u8 reserved00[4];
    void *source;
} HttpsTextReader;

extern s32 func_00B9E548(char *dest, s32 size, void *source);

// src: PES6 src/overlays/https/func_00BDD148.c func_00BDD148
char *X509_NAME_ENTRY_get_oid_buf(HttpsTextReader *reader, char *dest, s32 size) {
    dest[0] = 0;
    return func_00B9E548(dest, size, reader->source) > 0 ? dest : 0;
}
