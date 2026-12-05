// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BF5928 func_006C3B18
#include "pes6/https/block_buffer.h"

extern s32 func_00BF5928(HttpsBlockBuffer *buffer, u8 *output, u32 *written, u32 capacity,
                         const u8 *input, u32 length, void *operation);

// src: PES6 src/overlays/https/func_00BE7388.c func_00BE7388
s32 func_006C5580(HttpsBlockBuffer *buffer, u8 *output, u32 *written, u32 capacity,
                  const u8 *input, u32 length, void *operation) {
    return func_00BF5928(buffer, output, written, capacity, input, length, operation);
}
