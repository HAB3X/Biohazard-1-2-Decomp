// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdev > sceDevVu0ChkCnd.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file): src/sce/libdev/sceDevVu0ChkCnd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sceDevVu0ChkCnd sceDevVu1Pause
#define sceDevVu0GetCnd sceDevVu1Sync

#include "sdk/libdev/libdev_internal.h"

/* Checks whether the first vector unit (VU0, the maths co-processor) can be used, and lets it carry on when it is in
   the middle of a program. Out: 1 when usable, 0 when it stays stopped at a debugging stop.
   Games: Both games.
   Versions: Japanese. */
// src: KFIV src/sce/libdev/sceDevVu0ChkCnd.c sceDevVu0ChkCnd
int sceDevVu0ChkCnd(void) {
    unsigned int s;
    int ret = 0;

    /* Idle or stopped by force: usable as it is. At a "D" or "T" stop: not usable. Running: set the "carry on" bit and
       call it usable. */
    switch (sceDevVu0GetCnd()) {
    case 0:
    case 3:
        ret = 1;
        break;
    case 1:
    case 2:
        break;
    case 4:
        LIBDEV_CFC2(s, vi28);
        s |= 0x100;
        LIBDEV_CTC2(s, vi28);
        ret = 1;
        break;
    default:
        break;
    }
    return ret;
}
