// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_ExecMain.c */
/* CRI ADX on the PS2: the main server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   Words used here: a loop is a stretch of a sound that plays again and again, as music does.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

/* Runs the library's main round once. A game without the library's own jobs calls this from its main loop.
   The game runs it once a frame, 30 times a second (service_stream_volume_ramps), and ADXF_LoadPartitionEx runs it
   while it waits.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_ExecMain
void ADXM_ExecMain(void) {
    SVM_ExecSvrMain();
}
