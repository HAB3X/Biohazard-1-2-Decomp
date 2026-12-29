// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00145A80.gcc_2.c */
/* CRI's memory copies: MEM_Copy4.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/mcp.h"

void *memcpy(void *dst, const void *src, int n);

/* Copies `n` bytes from `src` to `dst`. CRI's library has this copy for memory that starts on a multiple of 4 bytes (a
   "4-byte-aligned" place, which the processor reads fastest); in this build it simply hands the work to memcpy, the C
   library's "copy these bytes". Runs from MEM_CopySq4.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38 (the same bytes as this function, under the donor's name)
void MEM_Copy4(void *dst, void *src, int n) {
    memcpy(dst, src, n);
}
