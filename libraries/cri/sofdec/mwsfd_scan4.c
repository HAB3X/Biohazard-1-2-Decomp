// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfd_scan4.c */
/* CRI Sofdec player library: its server functions, ending it, and the last error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/cri_adxt.h"
#include "cri/svm.h"

extern int mwsfd_init_cnt;
int mwPlySfdFinish(void);
void MWSFSVM_EntryIdVfunc(int id, SvmSvrFunc fn, void *obj);
void MWSFSVM_EntryMainFunc(SvmSvrFunc fn, void *obj);
void MWSFSVM_EntryIdleFunc(SvmSvrFunc fn, void *obj);

/* Gives the movie library's three regular jobs to CRI's job system (the part that runs library work at set times):
   one for each screen refresh (kind 2 of the job system's refresh jobs), one for the main loop, and one for idle time
   (where the decoding is done). mwPlyInitSfdFx calls it once, when the movie library starts up.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c mwsflib_SetSvrFunc
void mwsflib_SetSvrFunc(MwsfdInitPrm *iprm) {
    MWSFSVM_EntryIdVfunc(2, MWSFSVR_VsyncThrdProc, 0);
    MWSFSVM_EntryMainFunc(MWSFSVR_MainThrdProc, 0);
    MWSFSVM_EntryIdleFunc(MWSFSVR_IdleThrdProc, 0);
}

/* Counts one user of the movie library out. The last one frees every player still in use, removes the library's
   regular jobs, and shuts down everything underneath. end_movie_playback calls it when the game shuts the movie
   library down.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c mwPlyFinishSfdFx
void mwPlyFinishSfdFx(void) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    MwsfdPly *ply;
    int i;

    if (--mwsfd_init_cnt != 0) {
        return;
    }
    ply = work->ply;
    for (i = 0; i < MWSFD_NPLY; i++) {
        if (ply->used == 1) {
            mwSfdDestroy(ply);
        }
        ply++;
    }
    MWSFSVM_DeleteVfunc();
    MWSFSVM_DeleteMainFunc();
    MWSFSVM_DeleteIdleFunc();
    MWSFSFX_Finish();
    LSC_Finish();
    mwPlySfdFinish();
    ADXT_Finish();
    MWSTM_FinishStatic();
    SJUNI_Finish();
    SJMEM_Finish();
    SJRBF_Finish();
    MWSFSVM_Finish();
}

/* Keeps the code of the movie library's last error. Out: the same code. The codes: -11 no free player record; -12 an
   invalid player; -101 the file reader would not start; -102 a file could not be started; -301 the decoder library
   would not start; -303 the decoder's error function could not be set; -305 a decoder could not be made; -306 a
   decoder could not be removed; -307 a movie could not be started; -308 a movie could not be stopped; -309 the time
   could not be read; -310 a movie could not be paused or unpaused; -311 the decoder could not be got ready; -312 the
   decoder's data source could not be set. The movie player's functions call it on each of those errors.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int MWSFLIB_SetErrCode(int code) {
    MWSFLIB_GetLibWorkPtr()->errCode = code;
    return code;
}
