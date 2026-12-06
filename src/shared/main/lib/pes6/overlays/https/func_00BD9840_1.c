// cc: ee-gcc2.96 -O2 -G0
/* main: library code (overlays/https). */
#define func_00BBA5E0 create_installed_M2V_pooled_handle_or_zero_candidate
#ifdef VERSION_F2   /* File 2's names for these */
#define release_installed_M2V_handle_or_zero_candidate f2_func_0014FFB0
#endif
#include "pes6/rcom_certificate.h"

extern void func_00BBA5E0(EVP_PKEY *key);

// src: PES6 src/overlays/https/func_00BD9840.c func_00BD9840
void MPVM2V_Create(EVP_PKEY *key) {
    func_00BBA5E0(key);
}

void release_installed_M2V_handle_or_zero_candidate(int hn);

void MPVM2V_Destroy(void *hn) {
    release_installed_M2V_handle_or_zero_candidate(*(int *)((char *)hn + 0x380));
}
