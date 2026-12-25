// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_ExecOneSub.c */
/* CRI Sofdec handles: the server step's calls.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfply_TrExecServer(SfdPly *h);

/* The middle of a decoder's round: runs every stage's round once, then the jumping part's round (SFSEE: the part that
   looks after jumping to another place in the movie). sfply_ExecOne calls it on each round while a movie is under way.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_ExecOneSub
void sfply_ExecOneSub(SfdPly *h) {
    sfply_TrExecServer(h);
    SFSEE_ExecServer(h);
}
