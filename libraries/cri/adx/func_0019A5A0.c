// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > cri > adx > func_0019A5A0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019A5A0.c.
   The functions below compile to the same bytes as Outbreak's. The code uses Outbreak's names for them.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/types_5.h"


/* Turns a memory address into the form the console's memory mover (DMA, the chip that copies blocks of memory without
   the main processor) needs. An address whose top digit is 7 is in the scratchpad (a small fast memory inside the main
   processor); the mover wants it with the top digit 8 instead. Other addresses pass through unchanged. Sony's
   memory-mover functions (sceDmaSend, sceDmaRecvN and the rest) call it for every transfer.
   The same bytes appear in Ratchet & Clank 3's decomp (vetusmagnus/rac3-uya-decomp at fc118a0b,
   src/boot_elf/core/12A948.c) under another function's name; config/cross_project_matches.json records it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019A5A0.c func_0019A5A0 (the same bytes as this function, under the donor's name)
u32 CheckAddress(u32 a) {
    if ((a >> 28) == 7) {
        a &= 0x0FFFFFFF;
        a |= 0x80000000;
    }
    return a;
}
