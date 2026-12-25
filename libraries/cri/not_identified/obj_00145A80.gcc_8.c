// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00145A80.gcc_8.c */
/* CRI's memory copies: MEM_CopySq32.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mcp.h"

/* Copies `n` bytes from `src` to `dst`, in order, for memory that starts on a multiple of 32 bytes; in this build it is
   MEM_Copy32. Nothing in the game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38 (the same bytes as this function, under the donor's name)
void MEM_CopySq32(void *dst, void *src, int n) {
    MEM_Copy32(dst, src, n);
}
