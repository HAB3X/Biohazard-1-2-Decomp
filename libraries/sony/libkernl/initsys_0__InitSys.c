// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > initsys_0__InitSys.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#define TIMER_CLOCK_BUSCLK_256 2

void supplement_crt0(void);

void InitSystemCallTableAddress(void);

/* Gets the console's services ready before any of the game's own code runs. The start-up code calls it once.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/initsys.c _InitSys
void _InitSys(void)  {
    /* The C library's locks. */
    supplement_crt0();
    /* Find the built-in program's table of requests. */
    InitSystemCallTableAddress();
    /* Repairs to the built-in alarm routines, on consoles that need them. */
    InitAlarm();
    /* The stopwatch service, at its slowest tick, and the master clock. */
    InitTimer(TIMER_CLOCK_BUSCLK_256);
    StartTimerSystemTime();
    /* The helper job for signal handlers. */
    InitThread();
    /* Repairs to "run another program", on consoles that need them; the memory-map functions; and the list of things
       to tell when the second processor restarts. */
    InitExecPS2();
    InitTLBFunctions();
    sceSifInitRebootNotify();
}
