// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwsflsc_0_MWSFLSC_GetStat_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

/* Gives the state of a player's file queue: 0 stopped, 1 waiting, 2 reading, 3 failed. No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStat
int MWSFLSC_GetStat(MwsfdPly *ply)  {
    return LSC_GetStat(ply->lsc);
}
