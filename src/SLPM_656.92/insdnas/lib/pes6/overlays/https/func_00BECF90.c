// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#include "pes6/https/crypto_properties.h"

// src: PES6 src/overlays/https/func_00BECF90.c func_00BECF90
s32 func_006BCA50(CryptoObject *object, const CryptoMethod *method, void *input) {
    if (!object)
        return 0x212;
    if (object->methodCount)
        return 0x20e;
    return method->initialize(object, input);
}
