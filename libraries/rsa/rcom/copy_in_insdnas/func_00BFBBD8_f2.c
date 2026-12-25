// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BFBBD8_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: seeding the library's simple number maker from the console's clock. The PS2
   reads its clock through the disc drive's chip, so the code names it the disc drive's clock. File 2's copy of
   netdnas's func_0072E280; the matching C came from Pro Evolution Soccer 6's decomp (the // src: tag).
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006D2958(Ps2DiscClock *clock); /* fills the disc drive's clock */
extern void func_006D3688(s32 seed);

/* Sets the starting value (seed) of the library's simple number maker (func_006D36A0, a plain multiply-and-add
   formula) from the console's clock: the day, hour, minute and second, read through the disc drive. Out: 0. No
   caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BFBBD8.c func_00BFBBD8
s32 func_006D3708(void) {
    Ps2DiscClock clock;

    func_006D2958(&clock);
    func_006D3688(seedFromDiscClock(&clock));
    return 0;
}
