// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdev > sceDevVu1Pause.c */
/* Sony's device library (libdev), a debugging aid: stopping the second vector unit (VU1) by force.
   Words used here: a vector unit (VU0, VU1) is one of two small maths processors beside the main one.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in the LICENSE of this library's
   folder): src/sce/libdev/sceDevVu0ChkCnd.c, there named sceDevVu0ChkCnd. libdev's name is sceDevVu1Pause: the
   code sets VU1's force-stop switch.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libdev/libdev_internal.h"

int sceDevVu1Sync(void);

/* Stops VU1 by force when it is running a program. VU1 is the second of the console's two small maths processors
   (vector units); it works out what is drawn. A debugging aid from Sony's library: no code in the game calls it. Out: 1
   when VU1 is now free to use (it was idle, already stopped by force, or is stopped now); 0 when it is held at a "D"
   (debug) or "T" (trace) stop mark, which is left alone.
   Name: Sony's, from Shadow of Rome's symbol list. King's Field IV's decomp calls the same bytes sceDevVu0ChkCnd.
   Games: Both games.
   Versions: Japanese. */
// src: KFIV src/sce/libdev/sceDevVu0ChkCnd.c sceDevVu0ChkCnd (King's Field IV's name for the same bytes)
int sceDevVu1Pause(void) {
    unsigned int s;
    int ret = 0;

    switch (sceDevVu1Sync()) {
    case 0: /* idle */
    case 3: /* stopped by force already */
        ret = 1;
        break;
    case 1: /* at a "D" stop */
    case 2: /* at a "T" stop */
        break;
    case 4: /* running: stop it */
        LIBDEV_CFC2(s, vi28);
        s |= VU1_FORCE_BREAK;
        LIBDEV_CTC2(s, vi28);
        ret = 1;
        break;
    default:
        break;
    }
    return ret;
}
