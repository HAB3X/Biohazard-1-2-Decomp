// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > glue_f2.c */
/* Two functions that return a constant: the C library's close, and one of the Sofdec user output.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/glue.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define sfuo_IsTerm f2_func_001787B8

/* The C library's close ("close this file"): always answers -1, failure, because the C library's files are not
   connected to anything in this game. The C library's own _close_r calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: ICO sce/libkernl/glue.c close
int close(int fd) {
    return -1;
}

/* Says the movie library's user-data output has ended: always 1. The game calls it only from code we have not turned
   into C yet. ICO's decomp has the same bytes (answer 1) under the name getpid, a C library name; the two are different
   functions that happen to compile alike.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: ICO sce/libkernl/glue.c getpid
int sfuo_IsTerm(void) {
    return 1;
}
