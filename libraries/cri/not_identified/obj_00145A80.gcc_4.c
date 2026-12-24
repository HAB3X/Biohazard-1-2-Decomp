// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00145A80.gcc_4.c */
/* CRI's memory copies: MEM_Copy32.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mcp.h"

void *func_00145DA8__as_memcpy(void *dst, const void *src, int n) __asm__("memcpy");

/* Passes its value straight on to func_00145DA8 and returns the answer: in this copy, a square root.
   Games: Both games; File 1 also has its own copy in obj_00145A80.gcc_11_f1.c.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38 (the same bytes as this function, under the donor's name)
void MEM_Copy32(void *dst, void *src, int n) {
    func_00145DA8__as_memcpy(dst, src, n);
}
