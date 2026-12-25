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

/* match: a note for programmers: only this spelling rebuilds the game's exact machine code. This file's cc line
   (-fno-optimize-sibling-calls) makes the compiler call SJCRS_Lock and then return, as the game does, instead of
   jumping straight on to it. Every other spelling tried (empty returns, inner blocks, unused locals, older C forms,
   other optimisation switches) jumps straight on; a dead store after the call also matches but is a trick. */
/* Takes the pipes' lock (SJCRS_Lock). While one job holds it, the library's other jobs that run side by side wait, so
   no other job changes a queue while it is set up. The value passed in is not used. LSC_Create and LSC_Init call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_LockCrs
void LSC_LockCrs(LscCrs *crs) {
    SJCRS_Lock();
}
