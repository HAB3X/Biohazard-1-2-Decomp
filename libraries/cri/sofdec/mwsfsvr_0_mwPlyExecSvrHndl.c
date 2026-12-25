// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwPlyExecSvrHndl.c */
/* CRI Sofdec server: running one player's step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_002221C8[];

int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);
int MWSFD_GetReqSvrBdrLib(void);
int mwsfd_ExecSvrHndl(MwsfdPly *ply);

/* match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. the player's in-use word is `volatile int used` (cri/mwply_ob.h, cri/mwply.h). It is shared between
   threads: the server function MWSFSVR_DecodeServer (registered with SVM_SetCbSvr, run on the server thread) reads
   it through this function for every player, while mwPlyCreateSofdec and mwSfdDestroy set and clear it from the
   caller's thread. No other function using the player changes with it. */
/* Does one round of work for a movie player (see mwsfd_ExecSvrHndl), unless the movie library is not started, the
   player is not in use, a round is already running for it, or the decoding job has been asked to stay out. A missing
   player (`ply` 0) gets an error report. Out: 1 when there is more to do straight away; 0 when nothing was done or
   nothing is left. MWSFSVR_DecodeServer calls it for every player while a movie plays.
   Name: from the game's own text (its error message "mwPlyExecSvrHndl: NULL handle.").
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwPlyExecSvrHndl
int mwPlyExecSvrHndl(MwsfdPly *ply) {
    if (mwsfd_init_flag != 1) {
        return 0;
    }
    if (ply == 0) {
        MWSFSVM_Error(D_002221C8 /* "E1071901 mwPlyExecSvrHndl: NULL handle." */);
        return 0;
    }
    if (ply->used != 1) {
        return 0;
    }
    if (MWSFSVR_GetHnMwplySvrFlg(ply) == 1) {
        return 0;
    }
    if (MWSFD_GetReqSvrBdrLib() == 1) {
        return 0;
    }
    return mwsfd_ExecSvrHndl(ply);
}
