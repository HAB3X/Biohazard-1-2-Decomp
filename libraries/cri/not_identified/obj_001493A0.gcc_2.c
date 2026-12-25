// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc_2.c */
/* CRI MPS (an empty end) and CRI's memory copy.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mcp.h"

void *func_0015D820__as_memcpy(void *dst, const void *src, int n) __asm__("memcpy");

/* Does nothing: the shut-down of CRI's MPS data reader (the reader of a movie's mixed sound and picture data),
   which has nothing to undo in this version.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0 (the same bytes as this function, under the donor's name)
void MPSGET_Finish() {
}

/* Copies `n` bytes from `src` to `dst` (CRI's memory copy; it hands the work to memcpy).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8 (the same bytes as this function, under the donor's name)
void MEM_Copy(void *dst, void *src, int n) {
    func_0015D820__as_memcpy(dst, src, n);
}
