// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libdev > sceDevVif1Pause_f1.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file): src/game/libdev/sceDevVif1Pause.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Words used here: a vector unit (VU0, VU1) is one of two small maths processors beside the main one; a VIF is the
   unit in front of each that unpacks the data sent to it; its line of waiting data (FIFO) holds 16-byte pieces.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define sceDevVif1GetStat classify_VIF1_status
#include "sdk/libdev/libdev_internal.h"

/* Halts VIF1. VIF1 is the unit in front of VU1 that unpacks drawing data on its way there. In: 0 to halt at once, 1 to
   halt when it finishes the block of data it is on. Out: 1 when asked to halt, 0 when it was idle or stopped already. A
   debugging aid from Sony's library: no code in the game calls it.
   Name: Sony's, from King's Field IV's decomp (other decomps have the same code under the same name).
   Games: File 1 only.
   Versions: Japanese. */
// src: KFIV src/game/libdev/sceDevVif1Pause.c sceDevVif1Pause
int sceDevVif1Pause(int mode) {
    int status = sceDevVif1GetStat();

    if (status == 0) {      /* idle */
        return 0;
    }
    if (status == 1) {      /* stopped already */
        return 0;
    }
    if (mode == 0) {
        LIBDEV_REG32(VIF1_FBRST) = VIF_FBRST_FORCE_BREAK;
    } else if (mode == 1) {
        LIBDEV_REG32(VIF1_FBRST) = VIF_FBRST_STOP;
    }
    return 1;
}
