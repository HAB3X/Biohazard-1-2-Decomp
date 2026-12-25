// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlySetLimitTime.c */
/* CRI Sofdec player: the time limit.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

#define SFD_COND_LIMIT_TIME 54

extern char D_00221168[];

/* Sets a movie player's time limit in seconds; the decoder takes it in thousandths of a second. CRI's name says only
   "limit time"; what the decoder does with it is not known yet. An invalid player is reported as an error. No code in
   either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetLimitTime
void mwPlySetLimitTime(MwsfdPly *ply, int sec) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221168 /* "E1122625: mwPlySetLimitTime: handle is invalid." */);
        return;
    }
    MWSFD_SetCond(ply, SFD_COND_LIMIT_TIME, sec * 1000);
}
