// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_Destroy.c */
/* CRI Sofdec file stream: freeing one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Frees a movie's file reader.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_Destroy
void MWSTM_Destroy(AdxStmObj *stm) {
    ADXSTM_Destroy(stm);
}
