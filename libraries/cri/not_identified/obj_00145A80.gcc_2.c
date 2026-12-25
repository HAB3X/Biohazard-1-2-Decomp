// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00145A80.gcc_2.c */
/* CRI's memory copies: MEM_Copy4.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mcp.h"

void *func_00145DA8__as_memcpy(void *dst, const void *src, int n) __asm__("memcpy");

/* Copies `n` bytes from `src` to `dst`. CRI's library has this copy for memory that starts on a multiple of 4 bytes (a
   "4-byte-aligned" place, which the processor reads fastest); in this build it simply hands the work to memcpy, the C
   library's "copy these bytes" (func_00145DA8__as_memcpy is memcpy, named after Devil May Cry 3's address for it). Runs
   from MEM_CopySq4.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38 (the same bytes as this function, under the donor's name)
void MEM_Copy4(void *dst, void *src, int n) {
    func_00145DA8__as_memcpy(dst, src, n);
}
