// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BBA5E0 func_006D1928
#include "pes6/rcom_certificate.h"

extern void func_00BBA5E0(EVP_PKEY *key);

// src: PES6 src/overlays/https/func_00BD9840.c func_00BD9840
void func_006C97D0(EVP_PKEY *key) {
    func_00BBA5E0(key);
}
