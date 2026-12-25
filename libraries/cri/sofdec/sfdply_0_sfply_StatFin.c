// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_StatFin.c */
/* CRI Sofdec handles: the step of an ended movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* A decoder's round for a movie that has ended (state 6): it stays ended. Out: the same state. sfply_ExecOne runs it on
   each round after the end.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_StatFin
int sfply_StatFin(SfdPly *h) {
    return h->stat;
}
