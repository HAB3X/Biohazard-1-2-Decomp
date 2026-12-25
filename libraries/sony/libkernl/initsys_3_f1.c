// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libkernl > initsys_3_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#define kCopy kCopy_void_5

/* Copies a block of memory four bytes at a time (the byte count is divided by four; any last one to three bytes are
   not copied). It is made to run inside the console's built-in program, where the ordinary copy functions cannot be
   called. In: `dst`, to; `src`, from; `size`, how many bytes. Out: 0.
   No code calls it by name: Sony's start-up repair code installs it in the console's built-in program as a numbered
   request (see setup) and the built-in program runs it there.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/initsys.c kCopy
int kCopy(int *dst, int *src, unsigned int size)  {
    unsigned int i;
    size >>= 2;
    for (i = 0; i < size; i++) {
        *dst = *src;
        src++;
        dst++;
    }
    return 0;
}
