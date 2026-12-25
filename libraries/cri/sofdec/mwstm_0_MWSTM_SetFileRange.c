// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_SetFileRange.c */
/* CRI Sofdec file stream: giving it a part of a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Points a movie file reader at a stretch of a file: lets the old file go, ties the reader to the new stretch (`ofst`
   and `nsct`, both counted in 2,048-byte disc blocks), and sets the reader's end at the stretch's end.
   mwsfsvr_StartStream calls it when a movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_SetFileRange
void MWSTM_SetFileRange(AdxStmObj *stm, char *fname, void *dir, int ofst, int nsct) {
    ADXSTM_ReleaseFileNw(stm);
    ADXSTM_BindFileNw(stm, fname, dir, ofst, nsct);
    ADXSTM_SetEos(stm, nsct);
}
