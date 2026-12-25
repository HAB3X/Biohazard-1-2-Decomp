// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_ExecVint.c */
/* CRI ADX on the PS2: the vertical blank interrupt.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

/* Does what the library needs at each screen refresh; see ADXPS2_ExecVint.
   The game runs it at every screen refresh, 60 times a second, while the library's jobs run (service_adx_vblank).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_ExecVint
int ADXM_ExecVint(int arg) {
    return ADXPS2_ExecVint(arg);
}
