// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxhst_f2.c */
/* CRI ADX on the PS2: calls passed on to the host PC file system.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxhst.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/htci.h"

/* Says whether the table of known files on the developer's computer has a file.
   No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxhst.c ADXPS2_IsExistFcacheHost
int ADXPS2_IsExistFcacheHost(const char *fname) {
    return htCiIsExistFcache(fname);
}
