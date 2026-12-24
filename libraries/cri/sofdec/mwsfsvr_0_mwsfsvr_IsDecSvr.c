// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_IsDecSvr.c */
/* CRI Sofdec server: the setting of where it runs.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* The setting that has the main function run the server; 1 for yes.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_GetDecSvrFromIprm
int MWSFSVR_GetDecSvrFromIprm(void) {
    return (int)MWSFLIB_GetLibWorkPtr()->prm.decSvr;
}
