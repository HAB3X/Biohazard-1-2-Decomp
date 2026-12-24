// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_SetTimeMode.c */
/* CRI ADX player: what the time is counted by.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

enum AdxtTmode {
    ADXT_TMODE_STD = 0,
    ADXT_TMODE_NTSC = 1,
    ADXT_TMODE_PAL = 2
};

extern int adxt_time_mode;
extern int adxt_time_unit;

/* Sets what the sound players' clocks count by: sound values played, or screen refreshes at 59.94 a second (NTSC) or
   50 a second (PAL).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetTimeMode
void ADXT_SetTimeMode(int mode) {
    /* The refresh rate in hundredths of a refresh a second: 5994 is 59.94 (NTSC, the Japanese and American TV
       system), 5000 is 50 (PAL, the European one). Mode 0 keeps the unit it had. */
    if (mode == ADXT_TMODE_NTSC) {
        adxt_time_unit = 5994;
    } else if (mode == ADXT_TMODE_PAL) {
        adxt_time_unit = 5000;
    }
    adxt_time_mode = mode;
}
