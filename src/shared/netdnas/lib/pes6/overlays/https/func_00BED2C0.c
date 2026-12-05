// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BED248 func_0071C330
#define func_00BF5CC0 func_00728370
#include "pes6/https/crypto_parameters.h"

// src: PES6 src/overlays/https/func_00BED2C0.c func_00BED2C0
s32 func_0071C3A8(CryptoObject *object, void **copy, const void *input, u32 size) {
    s32 status = func_00BED248(object, copy, size);

    if (status)
        return status;
    func_00BF5CC0(*copy, input, size);
    return 0;
}
