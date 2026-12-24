// cc: ee-gcc2.9-991111 -Os -G0
/* BOTH GAMES | libraries > sony > libdma > func_0019AA88.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019AA88.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"

M2C_UNK WaitDma();


/* Starts a fast memory copy on a channel in "chain" form, after waiting for the channel's last copy to end. In chain
   form the data itself carries tags saying how much to copy and where the next piece is. In: `arg0`, the channel.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/sceDmaRecv.c sceDmaRecv
void sceDmaRecv(void *arg0) {
    /* Wait for the last copy. No channel is named, but `arg0` is still where WaitDma takes its input from, so the
       machine code waits on this channel. */
    WaitDma();
    /* Clear the channel's tag address (the word at 0x20). */
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    /* In the channel's control word (at 0): mode bits 2-3 set to 1 (chain form), bit 0 cleared (the copy goes into
       memory), bit 8 set (start). */
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((((M2C_FIELD(arg0, s32 *, 0) & ~0xC) | 4) & ~1) | 0x100);
}
