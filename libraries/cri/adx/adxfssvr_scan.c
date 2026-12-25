// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxfssvr_scan.c */
/* CRI ADX player: the file system server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxfssvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef VERSION_F2    /* File 2 lists ADXT_ExecFsSvr itself */
#define ADXT_ExecFsSvr func_00129D60
#endif
#include "cri/cri_adxt.h"

/* Does one round of the sound library's file work.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxfssvr.c ADXT_ExecFsServer
void ADXT_ExecFsServer(void) {
    ADXT_ExecFsSvr();
}
