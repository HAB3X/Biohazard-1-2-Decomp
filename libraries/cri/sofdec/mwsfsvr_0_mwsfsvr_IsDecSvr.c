// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_IsDecSvr.c */
/* CRI Sofdec server: the setting of where it runs.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Gives the start-up setting for where decoding runs: 1 for the main round, otherwise idle time.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_GetDecSvrFromIprm
int MWSFSVR_GetDecSvrFromIprm(void) {
    return (int)MWSFLIB_GetLibWorkPtr()->prm.decSvr;
}
