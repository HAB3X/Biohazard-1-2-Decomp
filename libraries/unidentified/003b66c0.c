// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > unidentified > 003b66c0.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/003b66c0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "other/eesyscall.h"

/* Asks the console's system software (its "kernel") for service 0x56 (86), which sets one entry of the processor's
   memory map (its "TLB", the table that tells the processor where each part of the program's memory really is).
   SetTLBEntry (libraries/sony/loadfile) calls it after checking the entry's number, which arrives here unchanged.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/003b66c0.c _SetTLBEntry
void _SetTLBEntry(void)  {
    EE_SYSCALL(0x56);
}
