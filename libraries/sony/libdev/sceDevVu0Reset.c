// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdev > sceDevVu0Reset.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file): src/sce/libdev/sceDevVu0Reset.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sceDevVu0GetStat classify_VU0_status
#define sceDevVu0Reset conditionally_set_VU0_control_request_from_priority_status_candidate

#include "sdk/libdev/libdev_internal.h"

/* Resets the first vector unit (VU0) when it is in the middle of a program, so it can be used afresh. Out: 1 when
   usable, 0 when it stays stopped at a debugging stop.
   Games: Both games.
   Versions: Japanese. */
// src: KFIV src/sce/libdev/sceDevVu0Reset.c sceDevVu0Reset
int sceDevVu0Reset(void) {
    unsigned int s;
    int ret = 0;

    /* Idle or stopped by force: usable as it is. At a "D" or "T" stop: left alone. Running: reset it. */
    switch (sceDevVu0GetStat()) {
    case 0:
    case 3:
        ret = 1;
        break;
    case 1:
    case 2:
        break;
    case 4:
        LIBDEV_CFC2(s, vi28);
        s |= 0x1;
        LIBDEV_CTC2(s, vi28);
        ret = 1;
        break;
    default:
        break;
    }
    return ret;
}
