// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > glue_2_f2.c */
/* The C library's lseek.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/glue.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define lseek func_001149D8

/* The C library's "move in a file". Not supported through this route: always -1.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
/* The src line says close: the donor's function of the same shape; Sony's name here is lseek. */
// src: ICO sce/libkernl/glue.c close
int lseek(int fd, int offset, int whence) {
    return -1;
}
