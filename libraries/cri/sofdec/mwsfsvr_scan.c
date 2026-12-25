// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_scan.c */
/* CRI Sofdec server: whether it is running.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Says whether the movie library's round (its regular work over all players) is running right now: 1 when it is.
   mwPlyIsSvrBdr asks it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_GetMwsfdSvrFlg
int MWSFSVR_GetMwsfdSvrFlg(void) {
    return MWSFLIB_GetLibWorkPtr()->svrLock;
}
