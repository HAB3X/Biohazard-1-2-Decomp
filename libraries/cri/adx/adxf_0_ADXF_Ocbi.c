// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_Ocbi.c */
/* CRI ADXF: the data cache.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxf.h"
#include "sdk/libkernl.h"

/* Throws away the processor's fast copy of a stretch of memory, so that what a disc read puts there is seen fresh.
   ADXF_ReadNw32 and adxf_CloseSjStm run it around each read into memory.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_Ocbi
void ADXF_Ocbi(void *base, int length) {
    InvalidDCache(base, (char *)base + length - 1);
}
