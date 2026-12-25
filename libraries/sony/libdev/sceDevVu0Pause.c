// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdev > sceDevVu0Pause.c */
/* Sony's device library (libdev), a debugging aid: stopping the first vector unit (VU0) by force.
   Words used here: a vector unit (VU0, VU1) is one of two small maths processors beside the main one.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in the LICENSE of this library's
   folder): src/sce/libdev/sceDevVu0Reset.c, there named sceDevVu0Reset. libdev's name is sceDevVu0Pause: the code sets
   VU0's force-stop switch.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libdev/libdev_internal.h"

int classify_VU0_status(void);

/* Stops VU0 by force when it is running a program. VU0 is the first of the console's two small maths processors (vector
   units), beside the main processor. A debugging aid from Sony's library: no code in the game calls it. Out: 1 when VU0
   is now free to use (it was idle, already stopped by force, or is stopped now); 0 when it is held at a "D" (debug) or
   "T" (trace) stop mark, which is left alone.
   Name: worked out from what it does: it is Sony's sceDevVu1Pause (Shadow of Rome's symbol list) with VU0's force-stop
   switch in place of VU1's. King's Field IV's decomp calls the same bytes sceDevVu0Reset.
   Games: Both games.
   Versions: Japanese. */
// src: KFIV src/sce/libdev/sceDevVu0Reset.c sceDevVu0Reset (King's Field IV's name for the same bytes)
int sceDevVu0Pause(void) {
    unsigned int s;
    int ret = 0;

    switch (classify_VU0_status()) {
    case 0: /* idle */
    case 3: /* stopped by force already */
        ret = 1;
        break;
    case 1: /* at a "D" stop */
    case 2: /* at a "T" stop */
        break;
    case 4: /* running: stop it */
        LIBDEV_CFC2(s, vi28);
        s |= VU0_FORCE_BREAK;
        LIBDEV_CTC2(s, vi28);
        ret = 1;
        break;
    default:
        break;
    }
    return ret;
}
