// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxf_0_ADXF_LoadPartition_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/cri_adxf.h"

/* Loads an AFS archive's table of contents and waits for it, with no folder record given.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartition
int ADXF_LoadPartition(int ptid, const char *fname, AdxfPtInfo *ptinfo)  {
    return ADXF_LoadPartitionEx(ptid, fname, 0, ptinfo);
}
