// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BA0E28 func_006D17C0
#define func_00BA1820 func_006D21B8
#include "pes6/https/der_buffer.h"

typedef struct {
    u8 reserved00[0x10];
    void *value;
} DerOutputContext;

extern u64 func_00BA1820(void *value);
extern s32 func_00BA0E28(void *value, void *output, u64 *written, u64 capacity);

// src: PES6 src/overlays/https/func_00BB9180.c func_00BB9180
s32 func_006E9170(void *context, void *output, u64 *written, u64 capacity) {
    DerOutputContext *writer = context;
    u64 length = func_00BA1820(writer->value);

    if (written)
        *written = length;
    if (!output)
        return 0;
    return func_00BA0E28(writer->value, output, written, capacity);
}
