// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/diei.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "ico/eekernel.h"

#define EI() __asm__ __volatile__(".word 0x42000038" : : : "memory")

#define MFC0_STATUS(dst) __asm__ __volatile__("mfc0 %0, $12" : "=r"(dst))
#define COP0_STATUS_EIE 0x10000
#define DI() __asm__ __volatile__(".word 0x42000039" : : : "memory")
#define SYNCP() __asm__ __volatile__("sync.p" : : : "memory")

int DIntr(void);


// src: ICO sce/libkernl/diei.c EIntr
int EIntr(void) {
    int eie;
    MFC0_STATUS(eie);
    eie &= COP0_STATUS_EIE;
    EI();
    return eie != 0;
}
