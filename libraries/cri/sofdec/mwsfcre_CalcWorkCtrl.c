// cc: ee-gcc2.96 -O2 -G0 -fno-schedule-insns -fno-schedule-insns2
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_CalcWorkCtrl.c */
/* CRI MWSFD: the fixed work sizes of a player. In a file of its own for its compiler setting (no instruction
   scheduling), as LSC_LockCrs and adxm_goto_svr_border have theirs. From Digimon World 4's decomp
   (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfmpv.h"

/* match: this file is built with a compiler setting of its own (its first line), which keeps the two steps below in
   the order the game has them; with the usual setting they swap. */
/* Gives the sizes of two fixed areas every player needs: 16,384 bytes (0x4000) of working room for the movie decoder,
   and 1,792 bytes (0x700) that mwsfcre_CreateSfd takes as well (its use is not shown there). Out: their sum.
   mwPlyCalcWorkSfd and mwsfcre_CreateSfd ask it when the game makes a movie player.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CalcWorkCtrl
int mwsfcre_CalcWorkCtrl(MwsfdCreInf *cprm, int *size_a, int *size_b) {
    *size_a = 0x4000;
    *size_b = 0x700;
    return *size_a + *size_b;
}
