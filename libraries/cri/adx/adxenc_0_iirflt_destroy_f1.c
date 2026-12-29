// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxenc_0_iirflt_destroy_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md. */

#include "cri/adxenc.h"
#include "cri/string_2.h"

/* Frees a rebuild worker by clearing it.
   No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c iirflt_destroy
void iirflt_destroy(IirFilt *entry)  {
    if (entry != 0) {
        entry->used = 0;
        memset(entry, 0, sizeof(IirFilt));
    }
}
