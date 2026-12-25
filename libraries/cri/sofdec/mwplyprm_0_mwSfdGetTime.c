// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwSfdGetTime.c */
/* CRI Sofdec player: the playing time.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

extern char D_002212E0[];
extern char D_00221310[];

/* Says how far a movie has played, as a count and how many of that count make a second (count / unit is the time in
   seconds). An invalid player, a failed reading or a negative count gives 0 and 1. A failed reading also stores error
   code -309 (the time could not be read). update_movie would ask it through the player's table of functions, but only
   behind a debug check that always answers 0, so the game never does.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwSfdGetTime
void mwSfdGetTime(MwsfdPly *ply, int *count, int *unit) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002212E0 /* "E1122603 mwSfdGetTime; handle is invalid." */);
        *count = 0;
        *unit = 1;
        return;
    }
    if (SFD_GetTime(ply->sfd, count, unit) != 0) {
        MWSFLIB_SetErrCode(-309);
        MWSFSVM_Error(D_00221310 /* "E2006 mwSfdGetTime; can't get time" */);
        *count = 0;
        *unit = 1;
    }
    if (*count < 0) {
        *count = 0;
        *unit = 1;
    }
}
