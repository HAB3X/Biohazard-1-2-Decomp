// cc: ee-gcc2.9-991111 -O2 -G0
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file): src/game/libdev/sceDevVif0Pause.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define sceDevVif0GetStat classify_VIF0_status_by_low_state_stall_and_interrupt_masks_candidate
#include "kfiv/game/common.h"
#include "kfiv/sce/libdev/libdev_internal.h"

// src: KFIV src/game/libdev/sceDevVif0Pause.c sceDevVif0Pause
int sceDevVif0Pause(int mode) {
    int status = sceDevVif0GetStat();

    if (status == 0) {
        return 0;
    }
    if (status == 1) {
        return 0;
    }
    if (mode == 0) {
        LIBDEV_REG32(VIF0_FBRST) = 2;
    } else if (mode == 1) {
        LIBDEV_REG32(VIF0_FBRST) = 4;
    }
    return 1;
}
