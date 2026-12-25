// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_CallPreSvr.c */
/* CRI Sofdec server: the function called before its players.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Calls the function the game registered (MWSFD_SetCbDecSvr) to run before each round over all the movie players, if
   there is one. MWSFSVR_DecodeServer calls it at the start of each round; Outbreak registers none.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_ExecCbFnDecSvrTop
void mwsfsvr_ExecCbFnDecSvrTop(void) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    void (*fn)(void *obj) = work->preSvrFn;
    void *obj = work->preSvrObj;

    if (fn != 0) {
        fn(obj);
    }
}
