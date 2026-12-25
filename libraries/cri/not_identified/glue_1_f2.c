// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > glue_1_f2.c */
/* Two functions that return a constant: one of the C library's system calls, and one of the Sofdec user output.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/glue.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define sfuo_IsPrepEnd f2_func_00178840

/* Always answers -1, failure. It is one of the C library's file functions (Sony's), which are not connected to anything
   in this game. ICO's decomp has the same bytes under the name close; File 2 has another function of the same bytes,
   the real close (glue_f2.c), so this one is a different function of that library whose name is not known yet. Nothing
   in the game calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: ICO sce/libkernl/glue.c close
int func_001149D0(void) {
    return -1;
}

/* Says the movie library's user-data output is ready: always 1. Runs while a movie gets ready to play, when the movie
   decoder checks each of its parts is ready (sfuo_ChkPrepFlg). ICO's decomp has the same bytes (answer 1) under the
   name getpid, a C library name; the two are different functions that happen to compile alike.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: ICO sce/libkernl/glue.c getpid
int sfuo_IsPrepEnd(void) {
    return 1;
}
