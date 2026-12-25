// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_SetSvrHooks.c */
/* CRI Sofdec server: the functions called before and after its players.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Stores two of the game's functions, to run before (`preFn`) and after (`postFn`) each round over all the movie
   players, each with a value handed to it. No code in either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFD_SetCbDecSvr
void MWSFD_SetCbDecSvr(void (*preFn)(void *obj), void *preObj, void (*postFn)(void *obj), void *postObj) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    work->preSvrFn = preFn;
    work->preSvrObj = preObj;
    work->postSvrFn = postFn;
    work->postSvrObj = postObj;
}
