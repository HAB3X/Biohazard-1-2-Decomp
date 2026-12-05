// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BECE80 func_006BC940
#define func_00BECF18 func_006BC9D8
#include "pes6/https/crypto_properties.h"

// src: PES6 src/overlays/https/func_00BECFC8.c func_00BECFC8
s32 func_006BCA88(CryptoObject *object, void **out, const CryptoMethod *method) {
    s32 status;

    if (!object)
        return 0x212;
    if (!object->methodCount)
        return 0x211;
    status = func_00BECF18(object, out, method);
    if (!status)
        return 0;
    status = method->retrieve(out, object);
    if (status)
        return status;
    return func_00BECE80(object, method, *out);
}
