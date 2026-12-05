// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BBA190 func_006EA090
#define func_00BC7200 func_006F7198
#include "pes6/https/rsa_encoding.h"
#include "pes6/https/der_buffer.h"

// src: PES6 src/overlays/https/func_00BBF920.c func_00BBF920
s32 func_006EF9A8(void *parameters, u8 *output, u64 *written, u64 capacity) {
    return func_00BBA190(0, func_00BC7200(), parameters, output, written, capacity);
}
