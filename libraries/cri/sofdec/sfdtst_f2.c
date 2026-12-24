// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfdtst_f2.c */
/* CRI Sofdec timer tests and debug text.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtst.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define SFDEB_InitTst func_001780E8
#include "cri/sfd.h"

extern int sftst_debout_siz;
extern char *sftst_debout_buf;

/* Sets the memory the clock smoother writes its record for developers into.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c SFDEB_InitTst
void SFDEB_InitTst(char *buf, int size) {
    sftst_debout_buf = buf;
    sftst_debout_siz = size;
}
