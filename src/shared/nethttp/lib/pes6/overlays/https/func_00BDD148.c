// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_NAME_ENTRY_get_oid_buf. */

#include "pes6/types.h"

typedef struct {
    u8 reserved00[4];
    void *source;
} HttpsTextReader;

extern s32 i2t_ASN1_OBJECT_ex(char *dest, s32 size, void *source);

// src: PES6 src/overlays/https/func_00BDD148.c func_00BDD148
char *X509_NAME_ENTRY_get_oid_buf(HttpsTextReader *reader, char *dest, s32 size) {
    dest[0] = 0;
    return i2t_ASN1_OBJECT_ex(dest, size, reader->source) > 0 ? dest : 0;
}
