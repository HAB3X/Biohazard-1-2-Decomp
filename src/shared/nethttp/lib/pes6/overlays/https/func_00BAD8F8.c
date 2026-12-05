// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: the HTTPS libraries. */
#define func_00BC0E30 R_rand_seed
#define func_00BC1088 R_rand_get_default
#include "pes6/https/byte_source.h"

typedef struct {
    u32 size;
    const void *buffer;
} HttpsInputBuffer;

// src: PES6 src/overlays/https/func_00BAD8F8.c func_00BAD8F8
s32 crypto_sslc_random_seed(void *context, const HttpsInputBuffer *input) {
    func_00BC0E30(func_00BC1088(), input->buffer, input->size);
    return 0;
}
