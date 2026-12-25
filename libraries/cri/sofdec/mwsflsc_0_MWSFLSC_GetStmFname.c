// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_MWSFLSC_GetStmFname.c */
/* CRI Sofdec player: a name from its list of files.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

/* Gives the name of the queue entry with a given number. mwPlyGetSlFname calls it; no code in either game calls that.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in mwsflsc_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmFname
char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id) {
    return LSC_GetStmFname(ply->lsc, id);
}
