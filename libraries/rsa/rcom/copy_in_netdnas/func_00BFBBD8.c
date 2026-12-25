// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BFBBD8.c */
/* netdnas: seeds the random numbers from the disc drive's clock. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_0072D4D0(Ps2DiscClock *clock); /* fills the disc drive's clock */
extern void func_0072E200(s32 seed);

/* Seeds the library's random-number maker (sets its starting value) from the clock the disc drive keeps: its day, hour,
   minute and second, one byte each. Out: 0.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BFBBD8.c func_00BFBBD8
s32 func_0072E280(void) {
    Ps2DiscClock clock;

    func_0072D4D0(&clock);
    func_0072E200(seedFromDiscClock(&clock));
    return 0;
}
