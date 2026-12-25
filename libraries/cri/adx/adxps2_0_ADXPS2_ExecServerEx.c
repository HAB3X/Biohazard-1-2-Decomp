// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_ExecServerEx.c */
/* CRI ADX on the PS2: running the servers.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"
#include "cri/cri_adxt.h"

extern int adxps2_server_busy;

/* Runs the sound round and the file round once, unless they are already running. Out: 0.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXPS2_ExecServerEx
int ADXPS2_ExecServerEx(void) {
    if (adxps2_server_busy == 0) {
        adxps2_server_busy = 1;
        ADXT_ExecServer();
        ADXT_ExecFsSvr();
        adxps2_server_busy = 0;
    }
    return 0;
}
