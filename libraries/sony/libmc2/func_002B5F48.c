// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002B5F48.c */
/* main: Sony and C runtime library code (lib).
   Games: Both games. Versions: Japanese. */
#include "libgcc/types_7.h"

extern int sceMc2Sync2(int, int, int);

/* Checks, without waiting, whether the card job that was started has finished. The game calls it every frame while a
   card job runs, so the screen keeps moving. In: where to put the job's number and its result. Out: whether a job is
   still running, has finished, or none was started.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5F48.c sceMc2CheckAsync
int sceMc2CheckAsync(int a0, int a1) {
    return sceMc2Sync2(1, a0, a1);
}

/* Waits until the card job that was started has finished. In: where to put the job's number and its result. Out: as
   sceMc2CheckAsync.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5F48.c sceMc2WaitAsync
int sceMc2WaitAsync(int a0, int a1) {
    return sceMc2Sync2(0, a0, a1);
}
