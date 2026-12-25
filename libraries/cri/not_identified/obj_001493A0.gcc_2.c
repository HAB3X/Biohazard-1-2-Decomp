// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc_2.c */
/* CRI MPS (an empty end) and CRI's memory copy.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mcp.h"

void *func_0015D820__as_memcpy(void *dst, const void *src, int n) __asm__("memcpy");

/* Does nothing: the shut-down of MPSGET, the part of CRI's stream splitter that reads values out of the movie data; it
   has nothing to undo in this version. Runs when the game shuts its movie player down after a movie (MPS_Finish, which
   calls it by Digimon World 4's name mpsdmx_Finish).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0 (the same bytes as this function, under the donor's name)
void MPSGET_Finish() {
}

/* Copies `n` bytes from `src` to `dst`: CRI's memory copy, which hands the work to memcpy, the C library's "copy these
   bytes" (func_0015D820__as_memcpy is memcpy, named after Devil May Cry 3's address for it). The movie library uses it
   often, for example to copy a movie file's header (sfhdr_SetHdr) and to set up its records (sfply_InitHn).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8 (the same bytes as this function, under the donor's name)
void MEM_Copy(void *dst, void *src, int n) {
    func_0015D820__as_memcpy(dst, src, n);
}
