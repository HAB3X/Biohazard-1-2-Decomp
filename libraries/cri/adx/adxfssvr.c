// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxfssvr.c */
/* CRI ADX player: whether the file system server runs.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxfssvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define adxt_fssvr_step adxt_fssvr_enter_cnt
#include "cri/cri_adxt.h"

extern volatile int adxt_fssvr_step;

/* Says whether a round of the library's file work is running right now.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxfssvr.c ADXT_IsActiveFsSvr
int ADXT_IsActiveFsSvr(void) {
    return adxt_fssvr_step != 0;
}
