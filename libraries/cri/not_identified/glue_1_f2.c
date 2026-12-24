// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > glue_1_f2.c */
/* Two functions that return a constant: one of the C library's system calls, and one of the Sofdec user output.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/glue.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define sfuo_IsPrepEnd f2_func_00178840

/* Always answers -1, failure. A stand-in among the C library's file functions, which are not connected to anything in
   this game.
   Games: File 2 only.
   Versions: Japanese. */
// src: ICO sce/libkernl/glue.c close
int func_001149D0(void) {
    return -1;
}

/* Says the movie library's user-data output is ready: always 1.
   Games: File 2 only.
   Versions: Japanese. */
// src: ICO sce/libkernl/glue.c getpid
int sfuo_IsPrepEnd(void) {
    return 1;
}
