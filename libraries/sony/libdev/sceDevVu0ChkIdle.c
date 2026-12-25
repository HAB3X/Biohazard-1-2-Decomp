// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libdev > sceDevVu0ChkIdle.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in the LICENSE of this library's folder): src/game/libdev/sceDevVu0ChkIdle.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Words used here: a vector unit (VU0, VU1) is one of two small maths processors beside the main one; a VIF is the
   unit in front of each that unpacks the data sent to it; its line of waiting data (FIFO) holds 16-byte pieces.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sceDevVu0ChkIdle func_00102350
#include "sdk/libdev/common_6.h"
#include "sdk/libdev/libdev_internal.h"

/* Says whether either vector unit (VU0 or VU1, the console's two small maths processors) is in the middle of a program.
   A debugging aid from Sony's library: no code in the game calls it. Out: 1 when one is running, 0 when both are idle
   (the opposite of what "ChkIdle", King's Field IV's name, suggests).
   Name: from King's Field IV's decomp; the game's symbol lists still call it func_00102350.
   Games: Both games.
   Versions: Japanese. */
// src: KFIV src/game/libdev/sceDevVu0ChkIdle.c sceDevVu0ChkIdle
int sceDevVu0ChkIdle(void) {
    u32 status;

    LIBDEV_CFC2(status, vi29);
    if ((status & VU_STAT_VU0_MASK) == VU_STAT_VU0_RUNNING) {
        return TRUE;
    }
    if ((status & VU_STAT_VU1_MASK) == VU_STAT_VU1_RUNNING) {
        return TRUE;
    }
    return FALSE;
}
