// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_CallPostSvr.c */
/* CRI Sofdec server: the function called after its players.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Calls the function a game registered to run after each round of all the players, if any.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_ExecCbFnDecSvrEnd
void mwsfsvr_ExecCbFnDecSvrEnd(void) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    void *obj = work->postSvrObj;
    void (*fn)(void *obj) = work->postSvrFn;

    if (fn != 0) {
        fn(obj);
    }
}
