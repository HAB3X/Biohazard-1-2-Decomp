// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfd_f2.c */
/* CRI Sofdec player: the last error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Gives the movie library's last error code (the codes are listed at MWSFLIB_SetErrCode). No code in File 2 calls
   it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c MWSFD_GetErrCode
int MWSFD_GetErrCode(void) {
    return MWSFLIB_GetLibWorkPtr()->errCode;
}
