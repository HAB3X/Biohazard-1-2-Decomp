// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > glue_1_f2.c */
/* One of the C library's system calls, which only returns a constant.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/glue.c.
   The words these comments use are explained in libraries/README.md. */

/* Always answers -1, failure. It is one of the C library's file functions (Sony's), which are not connected to anything
   in this game. ICO's decomp has the same bytes under the name close; File 2 has another function of the same bytes,
   the real close (glue_f2.c), so this one is a different function of that library whose name is not known yet. Nothing
   in the game calls it. */
// src: ICO sce/libkernl/glue.c close
int func_001149D0(void) {
    return -1;
}
