// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_TrExecServer.c */
/* CRI Sofdec handles: the elements' server step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Gives every stage of a movie decoder one turn of work, by calling function 2 ("ExecServer", do some work) of each
   stage: the splitter sorts more of the file, the decoders decode more pictures and sound. Out: 0, or the first stage's
   error.
   Runs over and over while a movie plays (from sfply_ExecOneSub, on each round of the decoder).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_TrExecServer
int sfply_TrExecServer(SfdPly *h) {
    return SFTRN_CallTrSetup(h, 2);
}
