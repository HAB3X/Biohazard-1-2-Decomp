// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > unidentified > 003b66c0.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/003b66c0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define func_003B7C08 _SetTLBEntry
#include "other/eesyscall.h"
#include "other/eesyscall.h"
#include "other/eesyscall.h"
#include "other/eesyscall.h"
#include "other/eesyscall.h"
#include "other/eesyscall.h"
#include "other/eesyscall.h"
#include "other/eesyscall.h"

/* Asks the console's system software for its service number 0x56 (86) and returns. What that service does is not shown
   here.
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/003b66c0.c func_003B7C08
void func_003B7C08(void)  {
    EE_SYSCALL(0x56);
}
