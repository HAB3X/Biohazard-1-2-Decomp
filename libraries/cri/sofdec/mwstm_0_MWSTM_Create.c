// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_Create.c */
/* CRI Sofdec file stream: creating one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Makes the file reader (MWSTM, CRI's movie file reader, built on the ADX library's disc reader) that fetches a movie
   from the disc into a pipe (CRI's holder for data passing from one part to the next). Out: the reader's record, 0 when
   none can be made. mwPlyCreateSofdec calls it when the game makes its movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_Create
AdxStmObj *MWSTM_Create(SfdSj *sj) {
    return ADXSTM_Create(sj, 0);
}
