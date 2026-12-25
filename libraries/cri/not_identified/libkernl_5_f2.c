// cc: ee-gcc2.96 -O2 -G0 -DSKIP_ASM
/* FILE 2 ONLY | libraries > cri > not identified > libkernl_5_f2.c */
/* CRI Sofdec's movie file reader (MWSTM): stopping it. File 2's copy of File 1's
   libraries/cri/sofdec/mwstm_0_MWSTM_Stop_f1.c, the same function under the same name.
   Written as Digimon World 4's decomp has it (crashbashash/DW4_Decomp, used with the author's permission):
   src/cri/mwstm.c. The bytes were first found in Digital Devil Saga's decomp (Megami-Decomps/dds-decomp, used with
   the owner's permission), src/dds1/sdk/libkernl.c, under the name Exit.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "cri/adxstm.h"

/* Stops a movie's file reader: ADXSTM_Stop ends the reading from the disc, then ADXSTM_ReleaseFile lets the movie file
   go. Nothing in the game calls this copy directly. In: `stm`, the reader.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_Stop
void MWSTM_Stop(AdxStmObj *stm) {
    ADXSTM_Stop(stm);
    ADXSTM_ReleaseFile(stm);
}
