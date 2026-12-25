// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > timer_port.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libkernl/timer.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#include "libc/string_3.h"

typedef unsigned long u_long;

// src: DW4 src/sony/libkernl/timer.c sceTimerFreq2BusClock
u_long sceTimerFreq2BusClock(float freq) __asm__("TimerFreq2BusClock");

/* Turns "so many times a second" into "so many ticks apart". Code that wants an alarm to repeat at a given rate uses
   it to get the gap between rings. In: `freq`, times a second. Out: ticks between one and the next.
   No code in either game calls it.
   Name: Sony's TimerFreq2BusClock, from Monster Hunter's symbol list; the C name is Digimon World 4's.
   Games: Both games.
   Versions: Japanese. */
u_long sceTimerFreq2BusClock(float freq)  {
    /* There are 147,456,000 ticks in a second; divide them among the events. */
    return 147456000.0f / freq;
}
