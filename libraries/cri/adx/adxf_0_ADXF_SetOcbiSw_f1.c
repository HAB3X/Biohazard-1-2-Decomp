// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxf_0_ADXF_SetOcbiSw_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#define adxf_dcache_sw adxf_ocbi_fg
#include "cri/cri_adxf.h"

extern int adxf_dcache_sw;

/* Sets whether the library throws away the processor's fast copy of memory around disc reads.
   No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_SetOcbiSw
void ADXF_SetOcbiSw(int sw)  {
    adxf_dcache_sw = sw;
}
