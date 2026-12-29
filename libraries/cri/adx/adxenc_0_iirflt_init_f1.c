// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxenc_0_iirflt_init_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md. */

#include "cri/adxenc.h"
#include "cri/string_2.h"

extern IirFilt adxsje_iirflt_obj[16];

/* Clears all 16 rebuild workers.
   No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c iirflt_init
void iirflt_init(void)  {
    memset(adxsje_iirflt_obj, 0, sizeof(adxsje_iirflt_obj));
}
