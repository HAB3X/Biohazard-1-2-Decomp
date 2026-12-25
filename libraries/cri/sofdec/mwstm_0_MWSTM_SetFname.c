// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_SetFname.c */
/* CRI Sofdec file stream: giving it a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Points a movie file reader at the whole of another file, with no end set. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_SetFname
void MWSTM_SetFname(AdxStmObj *stm, char *fname) {
    ADXSTM_ReleaseFileNw(stm);
    ADXSTM_BindFileNw(stm, fname, 0, 0, ADXSTM_NO_MAXSCT);
    ADXSTM_SetEos(stm, ADXSTM_NO_MAXSCT);
}
