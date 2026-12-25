// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_GetFnameRange.c */
/* CRI ADXF: the place of a file in an archive.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxf.h"

/* Says where one file inside an AFS archive lies. In: `ptid`, the archive; `flid`, the file's number; then where to
   put the archive's file name, the file's first block and its number of blocks. Out: 0, or a negative error for a
   bad number.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_GetFnameRange
int ADXF_GetFnameRange(int ptid, int flid, char *fname, int *ofst, int *nsct) {
    void *dir[4];

    return ADXF_GetFnameRangeEx(ptid, flid, fname, dir, ofst, nsct);
}
