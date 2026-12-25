// cc: ee-gcc2.9-991111 -Os -G0
/* BOTH GAMES | libraries > sony > libdma > func_0019AA88.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019AA88.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"

M2C_UNK WaitDma();


/* Starts a fast memory copy from a chip into memory on one channel, in "chain" form, after waiting for the channel's
   last copy to end. DMA is the console's fast memory copier: hardware that moves blocks of data to or from a chip while
   the processor gets on with other work. It has ten channels, one copying line for each chip it serves. In chain form
   the data itself carries labels (tags) saying how much to copy and where the next piece is. No code in the game calls
   it; it comes with the library. In: `arg0`, the channel's settings in the hardware.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/sceDmaRecv.c sceDmaRecv
void sceDmaRecv(void *arg0) {
    /* Wait for the channel's last copy to end. The call names no channel, but WaitDma still waits on this one (match:
       for programmers, `arg0` is still in the first argument register). */
    WaitDma();
    /* Clear the channel's copy size (its 4-byte value at place 0x20, the size counted in 16-byte pieces): in chain
       form the labels give the sizes. sceDmaRecvI writes a size there; sceDmaSend clears it the same way. */
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    /* Set the channel's control value (at place 0): its form to 1 (chain), its direction to "into memory", and its
       start switch on. Each is a few on-off bits (bits) of that one number: bits 2-3, bit 0 and bit 8. */
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((((M2C_FIELD(arg0, s32 *, 0) & ~0xC) | 4) & ~1) | 0x100);
}
