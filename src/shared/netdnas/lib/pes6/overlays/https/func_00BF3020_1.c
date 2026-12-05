// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BE4848 func_007137B8
#define func_00BE6610 func_007154C8
#define func_00BE6648 func_00715500
#include "pes6/https/cipher_blocks.h"

extern s32 func_00BE6610(void *context), func_00BE6648(void *random);

// src: PES6 src/overlays/https/func_00BF3020.c func_00BF3020
s32 func_00722330(TransformWrapper *context, u8 *output, u32 *written, u32 capacity,
                  const u8 *input, u32 size, void *random, void *options) {
    s32 status = func_00BE6610(context);
    if (status == 0) {
        status = func_00BE6648(random);
        if (status)
            return status;
        return func_00BE4848(context, output, written, capacity, input, size, random, options);
    }
    return status;
}
