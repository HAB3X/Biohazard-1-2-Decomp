// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_scan3.c */
/* CRI Sofdec server: one run over all players.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

int mwPlyExecSvrHndl(MwsfdPly *ply);
int MWSFSVM_Unlock(int *flag);
void mwsfsvr_ExecCbFnDecSvrTop(void);
void mwsfsvr_ExecCbFnDecSvrEnd(void);

/* One round of the movie library: every movie player's round in turn, between the game's two registered functions (none
   in Outbreak). It does nothing when the library is not started or a round is already running (its lock test fails).
   Out: 1 when any decoder has more to do straight away, else 0. MWSFSVR_IdleThrdProc or MWSFSVR_MainThrdProc runs it
   while a movie plays, depending on where the game chose to decode.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_DecodeServer
int MWSFSVR_DecodeServer(void *obj) {
    MwsfdWork *work;
    MwsfdPly *ply;
    int i;
    int result;

    if (mwsfd_init_flag != 1) {
        return 0;
    }
    work = MWSFLIB_GetLibWorkPtr();
    if (MWSFSVM_Unlock(&work->svrLock) == 0) {
        return 0;
    }
    ply = work->ply;
    mwsfsvr_ExecCbFnDecSvrTop();
    for (i = MWSFD_NPLY - 1; i >= 0; i--) {
        if (ply != 0) {
            mwPlyExecSvrHndl(ply);
        }
        ply++;
    }
    MWSFSVR_SetMwsfdSvrFlg(0);
    result = SFD_IsSvrWait() != 1;
    mwsfsvr_ExecCbFnDecSvrEnd();
    return result;
}
