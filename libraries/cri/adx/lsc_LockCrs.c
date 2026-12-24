// cc: ee-gcc2.96 -O2 -G0 -fno-optimize-sibling-calls
/* BOTH GAMES | libraries > cri > adx > lsc_LockCrs.c */
/* CRI LSC: taking the list lock. In a file of its own for its compiler setting: the game calls SJCRS_Lock and then
   returns (no tail call), while LSC_UnlockCrs beside it tail-calls, so this one function was built without sibling
   calls (lead ruling 2026-12-23: a per-function setting). From Digimon World 4's decomp (crashbashash/DW4_Decomp,
   used with the author's permission): src/cri/lsc.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sj.h"

typedef struct LscCrs {
    int word[4];
} LscCrs;

/* match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. -fno-optimize-sibling-calls (this file's cc line) gives the game's jal and return. Other forms
   tried, all a tail call: return;, an inner block, if (1), crs = crs;, (void)crs;, (void)&crs, unused, register or
   initialised locals, an int return, K&R forms, inline, -O3, -g, -freorder-blocks; a dead store after the call
   (Code Veronica X's lsc_crs.c, marked FAKE there) also matches but is a trick. */
/* Takes the pipes' lock, holding other jobs off while a queue is set up. The value passed in is not used.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_LockCrs
void LSC_LockCrs(LscCrs *crs) {
    SJCRS_Lock();
}
