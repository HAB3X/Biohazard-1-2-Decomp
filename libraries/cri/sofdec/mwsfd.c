// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfd.c */
/* CRI Sofdec player library: its settings, default conditions and the error function of its file list.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

extern int mwsfd_init_cnt;
extern int mwsfd_err_mwsfdhn;

/* Passes an error from the file queue on to the movie library's error path.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c mwsflib_LscErrFunc
void mwsflib_LscErrFunc(void *obj, const char *msg) {
    MWSFSVM_Error(msg);
}

/* Switches on or off, for every movie player, the reading of extra data stored with each picture.
   Games: Both games; File 2 also has its own copy in func_0015E5C8_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c MWSFD_SetUsePicUsr
void MWSFD_SetUsePicUsr(int enable) {
    MWSFLIB_GetLibWorkPtr()->picUsrEnable = enable;
}

/* Says whether movie players read the extra data stored with each picture.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c MWSFD_GetUsePicUsr
int MWSFD_GetUsePicUsr(void) {
    return MWSFLIB_GetLibWorkPtr()->picUsrEnable;
}

/* Stores the movie library's "pause at a handover point" setting.
   Games: Both games; File 2 also has its own copy in func_0015E610_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c MWSFD_SetPauseBdr
void MWSFD_SetPauseBdr(int wait) {
    MWSFLIB_GetLibWorkPtr()->waitSvrOnStart = wait;
}

/* Gives the movie library's "pause at a handover point" setting.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c MWSFD_GetPauseBdr
int MWSFD_GetPauseBdr(void) {
    return MWSFLIB_GetLibWorkPtr()->waitSvrOnStart;
}

/* Sets two library-wide decoder defaults: the screen refresh rate, and skipping of empty in-between pictures
   switched on.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c mwsflib_SetDefCond
void mwsflib_SetDefCond(MwsfdInitPrm *prm) {
    MWSFD_SetCond(0, 27, (int)prm->vhz);
    MWSFD_SetCond(0, 7, 1);
}

/* Starts the movie library again with new settings, if it has been started.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c mwPlyResetSfdFx
void mwPlyResetSfdFx(MwsfdInitPrm *iprm) {
    if (mwsfd_init_cnt != 0) {
        mwsfd_init_cnt = 0;
        mwPlyInitSfdFx(iprm);
    }
}

/* Shuts down the movie decoder library under the players. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c mwPlySfdFinish
int mwPlySfdFinish(void) {
    SFD_Finish();
    return 0;
}

/* Gives the movie player the last decoder error was reported for.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c MWSFD_GetErrMwplyHn
int MWSFD_GetErrMwplyHn(void) {
    return mwsfd_err_mwsfdhn;
}

/* Sets the movie library's "jumping to a new place" mark.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c MWSFLIB_SetSeekFlg
void MWSFLIB_SetSeekFlg(int flag) {
    MWSFLIB_GetLibWorkPtr()->workFlag = flag;
}

/* Gives the movie library's "jumping to a new place" mark.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c MWSFLIB_GetSeekFlg
int MWSFLIB_GetSeekFlg(void) {
    return MWSFLIB_GetLibWorkPtr()->workFlag;
}
