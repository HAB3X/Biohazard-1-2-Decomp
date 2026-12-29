// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc_2.c */
/* CRI MPS (an empty end) and CRI's memory copy.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/mcp.h"

void *memcpy(void *dst, const void *src, int n);

/* Does nothing: the shut-down of MPSGET, the part of CRI's stream splitter that reads values out of the movie data; it
   has nothing to undo in this version. Runs when the game shuts its movie player down after a movie (MPS_Finish).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0 (the same bytes as this function, under the donor's name)
void MPSGET_Finish() {
}

/* Copies `n` bytes from `src` to `dst`: CRI's memory copy, which hands the work to memcpy, the C library's "copy these
   bytes". The movie library uses it often, for example to copy a movie file's header (sfhdr_SetHdr) and to set up its
   records (sfply_InitHn).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8 (the same bytes as this function, under the donor's name)
void MEM_Copy(void *dst, void *src, int n) {
    memcpy(dst, src, n);
}
