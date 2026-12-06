// cc: ee-gcc2.96 -O2 -G0
/* main: library code (overlays/https). */
#define func_00BBA5E0 invoke_installed_M2V_shutdown_noop_or_zero_candidate
#include "pes6/rcom_certificate.h"

extern void func_00BBA5E0(EVP_PKEY *key);

// src: PES6 src/overlays/https/func_00BD9840.c func_00BD9840
void MPVM2V_Finish(EVP_PKEY *key) {
    func_00BBA5E0(key);
}
