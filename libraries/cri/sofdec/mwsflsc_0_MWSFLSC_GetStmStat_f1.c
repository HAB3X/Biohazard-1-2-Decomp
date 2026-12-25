// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwsflsc_0_MWSFLSC_GetStmStat_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

/* Says whether one queue entry is waiting, being read or finished. No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmStat
int MWSFLSC_GetStmStat(MwsfdPly *ply, int id)  {
    return LSC_GetStmStat(ply->lsc, id);
}
