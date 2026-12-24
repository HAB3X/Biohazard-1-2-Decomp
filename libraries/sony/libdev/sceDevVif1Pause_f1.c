// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libdev > sceDevVif1Pause_f1.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file): src/game/libdev/sceDevVif1Pause.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define sceDevVif1GetStat classify_VIF1_status
#include "sdk/libdev/libdev_internal.h"

/* Halts VIF1, the unit that unpacks drawing data on its way to the graphics chip. A debugging aid. In: `mode`, 0 to
   halt at once, 1 to halt after the current piece. Out: 1 when halted, 0 when it was already idle or stopped.
   Games: File 1 only.
   Versions: Japanese. */
// src: KFIV src/game/libdev/sceDevVif1Pause.c sceDevVif1Pause
int sceDevVif1Pause(int mode) {
    int status = sceDevVif1GetStat();

    if (status == 0) {
        return 0;
    }
    if (status == 1) {
        return 0;
    }
    if (mode == 0) {
        LIBDEV_REG32(VIF1_FBRST) = 2;
    } else if (mode == 1) {
        LIBDEV_REG32(VIF1_FBRST) = 4;
    }
    return 1;
}
