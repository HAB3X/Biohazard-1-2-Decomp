// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFD_GetReqSvrBdrLib.c */
/* CRI Sofdec server: the word that keeps it out of any player.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Says whether the decoding job has been asked to stay out of every player: 1 when it has. mwPlyExecSvrHndl checks it
   before each player's round.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFD_GetReqSvrBdrLib
int MWSFD_GetReqSvrBdrLib(void) {
    return MWSFLIB_GetLibWorkPtr()->waitingSvr;
}
