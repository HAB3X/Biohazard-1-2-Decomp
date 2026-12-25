// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002B5F48.c */
/* main: Sony and C runtime library code (lib).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libgcc/types_7.h"

extern int sceMc2Sync2(int, int, int);

/* Checks, without waiting, whether the card job that was started has finished. The game calls it every frame while a
   save or load runs, so the screen keeps moving. In: where to put the job's number and its result. Out: 1 finished, 0
   still running, -1 no job.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: Both games; File 2 also has its own copy in libmc2_own_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5F48.c sceMc2CheckAsync
int sceMc2CheckAsync(int a0, int a1) {
    return sceMc2Sync2(1, a0, a1);
}

/* Waits until the card job that was started has finished. In: where to put the job's number and its result. Out: 1
   finished, -1 no job.
   Name: worked out from what it does (Syphon Filter's decomp calls it sceMc2Sync). No code in the game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5F48.c sceMc2WaitAsync
int sceMc2WaitAsync(int a0, int a1) {
    return sceMc2Sync2(0, a0, a1);
}
