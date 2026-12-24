// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BFBBD8_1.c */
/* netdnas: seeds the random numbers from the disc drive's clock.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_0073D808(Ps2DiscClock *clock); /* fills the disc drive's clock */
extern void func_0073E538(s32 seed);

/* Sets the simple number mixer's starting value from the console's clock. Out: 0. This is a second copy: the game's
   network programs each carry their own copy of the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BFBBD8.c func_00BFBBD8
s32 func_0073E5B8(void) {
    Ps2DiscClock clock;

    func_0073D808(&clock);
    func_0073E538(seedFromDiscClock(&clock));
    return 0;
}
