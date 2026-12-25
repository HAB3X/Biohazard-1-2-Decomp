// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_FinishStatic.c */
/* CRI Sofdec file stream: ending the part.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* The movie file reader's shut-down step. It has nothing to do. Out: always 0 (done). mwPlyFinishSfdFx calls it when
   the movie library shuts down, after a movie.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_FinishStatic
int MWSTM_FinishStatic(void) {
    return 0;
}
