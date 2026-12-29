// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > glue_f2.c */
/* The C library's close, which only returns a constant.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/glue.c.
   The words these comments use are explained in libraries/README.md. */

/* The C library's close ("close this file"): always answers -1, failure, because the C library's files are not
   connected to anything in this game. The C library's own _close_r calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: ICO sce/libkernl/glue.c close
int close(int fd) {
    return -1;
}
