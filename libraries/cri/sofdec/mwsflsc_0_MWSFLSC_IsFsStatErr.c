// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_MWSFLSC_IsFsStatErr.c */
/* CRI Sofdec player: whether its list of files has failed.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/lsc.h"

/* Says whether a file queue has failed (its state is 3, failed). Out: 1 when it has. mwsfd_CheckFsErr asks it during
   the movie library's regular job, while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c MWSFLSC_IsFsStatErr
int MWSFLSC_IsFsStatErr(LscObj *lsc) {
    return LSC_GetStat(lsc) == LSC_STAT_ERROR;
}
