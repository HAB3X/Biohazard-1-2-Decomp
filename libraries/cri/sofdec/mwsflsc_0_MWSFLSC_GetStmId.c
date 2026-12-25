// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_MWSFLSC_GetStmId.c */
/* CRI Sofdec player: a number from its list of files.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

/* Gives the number of the entry at a given place in a player's queue. mwPlyGetSlFname calls it; no code in either
   game calls that.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmId
int MWSFLSC_GetStmId(MwsfdPly *ply, int no) {
    return LSC_GetStmId(ply->lsc, no);
}
