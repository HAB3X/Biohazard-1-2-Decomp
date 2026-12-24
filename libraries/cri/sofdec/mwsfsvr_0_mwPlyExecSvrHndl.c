// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwPlyExecSvrHndl.c */
/* CRI Sofdec server: running one player's step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_002221C8[];

int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);
int MWSFD_GetReqSvrBdrLib(void);
int mwsfd_ExecSvrHndl(MwsfdPly *ply);

/* match: the player's in-use word is `volatile int used` (cri/mwply_ob.h, cri/mwply.h). It is shared between threads:
   the server function MWSFSVR_DecodeServer (registered with SVM_SetCbSvr, run on the server thread) reads it through
   this function for every player, while mwPlyCreateSofdec and mwSfdDestroy set and clear it from the caller's thread.
   No other function using the player changes with it. */
/* Runs a player's server step, unless the player is not in use, already in a step, or the server is asked to stay out.
   Returns whether Sofdec has more to do. Reports an error without a handle.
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
