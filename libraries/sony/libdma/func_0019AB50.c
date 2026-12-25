// cc: ee-gcc2.9-991111 -Os -G0
/* BOTH GAMES | libraries > sony > libdma > func_0019AB50.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019AB50.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"

extern u32 CheckAddress(u32);
M2C_UNK WaitDma(void *);


/* Starts a fast memory copy on a channel in "interleave" form, where the data is copied in stripes with gaps between.
   No code in the game calls it; it comes with the library. In: the channel's settings in the hardware; the memory to
   copy into; its size in 16-byte pieces.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/sceDmaRecvI.c sceDmaRecvI
void sceDmaRecvI(void *arg0, u32 arg1, s32 arg2) {
    u32 temp_s1;

    /* Turn the address into the hardware's form, wait for the channel to be free, then set the address and size and
       start. */
    temp_s1 = CheckAddress(arg1);
    WaitDma(arg0);
    if (M2C_FIELD(arg0, u32 *, 0x10) != 0xFFFFFFFF) {
        M2C_FIELD(arg0, u32 *, 0x10) = temp_s1;
    }
    M2C_FIELD(arg0, s32 *, 0x20) = arg2;
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((((M2C_FIELD(arg0, s32 *, 0) & ~0xC) | 8) & ~1) | 0x100);
}
