// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > initsys_1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define kCopy copy_whole_words_for_kernel_syscall_table_discovery
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"

/* Copies a block of memory four bytes at a time (size >> 2 turns the byte count into four-byte words; any last one
   to three bytes are not copied). It is made to run inside the console's built-in program, where the ordinary copy
   functions cannot be called. In: `dst`, to; `src`, from; `size`, how many bytes. Out: 0.
   Games: Both games; File 2 also has its own copy in libkernl_8_f2.c.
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
